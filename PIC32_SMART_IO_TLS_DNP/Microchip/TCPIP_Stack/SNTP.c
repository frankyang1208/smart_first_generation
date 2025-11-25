/*********************************************************************
 *
 *	Simple Network Time Protocol (SNTP) Client Version 3
 *  Module for Microchip TCP/IP Stack
 *	 -Locates an NTP Server from public site using DNS
 *	 -Requests UTC time using SNTP and updates SNTPTime structure
 *	  periodically, according to NTP_QUERY_INTERVAL value
 *	- Reference: RFC 1305
 *
 *********************************************************************
 * FileName:        SNTP.c
 * Dependencies:    UDP, ARP, DNS, Tick
 * Processor:       PIC18, PIC24F, PIC24H, dsPIC30F, dsPIC33F, PIC32
 * Compiler:        Microchip C32 v1.05 or higher
 *					Microchip C30 v3.12 or higher
 *					Microchip C18 v3.30 or higher
 *					HI-TECH PICC-18 PRO 9.63PL2 or higher
 * Company:         Microchip Technology, Inc.
 *
 * Author               Date    	Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Darren Wenn			03/08/07	Original
 * Howard Schlunder		06/20/07	Modified for release
 * Frank K. Yang                08/12/13        RLH IP device
 ********************************************************************/
#define __SNTP_C

#include "TCPIPConfig.h"

#include "TCPIP_Stack/TCPIP.h"

//#include "application.h"

// Defines how frequently to resynchronize the date/time (default: 10 minutes)
#define NTP_QUERY_INTERVAL		(1 * 60ull* 60ull * TICK_SECOND)

// Defines how long to wait to retry an update after a failure.
// Updates may take up to 6 seconds to fail, so this 14 second delay is actually only an 8-second retry.
//#define NTP_FAST_QUERY_INTERVAL	(14ull * TICK_SECOND)
#define NTP_FAST_QUERY_INTERVAL	(14ull * TICK_SECOND)

// Port for contacting NTP servers
//#define NTP_SERVER_PORT			(123ul)

// Reference Epoch to use.  (default: 01-Jan-1970 00:00:00)
#define NTP_EPOCH 				(86400ul * (365ul * 70ul + 17ul))

// Defines how long to wait before assuming the query has failed
#define NTP_REPLY_TIMEOUT		(6ul*TICK_SECOND)


//#ifdef WIFI_NET_TEST
//#define NTP_SERVER  "ntp" WIFI_NET_TEST_DOMAIN
//#else
//#define NTP_SERVER	"pool.ntp.org"  
//#define NTP_SERVER	"europe.pool.ntp.org"
//#define NTP_SERVER	"asia.pool.ntp.org"
//#define NTP_SERVER	"oceania.pool.ntp.org"
//#define NTP_SERVER	"north-america.pool.ntp.org"
//#define NTP_SERVER	"south-america.pool.ntp.org"
//#define NTP_SERVER	"africa.pool.ntp.org"
//#endif


// Defines the structure of an NTP packet
typedef struct
{
	struct
	{
		BYTE mode		: 3;	// NTP mode
		BYTE versionNumber 	: 3;	// SNTP version number
		BYTE leapIndicator	: 2;	// Leap second indicator
	} flags;						// Flags for the packet

	BYTE stratum;					// Stratum level of local clock
	CHAR poll;						// Poll interval
	CHAR precision;					// Precision (seconds to nearest power of 2)
	DWORD root_delay;				// Root delay between local machine and server
	DWORD root_dispersion;			// Root dispersion (maximum error)
	DWORD ref_identifier;			// Reference clock identifier
	DWORD ref_ts_secs;				// Reference timestamp (in seconds)
	DWORD ref_ts_fraq;				// Reference timestamp (fractions)
	DWORD orig_ts_secs;				// Origination timestamp (in seconds)
	DWORD orig_ts_fraq;				// Origination timestamp (fractions)
	DWORD recv_ts_secs;				// Time at which request arrived at sender (seconds)
	DWORD recv_ts_fraq;				// Time at which request arrived at sender (fractions)
	DWORD tx_ts_secs;				// Time at which request left sender (seconds)
	DWORD tx_ts_fraq;				// Time at which request left sender (fractions)
} NTP_PACKET;

// Seconds value obtained by last update
DWORD dwSNTPSeconds = 0;

// Tick count of last update
static DWORD dwLastUpdateTick = 0;


BYTE NTP_Server[40];
WORD NTP_Port;

DWORD SNTP_WaitTime = 0;


extern BYTE bSMTPDoneFlag;


typedef struct 
{
	BYTE year;
	BYTE month;
	BYTE mday;
	BYTE wday;
	BYTE hour;
	BYTE minute;
	BYTE second;
} DATE_TIME;


//extern BYTE TimeZone, IsDSTAdjust, IsSync;

BYTE TimeZone, IsDSTAdjust, IsSync;

BYTE IsSubmitbyUser = FALSE;

#define START_WDAY   4ul
#define START_YEAR   1970ul

#define MARCH    3
#define SUNDAY   0


void WriteUTC2RTC(void);
void rtt_localtime(DWORD res, DATE_TIME *time, int timezone, BYTE Daylight);
BYTE rtt_isleap(int year);
BYTE HEX2BCD(BYTE hex);
DWORD tmktime(DATE_TIME *t);


/*****************************************************************************
  Function:
	void SNTPClient(void)

  Summary:
	Periodically checks the current time from a pool of servers.

  Description:
	This function periodically checks a pool of time servers to obtain the
	current date/time.

  Precondition:
	UDP is initialized.

  Parameters:
	None

  Returns:
  	None
  	
  Remarks:
	This function requires once available UDP socket while processing, but
	frees that socket when the SNTP module is idle.
  ***************************************************************************/

void SNTPClient(void)
{
	NTP_PACKET			pkt;
	WORD		 		w;
	static DWORD		dwTimer=0, dwDNSTime=0;
	static UDP_SOCKET	MySocket = INVALID_UDP_SOCKET;
	static enum
	{
		SM_HOME = 0,
		SM_UDP_IS_OPENED,
		SM_UDP_SEND,
		SM_UDP_RECV,
		SM_SHORT_WAIT,
		SM_WAIT
	} SNTPState = SM_HOME;
	
	

        if (!IsSync)
           return;
           
           
       // if(!bSMTPDoneFlag) 
       //       return; 
        
        if (MySocket != INVALID_UDP_SOCKET &&  UDPSocketInfo[MySocket].smState != UDP_OPENED && UDPSocketInfo[MySocket].smState != UDP_CLOSED)
        {
           if (TickGet() - dwDNSTime > 3 *TICK_SECOND)
           {
           	dwDNSTime = TickGet();
           	UDPClose(MySocket);
           	SNTPState = SM_HOME;
           	return;
           }	
        }
        
        
	switch(SNTPState)
	{
		
		case SM_HOME:
		
                        if(IsSubmitbyUser || (TickGetDiv64K() - dwTimer > (NTP_QUERY_INTERVAL/65536ull)))
                        {

			    if(MySocket == INVALID_UDP_SOCKET)
			    {
                 	     
                 	       
                 	       MySocket = UDPOpenEx((DWORD)(PTR_BASE)NTP_Server,UDP_OPEN_RAM_HOST,0,NTP_Port);
                 	       dwTimer = TickGet();
                 	      
			       
                               IsSubmitbyUser = FALSE;
			    }
			    SNTPState++;
			    
		        }
			break;
			
		case SM_UDP_IS_OPENED:
			if(UDPIsOpened(MySocket) == TRUE)
			{
				SNTPState = SM_UDP_SEND;
				
			}
			else if(UDPIsClosed(MySocket) == TRUE)
			{
			   SNTPState = SM_HOME;
			   dwTimer = TickGet();
			   MySocket = INVALID_UDP_SOCKET;
			   
			   
			}
			break;


		case SM_UDP_SEND:
			// Open up the sending UDP socket
			//MySocket = UDPOpen(0, &Server, NTP_SERVER_PORT);
			// Make certain the socket can be written to
			if(!UDPIsPutReady(MySocket))
			{
				UDPClose(MySocket);
				SNTPState = SM_HOME;
				MySocket = INVALID_UDP_SOCKET;
				
				break;
			}

			// Transmit a time request packet
			memset(&pkt, 0, sizeof(pkt));
			pkt.flags.versionNumber = 3;	// NTP Version 3
			pkt.flags.mode = 3;				// NTP Client
			pkt.orig_ts_secs = swapl(NTP_EPOCH);
			UDPPutArray((BYTE*) &pkt, sizeof(pkt));	
			UDPFlush();	
			
			dwTimer = TickGet();
			SNTPState = SM_UDP_RECV;		
			break;

		case SM_UDP_RECV:
			// Look for a response time packet
			if(!UDPIsGetReady(MySocket)) 
			{
				if((TickGet()) - dwTimer > NTP_REPLY_TIMEOUT)
				{
					// Abort the request and wait until the next timeout period
					UDPClose(MySocket);
					//dwTimer = TickGetDiv64K();
					//SNTPState = SM_SHORT_WAIT;
					SNTPState = SM_HOME;
					MySocket = INVALID_UDP_SOCKET;
					
					break;
				}
				break;
			}
			
			// Get the response time packet
			w = UDPGetArray((BYTE*) &pkt, sizeof(pkt));
			UDPClose(MySocket);
			dwTimer = TickGetDiv64K();
			//SNTPState = SM_WAIT;
			SNTPState = SM_HOME;
			MySocket = INVALID_UDP_SOCKET;
			
			
			// Validate packet size
			if(w != sizeof(pkt)) 
			{
				break;	
			}
			
			// Set out local time to match the returned time
			dwLastUpdateTick = TickGet();
			dwSNTPSeconds = swapl(pkt.tx_ts_secs) - NTP_EPOCH;
			// Do rounding.  If the partial seconds is > 0.5 then add 1 to the seconds count.
			if(((BYTE*)&pkt.tx_ts_fraq)[0] & 0x80)
				dwSNTPSeconds++;
				
                        WriteUTC2RTC(); //write to the RTC
                       
			break;

		case SM_SHORT_WAIT:
			// Attempt to requery the NTP server after a specified NTP_FAST_QUERY_INTERVAL time (ex: 8 seconds) has elapsed.
			if(TickGetDiv64K() - dwTimer > (NTP_FAST_QUERY_INTERVAL/65536ull))
			{
				SNTPState = SM_HOME;
				MySocket = INVALID_UDP_SOCKET;
			}
			break;

		case SM_WAIT:
			// Requery the NTP server after a specified NTP_QUERY_INTERVAL time (ex: 10 minutes) has elapsed.
			if(TickGetDiv64K() - dwTimer > (NTP_QUERY_INTERVAL/65536ull))
			{
				SNTPState = SM_HOME;
				MySocket = INVALID_UDP_SOCKET;
			}

			break;
	}
}





BYTE rtt_isleap(int year)
{
      return (((year%4==0)&&(year%100!=0))||(year%400==0));
}


void rtt_localtime(DWORD utc, DATE_TIME *time, int timezone, BYTE Daylight)
{

    static BYTE DST_date[72] =//USA(Begin, end)     Europe(Begin, end)
                            {10,  3,         31, 27,    //2013,        
                             9,   2,         30, 26,    //2014,           
                             8,   1,         29, 25,    //2015,        
                             13,  6,         27, 30,    //2016,        
                             12,  5,         26, 29,    //2017,         
                             11,  4,         25, 28,    //2018,            
                             10,  3,         31, 27,    //2019,         
                             8,   1,         29, 25,    //2020,          
                             14,  7,         28, 31,    //2021,        
                             13,  6,         27, 30,    //2022,          
                             12,  5,         26, 29,    //2023,        
                             10,  3,         31, 27,    //2024,           
                             9,   12,        30, 26,    //2025,           
                             8,   1,         29, 25,    //2026,           
                             14,  7,         28, 31,    //2027,          
                             12,  5,         26, 29,    //2028,        
                             11,  4,         25, 28,    //2029,          
                             10,  3,         31, 27};   //2030,         


    WORD seconds;
    WORD minutes;
    WORD hours;
    WORD hoursClk;
    DWORD days;
    WORD year;
    BYTE monthArray[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31 }; 
    WORD month =0;
    BYTE y;
    
    
    utc += timezone * 60ul * 60ul;
    
    days = utc / 86400 - 10957;
    
    utc -= (days * 86400);
    
    hours = utc/3600;
    hoursClk = hours - 824;
    
    utc -= ((DWORD)hours*3600);
    
    minutes = utc / 60;
    
    utc -= (minutes * 60);
    
    seconds = utc;  
    
    year = 2000;
    
    while (((year % 4 == 0) && (days >= 366)) || ((year % 4 != 0) && (days >= 365))) 
    {
    	  if (((year % 4 == 0) && (year % 100 != 0)) || (year % 400 == 0)) 
    	  {
    	  	days -= 366; 
    	  }
        else 
        {
        	 days -= 365; 
        } 
        
         year++; 
     }
     // If the current year is a leap year, add another day to February 
      if (((year % 4 == 0) && (year % 100 != 0)) || (year % 400 == 0)) 
      {
      	 monthArray[1]++; 
      }
      // Determine the current month 
       while (days >= monthArray[month]) 
       {
       	    days -= monthArray[month]; 
       	    month++; 
       }
       month++; 
       days++;
       
    time->year = year-2000;
    time->mday = days;
    time->month = month;
    time->hour = hoursClk;
    time->minute = minutes;
    time->second = seconds;
    
    
    
    y = (BYTE)(time->year - 13);
    
    if (IsDSTAdjust)
    {
         if (Daylight == 1)  //USA
         {
         
         	if (time->month < 3 || time->month > 11)
         	   return;
         	if   ((time->month > 3  &&  time->month < 11) || 
         	     (time->month == 3  && time->mday > DST_date[4*y]) ||
         	     (time->month == 11 && time->mday < DST_date[4*y+1])||
         	     (time->month == 3  && time->mday == DST_date[4 * y] && time->hour >= 2) ||
         	     (time->month ==11  && time->mday == DST_date[4*y+1] && time->hour <= 2)
         	     )    
         	{
         	   time->hour += 1;
         	   return;
         	}
         }
         else if (Daylight == 2)  //Europe
         {
         	  if (time->month < 3 || time->month > 11)
         	     return;
         	  if  ((time->month > 3  && time->month < 10) || 
         	       (time->month == 3 && time->mday > DST_date[4*y+2]) ||
         	       (time->month ==10 && time->mday < DST_date[4*y+3])||
         	       (time->month == 3 && time->mday == DST_date[4 * y +2 ] && time->hour >= 1) ||
         	       (time->month ==10 && time->mday == DST_date[4*y+3] && time->hour <= 1)
         	       )    
         	  {
         	     time->hour += 1;
         	     return;
         	  }
         }
    }
   
}






void WriteUTC2RTC(void)
{
   static int ZoneAjust[30] = { -10,         //Hawaii                           
   	                  -9,         //Alaska                                   
                          -8,         //Pacific Time (US & Canada)              
                          -8,         //Tijuana, Baja California                
                          -7,         //Arizona                                 
                          -7,         //Mountain Time (US & Canada)             
                          -6,         //Central America                         
                          -6,         //Central Time (US & Canada)              
                          -6,         //Mexico City                             
                          -5,         //Lima, Quito, Rio Branco                 
                          -5,         //Eastern Time (US & Canada)             
                          -4,         //Atlantic Time (Canada)                 
                          -2,         //Mid-Atlantic                           
                           0,         //Casablanca, Monrovia                   
                           0,         //Dublin, Lisbon, London                
                           1,         //Amsterdam, Berlin, Rome, Vienna        
                           1,         //Brussels, Madrid, Paris                
                           2,         //Cairo                                  
                           2,         //Jerusalem                              
                           3,         //Moscow, St. Petersburg                 
                           3,         //Nairobi                                
                           7,         //Bangkok, Hanoi, Jakarta                
                           8,         //Beijing, Hong Kong, Urumqi             
                           8,         //Singapore                              
                           8,         //Taipei                                 
                           9,         //Tokyo                                  
                           9,         //Seoul                                  
                           10,        //Melbourne, Sydney                      
                           10,        //Guam, Port Moresby                     
                           12};	      //Auckland, Wellington
    static BYTE DayLightAdjust[30] = {0,     //Hawaii
   	                      1,     //Alaska                           
                              1,     //Pacific Time (US & Canada)       
                              1,     //Tijuana, Baja California         
                              0,     //Arizona                          
                              1,     //Mountain Time (US & Canada)      
                              0,     //Central America                  
                              1,     //Central Time (US & Canada)       
                              1,     //Mexico City                     
                              0,     //Lima, Quito, Rio Branco          
                              1,     //Eastern Time (US & Canada)      
                              1,     //Atlantic Time (Canada)          
                              1,     //Mid-Atlantic                    
                              0,     //Casablanca, Monrovia            
                              2,     //Dublin, Lisbon, London          
                              2,     //Amsterdam, Berlin, Rome, Vienna 
                              2,     //Brussels, Madrid, Paris         
                              2,     //Cairo                           
                              2,     //Jerusalem                       
                              2,     //Moscow, St. Petersburg          
                              0,     //Nairobi                         
                              0,     //Bangkok, Hanoi, Jakarta         
                              0,     //Beijing, Hong Kong, Urumqi      
                              0,     //Singapore                      
                              0,     //Taipei                          
                              0,     //Tokyo                           
                              0,     //Seoul                           
                              0,     //Melbourne, Sydney               
                              0,     //Guam, Port Moresby              
                              0};    //Auckland, Wellington 
      DATE_TIME    Timedate;
      rtccTime     localTime;
      rtccDate     localDate;
            
      rtt_localtime(dwSNTPSeconds, &Timedate, ZoneAjust[TimeZone],DayLightAdjust[TimeZone]);
      
      localDate.year = HEX2BCD(Timedate.year);
      localDate.mon =  HEX2BCD(Timedate.month);
      localDate.mday = HEX2BCD(Timedate.mday);
      localDate.wday = 1;
      localTime.hour = HEX2BCD(Timedate.hour);
      localTime.min  = HEX2BCD(Timedate.minute);
      localTime.sec  = HEX2BCD(Timedate.second);
      
      RtccSetTimeDate(localTime.l, localDate.l);
      //RtccWriteTimeDate(&temppTimeDate, TRUE);

}

/*****************************************************************************
  Function:
	DWORD SNTPGetUTCSeconds(void)

  Summary:
	Obtains the current time from the SNTP module.

  Description:
	This function obtains the current time as reported by the SNTP module.  
	Use this value for absolute time stamping.  The value returned is (by
	default) the number of seconds since 01-Jan-1970 00:00:00.

  Precondition:
	None

  Parameters:
	None

  Returns:
  	The number of seconds since the Epoch.  (Default 01-Jan-1970 00:00:00)
  	
  Remarks:
	Do not use this function for time difference measurements.  The Tick
	module is more appropriate for those requirements.
  ***************************************************************************/
DWORD SNTPGetUTCSeconds(void)
{
	DWORD dwTickDelta;
	DWORD dwTick;

	// Update the dwSNTPSeconds variable with the number of seconds 
	// that has elapsed
	dwTick = TickGet();
	dwTickDelta = dwTick - dwLastUpdateTick;
	while(dwTickDelta > TICK_SECOND)
	{
		dwSNTPSeconds++;
		dwTickDelta -= TICK_SECOND;
	}
	
	// Save the tick and residual fractional seconds for the next call
	dwLastUpdateTick = dwTick - dwTickDelta;

	return dwSNTPSeconds;
}


BYTE HEX2BCD(BYTE hex)
{
   BYTE bcd;
   bcd =(hex/10) << 4;
   bcd = bcd | (hex % 10);
   return bcd;	
}


//时间转化
void LocalTime2UTC(rtccTime* pTm, rtccDate* pDt, QWORD *r)
{
    DATE_TIME tmDate;
    DWORD     UTCSeconds;
    QWORD     UTCMiSeconds;
    BYTE      Daylight;
    int       y;
    static int ZoneAjust[30] = { -10,         //Hawaii                           
   	                  -9,         //Alaska                                   
                          -8,         //Pacific Time (US & Canada)              
                          -8,         //Tijuana, Baja California                
                          -7,         //Arizona                                 
                          -7,         //Mountain Time (US & Canada)             
                          -6,         //Central America                         
                          -6,         //Central Time (US & Canada)              
                          -6,         //Mexico City                             
                          -5,         //Lima, Quito, Rio Branco                 
                          -5,         //Eastern Time (US & Canada)             
                          -4,         //Atlantic Time (Canada)                 
                          -2,         //Mid-Atlantic                           
                           0,         //Casablanca, Monrovia                   
                           0,         //Dublin, Lisbon, London                
                           1,         //Amsterdam, Berlin, Rome, Vienna        
                           1,         //Brussels, Madrid, Paris                
                           2,         //Cairo                                  
                           2,         //Jerusalem                              
                           3,         //Moscow, St. Petersburg                 
                           3,         //Nairobi                                
                           7,         //Bangkok, Hanoi, Jakarta                
                           8,         //Beijing, Hong Kong, Urumqi             
                           8,         //Singapore                              
                           8,         //Taipei                                 
                           9,         //Tokyo                                  
                           9,         //Seoul                                  
                           10,        //Melbourne, Sydney                      
                           10,        //Guam, Port Moresby                     
                           12};	      //Auckland, Wellington
    static BYTE DayLightAdjust[30] = {0,     //Hawaii
   	                      1,     //Alaska                           
                              1,     //Pacific Time (US & Canada)       
                              1,     //Tijuana, Baja California         
                              0,     //Arizona                          
                              1,     //Mountain Time (US & Canada)      
                              0,     //Central America                  
                              1,     //Central Time (US & Canada)       
                              1,     //Mexico City                     
                              0,     //Lima, Quito, Rio Branco          
                              1,     //Eastern Time (US & Canada)      
                              1,     //Atlantic Time (Canada)          
                              1,     //Mid-Atlantic                    
                              0,     //Casablanca, Monrovia            
                              2,     //Dublin, Lisbon, London          
                              2,     //Amsterdam, Berlin, Rome, Vienna 
                              2,     //Brussels, Madrid, Paris         
                              2,     //Cairo                           
                              2,     //Jerusalem                       
                              2,     //Moscow, St. Petersburg          
                              0,     //Nairobi                         
                              0,     //Bangkok, Hanoi, Jakarta         
                              0,     //Beijing, Hong Kong, Urumqi      
                              0,     //Singapore                      
                              0,     //Taipei                          
                              0,     //Tokyo                           
                              0,     //Seoul                           
                              0,     //Melbourne, Sydney               
                              0,     //Guam, Port Moresby              
                              0};    //Auckland, Wellington 
    
 
    static BYTE DST_date[72] =//USA(Begin, end)     Europe(Begin, end)
                            {10,  3,         31, 27,    //2013,        
                             9,   2,         30, 26,    //2014,           
                             8,   1,         29, 25,    //2015,        
                             13,  6,         27, 30,    //2016,        
                             12,  5,         26, 29,    //2017,         
                             11,  4,         25, 28,    //2018,            
                             10,  3,         31, 27,    //2019,         
                             8,   1,         29, 25,    //2020,          
                             14,  7,         28, 31,    //2021,        
                             13,  6,         27, 30,    //2022,          
                             12,  5,         26, 29,    //2023,        
                             10,  3,         31, 27,    //2024,           
                             9,   12,        30, 26,    //2025,           
                             8,   1,         29, 25,    //2026,           
                             14,  7,         28, 31,    //2027,          
                             12,  5,         26, 29,    //2028,        
                             11,  4,         25, 28,    //2029,          
                             10,  3,         31, 27};   //2030,         
   
    if (IsDSTAdjust)
    {
         Daylight = DayLightAdjust[TimeZone];
         if (Daylight == 1)  //USA
         {
         
         	y = (BYTE)(pDt->year - 13);
         	
         	//if (pDt->mon < 3 || pDt->mon > 11)
         	//   return;
         	if   ((pDt->mon > 3  &&  pDt->mon < 11) || 
         	     (pDt->mon == 3  && pDt->mday > DST_date[4*y]) ||
         	     (pDt->mon == 11 && pDt->mday < DST_date[4*y+1])||
         	     (pDt->mon == 3  && pDt->mday == DST_date[4*y] && pTm->hour >= 2) ||
         	     (pDt->mon ==11  && pDt->mday == DST_date[4*y+1] && pTm->hour <= 2)
         	     )    
         	{
         	   pTm->hour -= 1;
         	}
         }
         else if (Daylight == 2)  //Europe
         {
         	if  ((pDt->mon > 3  && pDt->mon < 10) || 
         	     (pDt->mon == 3 && pDt->mday > DST_date[4*y+2]) ||
         	     (pDt->mon ==10 && pDt->mday < DST_date[4*y+3])||
         	     (pDt->mon == 3 && pDt->mday == DST_date[4*y +2 ] && pTm->hour >= 1) ||
         	     (pDt->mon ==10 && pDt->mday == DST_date[4*y+3] && pTm->hour <= 1)
         	     )    
         	{
         	   pTm->hour -= 1;
         	}
         }
    }  
   
    tmDate.year = (pDt->year>>4) * 10 + (pDt->year & 0x0f);
    tmDate.month =  (pDt->mon>>4) * 10 + (pDt->mon & 0x0f);  
    tmDate.mday = (pDt->mday>>4) * 10 + (pDt->mday & 0x0f); 
    tmDate.hour = (pTm->hour>>4) * 10 + (pTm->hour & 0x0f);
    tmDate.minute = (pTm->min>>4) * 10 + (pTm->min & 0x0f);
    tmDate.second = (pTm->sec>>4) * 10 + (pTm->sec & 0x0f);

    //time_zone = ZoneAjust[TimeZone];
    UTCSeconds = tmktime(&tmDate);
    
    *r = (QWORD)UTCSeconds* 1000;
    //UTCSeconds += ZoneAjust[TimeZone] * 3600ul;  //TimeZone is in gloable variable, and is assigned in CustomsHTTPApp.c
    //return UTCMiSeconds; //UTC (ms)
}

DWORD  tmktime(DATE_TIME *t)
{  
    unsigned int year, mon, day, hour, min, sec;
    DWORD days, seconds;
    unsigned int y1, y2, y3;
        static int ZoneAjust[30] = { -10,         //Hawaii                           
   	                  -9,         //Alaska                                   
                          -8,         //Pacific Time (US & Canada)              
                          -8,         //Tijuana, Baja California                
                          -7,         //Arizona                                 
                          -7,         //Mountain Time (US & Canada)             
                          -6,         //Central America                         
                          -6,         //Central Time (US & Canada)              
                          -6,         //Mexico City                             
                          -5,         //Lima, Quito, Rio Branco                 
                          -5,         //Eastern Time (US & Canada)             
                          -4,         //Atlantic Time (Canada)                 
                          -2,         //Mid-Atlantic                           
                           0,         //Casablanca, Monrovia                   
                           0,         //Dublin, Lisbon, London                
                           1,         //Amsterdam, Berlin, Rome, Vienna        
                           1,         //Brussels, Madrid, Paris                
                           2,         //Cairo                                  
                           2,         //Jerusalem                              
                           3,         //Moscow, St. Petersburg                 
                           3,         //Nairobi                                
                           7,         //Bangkok, Hanoi, Jakarta                
                           8,         //Beijing, Hong Kong, Urumqi             
                           8,         //Singapore                              
                           8,         //Taipei                                 
                           9,         //Tokyo                                  
                           9,         //Seoul                                  
                           10,        //Melbourne, Sydney                      
                           10,        //Guam, Port Moresby                     
                           12};	      //Auckland, Wellington
    
    year = t->year + 2000;
    mon  = t->month;
    day  = t->mday;
    hour = t->hour;
    min  = t->minute;
    sec  = t->second;

    /* 1..12 -> 11,12,1..10 */  
    if (0 >= (int) (mon -= 2)) 
    {  
        mon += 12;  /* Puts Feb last since it has leap day */  
        year -= 1;  
    }  
    y1 = year/4;
    y2 = year/100;
    y3 = year/400;
    days = y1 - y2 + y3 + 367*mon/12 + day + year*365 - 719499;
    seconds = ((days * 24ul + hour - ZoneAjust[TimeZone]) * 60ul + min)*60ul + sec;

    return seconds;
    /****
    return ((((DWORD)  
          (year/4 - year/100 + year/400 + 367*mon/12 + day) +  
          year*365 - 719499  
        )*24 + hour // now have hours   
      )*60 + min // now have minutes   
    )*60 + sec; // finally seconds   
    ***/
}  




