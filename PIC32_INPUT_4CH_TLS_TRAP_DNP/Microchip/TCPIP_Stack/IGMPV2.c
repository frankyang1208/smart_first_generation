/*********************************************************************
 *
 *  Internet Group  Internet Group Management Protocol V2(host)
 *  Module for Microchip TCP/IP Stack
 *  Host Report, Add specified group  and leave specified group to rouer.
 *********************************************************************
 * FileName:        IGMPV2.c
 * Dependencies:    IP, 
 * Processor:       PIC18, PIC24F, PIC24H, dsPIC30F, dsPIC33F, PIC32
 * Compiler:        Microchip C32 v1.05 or higher
 *					Microchip C30 v3.12 or higher
 *					Microchip C18 v3.30 or higher
 *					HI-TECH PICC-18 PRO 9.63PL2 or higher
 * Description:     Support IGMP V2 only
 * Company:         RLH Industries, Inc.
 *
 * Author               Date    	Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Frank K Yang		03/17/2014	Original
 ********************************************************************/
#define __IGMPV2_C

#include "TCPIP_Stack/TCPIP.h"




#if defined(STACK_USE_IGMPV2)

#define ALLHOST_IP_ADDR_BYTE1        (224ul)
#define ALLHOST_IP_ADDR_BYTE2        (0ul)
#define ALLHOST_IP_ADDR_BYTE3        (0ul)
#define ALLHOST_IP_ADDR_BYTE4        (1ul)

#define ALLROUTER_IP_ADDR_BYTE1      (224ul)
#define ALLROUTER_IP_ADDR_BYTE2      (0ul)
#define ALLROUTER_IP_ADDR_BYTE3      (0ul)
#define ALLROUTER_IP_ADDR_BYTE4      (2ul)




/* IGMP timer */
#define IGMP_V1_DELAYING_MEMBER_TMR     (10ul)
#define IGMP_V2_DELAYING_MEMBER_TMR     (10ul)
#define IGMP_JOIN_INIT_MEMBER_TMR       (18ul)
#define IGMP_JOIN_DELAYING_MEMBER_TMR   (4ul)
#define IGMP_JOIN_PERIOD_MEMEBER_TMR    (60ul * 5ul)
#define IGMP_LEAVE_DELAYING_MEMBER_TMR  (2ul)
#define IGMP_REPORT_MEMBER_TMR          (10ul)



#define INIT_JOIN_REPORT               (0u)
#define DELAY_JOIN_REPORT              (1u)
#define PERIOD_JOIN_REPORT             (2u)



#define IGMP_REPORT_LEAVE              0
#define IGMP_REPORT_JOIN               1
#define IGMP_REPORT_QUERY              2


#define IGMP_V1                        0
#define IGMP_V2                        1


#define IGMP_TTL                       1

#define IGMP_TIMERS                    3


/*
 * IGMP message types, including version number.
 */
#define IGMP_MEMB_QUERY                0x11  /* Membership query         */
#define IGMP_V1_MEMB_REPORT            0x12  /* Ver. 1 membership report */
#define IGMP_V2_MEMB_REPORT            0x16  /* Ver. 2 membership report */
#define IGMP_LEAVE_GROUP               0x17  /* Leave-group message      */



typedef struct
{
	BYTE vType;
	BYTE vMaxResponseTime;
	WORD wChecksum;
	IP_ADDR vGroupAddr;
} IGMP_PACKET;


//IGMP Control Block
struct
{
    BYTE  vReportType;    // 0: Leave   1: Join  2:Response Query
    BYTE  vStartTimer;
    WORD  wMaxResTime;
    DWORD qTimer;
} IGMPControl[3];


enum
{
	SM_REPORT_LEAVE = 0,
	SM_REPORT_JOIN,
	SM_REPORT_QUERY
} IGMPState;


static NODE_INFO Host, Router;



static IGMP_PACKET IGMPPacket;

static BYTE JoinReportType;
/*****************************************************************************
  Function:
	void ICMPV2Init(void)

  Summary:
	Initializes the ICMPV2 module.

  Description:
	Initializes the ICMPV2 module.  This function put system host (224.0.0.1) and 
	routers(224.0.0.2) to hash table filter

  Precondition:
	None

  Parameters:
	None

  Returns:
  	None
  	
  Remarks:
	This function is called only one during lifetime of the application.
  ***************************************************************************/
void  IGMPV2Init(void)
{

  //NODE_INFO remoteNodeInfo;
//BYTE i;
  
  Host.IPAddr.Val   = ALLHOST_IP_ADDR_BYTE1 | ALLHOST_IP_ADDR_BYTE2<<8ul | ALLHOST_IP_ADDR_BYTE3<<16ul | ALLHOST_IP_ADDR_BYTE4<<24ul;
  Router.IPAddr.Val = ALLROUTER_IP_ADDR_BYTE1 | ALLROUTER_IP_ADDR_BYTE2<<8ul | ALLROUTER_IP_ADDR_BYTE3<<16ul | ALLROUTER_IP_ADDR_BYTE4<<24ul;
  
  IGMPIP2MulticastMAC(Host.IPAddr, &Host);
  
  SetRXHashTableEntry(Host.MACAddr);
  
  IGMPIP2MulticastMAC(Router.IPAddr, &Router);
  
  SetRXHashTableEntry(Router.MACAddr);
  //for (i=0; i<IGMP_TIMERS; i++)
  //{
  //   IGMPControl[i].vStartTimer = FALSE;
  //}
}

/*****************************************************************************
  Function:
	ClearRxHashTableEntry(void)

  Summary:
	As a simple compromise, you can call SetRXHashTableEntry() using a 
 	00-00-00-00-00-00 destination MAC address, which will clear the entire hash table 
 	and disable the hash table filter. This will allow you to then re-add the necessary 
 	destination address(es).

  Description:
        none

  Precondition:
	none

  Parameters:
	None

  Returns:
  	None
  ***************************************************************************/
void ClearRxHashTableEntry(void) 
{
   MAC_ADDR DestMACAddr;
   DestMACAddr.v[0] = 0;
   DestMACAddr.v[1] = 0;
   DestMACAddr.v[2] = 0;
   DestMACAddr.v[3] = 0;
   DestMACAddr.v[4] = 0;
   DestMACAddr.v[5] = 0;
   SetRXHashTableEntry(DestMACAddr);
}



/*****************************************************************************
  Function:
	IGMPIP2MulticastMAC(IP_ADDR ipaddress, NODE_INFO *remoteSockInfo)

  Summary:
	calculate the remote node when multicast

  Description:
        none

  Precondition:
	none

  Parameters:
	None

  Returns:
  	None
  ***************************************************************************/
void IGMPIP2MulticastMAC(IP_ADDR ipaddress, NODE_INFO *remoteSockInfo)
{
       
	remoteSockInfo->IPAddr.Val = ipaddress.Val;	
	remoteSockInfo->MACAddr.v[0] = 0x01;
	remoteSockInfo->MACAddr.v[1] = 0x00;
	remoteSockInfo->MACAddr.v[2] = 0x5e;
	
	if (MulticastIP.v[1] >= 128)
	{
	   remoteSockInfo->MACAddr.v[3] = ipaddress.v[1] - 128 ;     	
	}
	else 
	{
	   remoteSockInfo->MACAddr.v[3] = ipaddress.v[1] ;
	}
	
	remoteSockInfo->MACAddr.v[4] = ipaddress.v[2];
	remoteSockInfo->MACAddr.v[5] = ipaddress.v[3];
}

/*****************************************************************************
  Function:
	IGMPJoinGroup(IP_ADDR ipaddress)

  Summary:
	Join a Group.

  Description:
        none

  Precondition:
	ipaddress: the ip address is the group address the host want to join

  Parameters:
	None

  Returns:
  	None
  ***************************************************************************/
//void IGMPJoinGroup(IP_ADDR ipaddress)
void IGMPJoinGroup(BYTE Type)
{
     IGMPControl[IGMP_REPORT_JOIN].vReportType = IGMP_REPORT_JOIN;
     IGMPControl[IGMP_REPORT_JOIN].vStartTimer = TRUE;
     switch (Type)
     {
         case INIT_JOIN_REPORT:
             IGMPControl[IGMP_REPORT_JOIN].wMaxResTime = IGMP_JOIN_INIT_MEMBER_TMR;

             break;
         case DELAY_JOIN_REPORT:
             IGMPControl[IGMP_REPORT_JOIN].wMaxResTime = IGMP_JOIN_DELAYING_MEMBER_TMR;

             break;
         case PERIOD_JOIN_REPORT:
             IGMPControl[IGMP_REPORT_JOIN].wMaxResTime = IGMP_JOIN_PERIOD_MEMEBER_TMR;

             break;
         default:
             IGMPControl[IGMP_REPORT_JOIN].wMaxResTime = IGMP_JOIN_DELAYING_MEMBER_TMR;
             break;
     }
     JoinReportType = Type;
     IGMPControl[IGMP_REPORT_JOIN].qTimer = TickGet();
}



/*****************************************************************************
  Function:
	IGMPLeaveGroup(IP_ADDR ipaddress)

  Summary:
	Leave a Group.

  Description:
        none

  Precondition:
	ipaddress: the ip address is the group address the host want to leave

  Parameters:
	None

  Returns:
  	None
  ***************************************************************************/
//void IGMPLeaveGroup(IP_ADDR ipaddress)
void IGMPLeaveGroup(void)
{
     //ClearRxHashTableEntry();
     //IGMPV2Init();  //put all hosts(224.0.0.1) and all routers(224.0.0.2) to hash table again
     //IGMPReport(ipaddress, IGMP_REPORT_LEAVE);
     //IGMPReport(ipaddress, IGMP_REPORT_LEAVE, IGMP_V2, 0);
     IGMPControl[IGMP_REPORT_LEAVE].vReportType = IGMP_REPORT_LEAVE;
     IGMPControl[IGMP_REPORT_LEAVE].vStartTimer = TRUE;
     IGMPControl[IGMP_REPORT_LEAVE].wMaxResTime = IGMP_LEAVE_DELAYING_MEMBER_TMR;
     IGMPControl[IGMP_REPORT_LEAVE].qTimer = TickGet();
}





/*****************************************************************************
  Function:
	void GMPHeardReport(void)

  Summary:

  Description:
        If the device heard a report from other device, then stop sending out the current multicast ip address report
        just stop the timer.

  Precondition:
	none

  Parameters:
        none

  Returns:
  	None
  ***************************************************************************/
void IGMPHeardReport(void)
{
   IGMPControl[IGMP_REPORT_QUERY].vStartTimer = FALSE; 
   IGMPControl[IGMP_REPORT_JOIN].vStartTimer = FALSE;
}

/*****************************************************************************
  Function:
	void IGMPHeardQuery(void)

  Summary:

  Description:
        If the device heard a query, then start a timer, when time out then send out 
        the current multicast ip address.

  Precondition:
	none

  Parameters:
        none

  Returns:
  	None
  ***************************************************************************/
void IGMPHeardQuery(void)
{
   IGMPControl[IGMP_REPORT_QUERY].vStartTimer = TRUE;
   IGMPControl[IGMP_REPORT_QUERY].wMaxResTime = IGMP_REPORT_MEMBER_TMR;
   IGMPControl[IGMP_REPORT_QUERY].vReportType = IGMP_REPORT_QUERY; 
   IGMPControl[IGMP_REPORT_QUERY].qTimer = TickGet();
   //IGMPReport(MulticastIP, IGMP_REPORT_QUERY, IGMP_V2, vMaxResponseTime);
}

/*****************************************************************************
  Function:
	void IGMPReport(IP_ADDR ipaddress, BYTE vType, BYTE vVersion)

  Summary:

  Description:
        none

  Precondition:
	none

  Parameters:
	ipaddress: report the address as joining or leaving multicast address;
	vType:   IGMP_V1_MEMB_REPORT            0x12  
	         IGMP_V2_MEMB_REPORT            0x16 
	         IGMP_LEAVE_GROUP               0x17 
	vVersion:  IGMP_V1, IGMP_V2

  Returns:
  	None
  ***************************************************************************/
void IGMPReport(IP_ADDR ipaddress, BYTE vType, BYTE vVersion, BYTE Response)
{
   if (vType == IGMP_REPORT_JOIN || vType == IGMP_REPORT_QUERY)
   {
       if (vVersion == IGMP_V2)
       {
          IGMPPacket.vType = IGMP_V2_MEMB_REPORT;
       }
       else  if (vVersion == IGMP_V1)
       {
       	  IGMPPacket.vType = IGMP_V1_MEMB_REPORT;
       }
    }       
    else if (vType == IGMP_REPORT_LEAVE)
    {
    	IGMPPacket.vType = IGMP_LEAVE_GROUP;
    	
    } 
    if (Response)
    {
    	IGMPPacket.vMaxResponseTime = Response;
    }
    else 
    {
            if (vVersion == IGMP_V2)
            {
               IGMPPacket.vMaxResponseTime = IGMP_V2_DELAYING_MEMBER_TMR;
            }
            else  if (vVersion == IGMP_V1)
            {
               IGMPPacket.vMaxResponseTime = IGMP_V1_DELAYING_MEMBER_TMR;
            }
   }
   IGMPPacket.wChecksum = 0x0000;
   IGMPPacket.vGroupAddr.Val = ipaddress.Val;
   IGMPPacket.wChecksum = CalcIPChecksum((BYTE*)&IGMPPacket, sizeof(IGMPPacket));
}




/*********************************************************************
 * Function:        void IGMPProcess(void)
 *
 * PreCondition:    MAC buffer contains IGMP type packet.
 *
 * Parameters:
	remoteNode - The remote node that sent this segment.
	localIP - The destination IP address for this segment.
	len - Total length of the UDP segment.
	
 * Return Values:
  	TRUE - A valid packet is waiting and the stack applications should be
  		called to handle it.
  	FALSE - The packet was discarded.
 ********************************************************************/
BOOL IGMPProcess(NODE_INFO *remoteNode,WORD len)
{
	
	IGMP_PACKET             s, pseudo;  //64 bit variable because IGMP head is 64 bits
	
//	IP_HEADER               ipheader;
//	static NODE_INFO        remoteNodeInfo;
	DWORD_VAL		checksums;
  
	// Obtain the IGMP header Type, Code, and Checksum fields
        MACGetArray((BYTE*)&s, sizeof(s));

        if (s.wChecksum)
        {
            pseudo.vType = s.vType;
            pseudo.vMaxResponseTime = s.vMaxResponseTime;
            pseudo.wChecksum = 0;
            pseudo.vGroupAddr.Val = s.vGroupAddr.Val;
            
            checksums.w[0] = CalcIPChecksum((BYTE*)&pseudo, sizeof(IGMP_PACKET));
            
            IPSetRxBuffer(0);
            checksums.w[1] = CalcIPBufferChecksum(len);

            if(checksums.w[0] != checksums.w[1])
	          {
	              MACDiscardRx();
	              return FALSE;
	          }

        }
        
        if (remoteNode->IPAddr.Val != Router.IPAddr.Val && remoteNode->IPAddr.Val != Host.IPAddr.Val)
        {
        	MACDiscardRx();
	        return FALSE;
        }
        
       
	     if(s.vType == IGMP_MEMB_QUERY)
	     {
	         if (s.vGroupAddr.Val != 0x0000  && s.vGroupAddr.Val != MulticastIP.Val)  // Query for a special Address, and the address is not same the device's.
	         {
	                MACDiscardRx();
	                return FALSE;	
	         }
	         else 
	         {
	            IGMPHeardQuery();
	         }
       }
       else if (s.vType == IGMP_V1_MEMB_REPORT || s.vType == IGMP_V2_MEMB_REPORT)
       {
       	  if (s.vGroupAddr.Val == MulticastIP.Val)
       	  {
       	       IGMPHeardReport();
       	  }
       	  else 
       	  {
              MACDiscardRx();
              return FALSE;
       	  }
       }
       return TRUE;
}


/*****************************************************************************
  Function:
	void IGMPFlush(void)

  Description:
	Flushes the IGMPPacket and build a new IP Packet ,forces all data to be sent.


  Parameters:
	None

  Returns:
	None
	
  ***************************************************************************/
void IGMPFlush(void)
{
     while(!IPIsTxReady());
     MACSetWritePtr(BASE_TX_ADDR + sizeof(ETHER_HEADER));
     IPPutHeader(&Router, IP_PROT_IGMP, sizeof(IGMPPacket));
     MACPutArray((BYTE*)&IGMPPacket, sizeof(IGMPPacket));
     MACFlush();	
}


/*****************************************************************************
  Function:
	void IGMPTask(void)

  Summary:
	Performs IGMP Timers.
	
  Description:
	none

  Precondition:
	Multicast is enabled, and IGMPControl was set.

  Parameters:
	None

  Return Values:
  	None
  	
***************************************************************************/

void IGMPTask(void)
{
  
  BYTE i;
//  NODE_INFO remoteNodeInfo;
  
//  if (!IsMulticast)   
//      return;
     
  for (i=0; i<IGMP_TIMERS; i++)
  {   
     if (IGMPControl[i].vStartTimer)
     {
         if (TickGet() - IGMPControl[i].qTimer < IGMPControl[i].wMaxResTime * TICK_SECOND)
             continue;
         
         
         if (i == IGMP_REPORT_LEAVE)
         {
         	IGMPControl[i].vStartTimer = FALSE;
         	IGMPControl[IGMP_REPORT_JOIN].vStartTimer = FALSE;
         	IGMPReport(LeaveMulticastIP, IGMP_REPORT_LEAVE, IGMP_V2, 0);
         	IGMPFlush();
         	
         }
         else if (i == IGMP_REPORT_JOIN)
         {
               IGMPReport(MulticastIP, IGMP_REPORT_JOIN, IGMP_V2, 0);
               IGMPControl[i].qTimer = TickGet();
               IGMPFlush();
               if (JoinReportType != PERIOD_JOIN_REPORT)
               {
               	   IGMPJoinGroup(PERIOD_JOIN_REPORT);
               }
         }
         else if (i == IGMP_REPORT_QUERY) 
         {
        	IGMPControl[i].vStartTimer = FALSE;
        	IGMPReport(MulticastIP, IGMP_REPORT_QUERY, IGMP_V2, IGMPControl[i].wMaxResTime);
        	IGMPFlush();
         }  
     }
   }

}



#endif

