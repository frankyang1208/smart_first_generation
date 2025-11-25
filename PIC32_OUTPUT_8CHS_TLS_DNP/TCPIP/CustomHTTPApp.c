/*********************************************************************
 *
 *  Application to HTTP2 Server
 *  Support for HTTP2 module in Microchip TCP/IP Stack
 *	 -Implements the application 
 *	 -Reference: RFC 1002
 *
 *********************************************************************
 * FileName:        CustomHTTPApp.c
 * Dependencies:    TCP/IP stack
 * Processor:       PIC18
 * Compiler:        Microchip C18 v3.30 or higher
  * Company:         RLH Industries, Inc.
 *
 * Author               Date    Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Frank K. Yang     	10/25/2017
 ********************************************************************/
#define __CUSTOMHTTPAPP_C



#include "TCPIP_Stack/TCPIP.h"
#include "main.h"		// Needed for SaveAppConfig() prototype
#include "application.h"
#include "smtpapp.h"
#include "TCPIP_Stack/SNMP.h"
#include "TCPIP_Stack/SNMPv3.h"
#include "TCPIP_Stack/SMTP.h"


/****************************************************************************
  Section:
	Function Prototypes and Memory Globalizers
  ***************************************************************************/
BYTE HTTPNeedsAuth(BYTE* cFile);
BYTE HTTPCheckAuth(BYTE* cUser, BYTE* cPass); 
HTTP_IO_RESULT HTTPExecuteGet(void);
HTTP_IO_RESULT HTTPExecutePost(void);
static HTTP_IO_RESULT HTTPPostEmail(void);
//static HTTP_IO_RESULT HTTPPostContact(BYTE index);
//static HTTP_IO_RESULT HTTPPostIPAddr_1(void);
static HTTP_IO_RESULT HTTPPostPassword(void);
static HTTP_IO_RESULT HTTPPostConfig(void);
static HTTP_IO_RESULT HTTPPostSNMPCommunity(void);
static HTTP_IO_RESULT HTTPPostDate(void);
static HTTP_IO_RESULT  HTTPPostUpdateFirmware(void);
BOOL CheckIsValidMulticastIP(IP_ADDR addr);

#if defined(STACK_USE_MODBUS_TCP_SERVER)
static HTTP_IO_RESULT HTTPPostModBus(void);
#endif

static HTTP_IO_RESULT HTTPPostResetPassword(void);
static HTTP_IO_RESULT HTTPPostListening(void);
static HTTP_IO_RESULT HTTPPostSetFactory(void);
#if defined(STACK_USE_DNPV3)
static HTTP_IO_RESULT HTTPPostDNPv3(void);
#endif
static HTTP_IO_RESULT HTTPPostRelay(void);

void HTTPPrint_builddate(void);
void HTTPPrint_tcpipversion(void);
void HTTPPrint_version(void);
void HTTPPrintIP(IP_ADDR ip);
void HTTPPrint_config_hostname(void);
void HTTPPrint_smtp_server(void);
void HTTPPrint_smtp_user(void);
void HTTPPrint_smtp_pass(void);
void HTTPPrint_smtp_from(void);
void HTTPPrint_smtp_to(void);
void HTTPPrint_smtp_cc(void);
void HTTPPrint_egap(void);
void HTTPPrint_ptime(WORD i);
void HTTPPrint_smtp_port(void);
void HTTPPrint_config_dhcpchecked(void);
void HTTPPrint_config_ip(void);
void HTTPPrint_config_gw(void);
void HTTPPrint_config_subnet(void);
void HTTPPrint_config_dns1(void);
void HTTPPrint_config_dns2(void);
void HTTPPrint_config_mac(void);
void HTTPPrint_reboot(void);
void HTTPPrint_rebootaddr(void);
void HTTPPrint_status_ok(void);
void HTTPPrint_reset_ok(void);
void HTTPPrint_status_fail(void);
void HTTPPrint_hellomsg(void);
BYTE BCDTOBYTE(BYTE bcd);
void ConfigFactoryDefault(void);
void PrintIP2Buff(IP_ADDR ip, BYTE *Buff);
extern BYTE IsValidEmailAddress(BYTE *str);
extern void SaveAppConfig(const APP_CONFIG *ptrAppConfig);
extern void AddEmail2Queue(BYTE EmailType, BYTE NumberContact, BYTE Type, IP_ADDR mIP);
void JumpToBootloader(void);


// Sticky status message variable.
// This is used to indicated whether or not the previous POST operation was 
// successful.  The application uses these to store status messages when a 
// POST operation redirects.  This lets the application provide status messages
// after a redirect, when connection instance data has already been lost.
static BOOL lastSuccess = FALSE;

// Stick status message variable.  See lastSuccess for details.
static BOOL lastFailure = FALSE;

// Stick status message variable.  See lastSuccess for details.
static BOOL lastincorrect = FALSE;

//extern BYTE StringBuffer[]; 

extern APP_CONFIG AppConfig;
extern void ResetEmail(void);
extern TRAP_INFO trapInfo;
extern void SetTrapCtrDataStructure(void);

static rtccTime     gTime;
static rtccDate     gDate;


/****************************************************************************
  Section:
	Authorization Handlers
  ***************************************************************************/
  
/*****************************************************************************
  Function:
	BYTE HTTPNeedsAuth(BYTE* cFile)
	
  Internal:
  	See documentation in the TCP/IP Stack API or HTTP2.h for details.
  ***************************************************************************/
BYTE HTTPNeedsAuth(BYTE* cFile)
{
	
	// If the filename begins with the folder "protect", then require auth
	//if(memcmppgm2ram(cFile, (ROM void*)"protect", 7) == 0)
	//	return 0x00;		// Authentication will be needed later

	// If the filename begins with the folder "ipaddr", then require auth
	//else if(memcmppgm2ram(cFile, (ROM void*)"contact", 7) == 0)
	//	return 0x00;		// Authentication will be needed later
		
        // If the filename begins with the folder "email", then require auth
  //      else if(memcmppgm2ram(cFile, (ROM void*)"email", 5) == 0)
	//	return 0x00;		// Authentication will be needed later	
		
	//else if(memcmppgm2ram(cFile, (ROM void*)"password", 8) == 0)
	//	return 0x00;		// Authentication will be needed later	
		
  //      else if(memcmppgm2ram(cFile, (ROM void*)"snmp", 4) == 0)
	//	return 0x00;		// Authentication will be needed later	
		
  //      else if(memcmppgm2ram(cFile, (ROM void*)"log", 3) == 0)
	//	return 0x00;		// Authentication will be needed later	
  //
	return 0x00;			// No authentication required
}


/*****************************************************************************
  Function:
	BYTE HTTPCheckAuth(BYTE* cUser, BYTE* cPass)
	
  Internal:
  	See documentation in the TCP/IP Stack API or HTTP2.h for details.
  ***************************************************************************/

BYTE HTTPCheckAuth(BYTE* cUser, BYTE* cPass)
{
	BYTE wLen;
	
	if (bPasswordInEPROM == 0x01)
	{
      XEEReadStr2Buffer(PASSWORD_ADDR, StringBuffer, &wLen);
      if(strcmppgm2ram((char *)cUser,(ROM char *)"admin") == 0   && strcmp((char *)cPass, (char *)StringBuffer) == 0)
		     return 0x80;		// We accept this combination		
	}
	else 
	{  // use the default password
	      if(strcmppgm2ram((char *)cUser,(ROM char *)"admin") == 0
		       && strcmppgm2ram((char *)cPass, (ROM char *)"admin") == 0)
		    return 0x80;		// We accept this combination
  }			// Provided user/pass is invalid
  return 0x00;
}


/****************************************************************************
  Section:
	GET Form Handlers
  ***************************************************************************/
  
/*****************************************************************************
  Function:
	HTTP_IO_RESULT HTTPExecuteGet(void)
	
  Internal:
  	See documentation in the TCP/IP Stack API or HTTP2.h for details.
  ***************************************************************************/
HTTP_IO_RESULT HTTPExecuteGet(void)
{
  BYTE  *ptr;
	BYTE  filename[20], Contact_State;
	DWORD k;
	BYTE  IsEmailChecked = FALSE;
        
	// Make sure BYTE filename[] above is large enough for your longest name
	MPFSGetFilename(curHTTP.file, filename, 20);
	//bContactEmailOn = FALSE;
  if(!strcmppgm2ram((char*)filename, "protect/control.htm"))
	{
		// Seek out each of the four LED strings, and if it exists set the LED states
		ptr = HTTPGetROMArg(curHTTP.data, (ROM BYTE *)"ly4");
		if(ptr)
		{
		     Contact_State = IsSet(PreviousContactState,3);
		     if ((*ptr == '1'  && Contact_State == ON) || (*ptr == '0' && bContactMethod[3] == CONTACT_CTR_ON))
		     {
		     	  ClearBit(&CurrentContactState,3);
		     	  ManualControl[3] = TRUE;
		     }
		     else if ((*ptr == '2' && Contact_State == OFF))
		     {
		        SetBit(&CurrentContactState,3);
		        ManualControl[3] = TRUE;
		     }
		     bContactMethod[3] = *ptr - 0x30;
		}
		
		ptr = HTTPGetROMArg(curHTTP.data, (ROM BYTE *)"ly3");
		if(ptr)
		{
		     Contact_State = IsSet(PreviousContactState,2);
		    
		     if ((*ptr == '1'  && Contact_State == ON) || (*ptr == '0' && bContactMethod[2] == CONTACT_CTR_ON))
		     {
		     	ClearBit(&CurrentContactState,2);
		     	ManualControl[2] = TRUE;
		     }
		     else if ((*ptr == '2' && Contact_State  == OFF))
		     {
		        SetBit(&CurrentContactState,2);
		        ManualControl[2] = TRUE;
		     }
		     bContactMethod[2] = *ptr - 0x30;
		}

		ptr = HTTPGetROMArg(curHTTP.data, (ROM BYTE *)"ly2");
		if(ptr)
		{
		     Contact_State = IsSet(PreviousContactState,1);
		     
		     if ((*ptr == '1'  && Contact_State == ON) || (*ptr == '0' && bContactMethod[1] == CONTACT_CTR_ON))
		     {
		     	ClearBit(&CurrentContactState,1);
		     	ManualControl[1] = TRUE;
		     }
		     else if ((*ptr == '2' && Contact_State  == OFF))
		     {
		        SetBit(&CurrentContactState,1);
		        ManualControl[1] = TRUE;
		     }		     
		     bContactMethod[1] = *ptr - 0x30;
		}
		
		ptr = HTTPGetROMArg(curHTTP.data, (ROM BYTE *)"ly1");
		if(ptr)
		{
   	     Contact_State = IsSet(PreviousContactState,0);
		     if ((*ptr == '1'  && Contact_State == ON) || (*ptr == '0' && bContactMethod[0] ==CONTACT_CTR_ON))
		     {
		     	ClearBit(&CurrentContactState,0);
		     	ManualControl[0] = TRUE;
		     }
		     else if ((*ptr == '2' && Contact_State  == OFF))
		     {
		        SetBit(&CurrentContactState,0);
		        ManualControl[0] = TRUE;
		     }		     
		     bContactMethod[0] = *ptr - 0x30;
		}
	  ptr = HTTPGetROMArg(curHTTP.data, (ROM BYTE *)"ly8");
		if(ptr)
		{
		     Contact_State = IsSet(PreviousContactState,7);
		     if ((*ptr == '1'  && Contact_State == ON) || (*ptr == '0' && bContactMethod[7] == CONTACT_CTR_ON))
		     {
		     	ClearBit(&CurrentContactState,7);
		     	ManualControl[7] = TRUE;
		     }
		     else if ((*ptr == '2' && Contact_State  == OFF))
		     {
		        SetBit(&CurrentContactState,7);
		        ManualControl[7] = TRUE;
		     }	
	       bContactMethod[7] = *ptr - 0x30;
		}
		
		ptr = HTTPGetROMArg(curHTTP.data, (ROM BYTE *)"ly7");
		if(ptr)
		{
		     Contact_State = IsSet(PreviousContactState,6);
		     if ((*ptr == '1'  && Contact_State == ON) || (*ptr == '0' && bContactMethod[6] == CONTACT_CTR_ON))
		     {
		     	ClearBit(&CurrentContactState,6);
		     	ManualControl[6] = TRUE;
		     }
		     else if ((*ptr == '2' && Contact_State  == OFF))
		     {
		        SetBit(&CurrentContactState,6);
		        ManualControl[6] = TRUE;
		     }	
		     bContactMethod[6] = *ptr - 0x30;
		}
		
		ptr = HTTPGetROMArg(curHTTP.data, (ROM BYTE *)"ly6");
		if(ptr)
		{
		     Contact_State = IsSet(PreviousContactState,5);
		     if ((*ptr == '1'  && Contact_State == ON) || (*ptr == '0' && bContactMethod[5]== CONTACT_CTR_ON))
		     {
		     	ClearBit(&CurrentContactState,5);
		     	ManualControl[5] = TRUE;
		     }
		     else if ((*ptr == '2' && Contact_State  == OFF))
		     {
		        SetBit(&CurrentContactState,5);
		        ManualControl[5] = TRUE;
		     }	
		     bContactMethod[5] = *ptr - 0x30;
		}
		
		ptr = HTTPGetROMArg(curHTTP.data, (ROM BYTE *)"ly5");
		if(ptr)
		{
		     Contact_State = IsSet(PreviousContactState,4);
		     if ((*ptr == '1'  && Contact_State == ON) || (*ptr == '0' && bContactMethod[4] == CONTACT_CTR_ON))
		     {
		     	  ClearBit(&CurrentContactState,4);
		     	  ManualControl[4] = TRUE;
		     }
		     else if ((*ptr == '2' && Contact_State  == OFF))
		     {
		        SetBit(&CurrentContactState,4);
		        ManualControl[4] = TRUE;
		     }
		     bContactMethod[4] = *ptr - 0x30;	
		}
    
    for (k=0; k<MAX_CONTACT_NUM; k++)
	  {
	      XEEWrite1BYTE(CONTACT_METHOD_ADDR + k, bContactMethod[k]);
    }
		//ManualControl = TRUE;
	  //lastSuccess = TRUE;	
	  strcpypgm2ram((char*)curHTTP.data, "/protect/control.htm");
	  curHTTP.httpStatus = HTTP_REDIRECT;
  }
  return HTTP_IO_DONE;
}



/****************************************************************************
  Section:
	POST Form Handlers
  ***************************************************************************/

/*****************************************************************************
  Function:
	HTTP_IO_RESULT HTTPExecutePost(void)
	
  Internal:
  	See documentation in the TCP/IP Stack API or HTTP2.h for details.
  ***************************************************************************/
HTTP_IO_RESULT HTTPExecutePost(void)
{
	// Resolve which function to use and pass along
	BYTE filename[20];
	
	// Load the file name
	// Make sure BYTE filename[] above is large enough for your longest name
	MPFSGetFilename(curHTTP.file, filename, sizeof(filename));

	if(!strcmppgm2ram((char*)filename, "protect/config.htm"))
		return HTTPPostConfig();

	else if(!strcmppgm2ram((char*)filename, "email/index.htm"))
		return HTTPPostEmail();
		
	else if(!strcmppgm2ram((char *)filename, "password/index.htm"))
		return HTTPPostPassword();
	
	else if(!strcmppgm2ram((char *)filename, "snmp/snmpconfig.htm"))
		return HTTPPostSNMPCommunity();	
		
	else if(!strcmppgm2ram((char *)filename, "protect/date.htm"))
		return HTTPPostDate();	
		
	else if(!strcmppgm2ram((char *)filename, "protect/mb.htm"))
		return HTTPPostModBus();
		
  else if(!strcmppgm2ram((char *)filename, "boot/rbtpsw.htm"))
		return HTTPPostResetPassword();	
		
  else if(!strcmppgm2ram((char *)filename, "boot/firmware.htm"))
		return HTTPPostUpdateFirmware();
		
  else if(!strcmppgm2ram((char *)filename, "boot/setfd.htm"))
		return HTTPPostSetFactory();
		
  else if(!strcmppgm2ram((char *)filename, "protect/link.htm"))
		return HTTPPostListening();
       
   #if defined(STACK_USE_DNPV3)    
  else if(!strcmppgm2ram((char *)filename, "protect/dnp.htm"))
		return HTTPPostDNPv3();			
   #endif
  else if (!strcmppgm2ram((char *)filename, "protect/relay.htm"))
  	 return HTTPPostRelay();
  	 
	return HTTP_IO_DONE;
}

/*****************************************************************************
  Function:
	static HTTP_IO_RESULT HTTPPostConfig(void)

  Summary:
	Processes the configuration form on protect/config.htm

  Description:
	Accepts configuration parameters from the form, saves them to a
	temporary location in RAM, then eventually saves the data to EEPROM or
	external Flash.
	
	When complete, this function redirects to config/reboot.htm, which will
	display information on reconnecting to the board.

	This function creates a shadow copy of the AppConfig structure in 
	RAM and then overwrites incoming data there as it arrives.  For each 
	name/value pair, the name is first read to curHTTP.data[0:5].  Next, the 
	value is read to newAppConfig.  Once all data has been read, the new
	AppConfig is saved back to EEPROM and the browser is redirected to 
	reboot.htm.  That file includes an AJAX call to reboot.cgi, which 
	performs the actual reboot of the machine.
	
	If an IP address cannot be parsed, too much data is POSTed, or any other 
	parsing error occurs, the browser reloads config.htm and displays an error 
	message at the top.

  Precondition:
	None

  Parameters:
	None

  Return Values:
  	HTTP_IO_DONE - all parameters have been processed
  	HTTP_IO_NEED_DATA - data needed by this function has not yet arrived
  ***************************************************************************/
static HTTP_IO_RESULT HTTPPostConfig(void)
{
	APP_CONFIG newAppConfig;

	if(curHTTP.byteCount > TCPIsGetReady(sktHTTP) + TCPGetRxFIFOFree(sktHTTP))
		goto ConfigFailure;
	
	// Ensure that all data is waiting to be parsed.  If not, keep waiting for 
	// all of it to arrive.
	if(TCPIsGetReady(sktHTTP) < curHTTP.byteCount)
		return HTTP_IO_NEED_DATA;
	
	// Use current config in non-volatile memory as defaults
 	XEEReadArray(sizeof(NVM_VALIDATION_STRUCT), (BYTE*)&newAppConfig, sizeof(newAppConfig));

	// Start out assuming that DHCP is disabled.  This is necessary since the 
	// browser doesn't submit this field if it is unchecked (meaning zero).  
	// However, if it is checked, this will be overridden since it will be 
	// submitted.
	newAppConfig.Flags.bIsDHCPEnabled = 0;

	// Read all browser POST data
	while(curHTTP.byteCount)
	{
		// Read a form field name
		if(HTTPReadPostName(curHTTP.data, 6) != HTTP_READ_OK)
			goto ConfigFailure;
			
		// Read a form field value
		if(HTTPReadPostValue(curHTTP.data + 6, sizeof(curHTTP.data)-6-2) != HTTP_READ_OK)
			goto ConfigFailure;
			
		// Parse the value that was read
		if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"ip"))
		{// Read new static IP Address
			if(!StringToIPAddress(curHTTP.data+6, &newAppConfig.MyIPAddr))
				goto ConfigFailure;
				
			newAppConfig.DefaultIPAddr.Val = newAppConfig.MyIPAddr.Val;
		}
		else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"gw"))
		{// Read new gateway address
			if(!StringToIPAddress(curHTTP.data+6, &newAppConfig.MyGateway))
				goto ConfigFailure;
		}
		else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"sub"))
		{// Read new static subnet
			if(!StringToIPAddress(curHTTP.data+6, &newAppConfig.MyMask))
				goto ConfigFailure;

			newAppConfig.DefaultMask.Val = newAppConfig.MyMask.Val;
		}
		else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"dns1"))
		{// Read new primary DNS server
			if(!StringToIPAddress(curHTTP.data+6, &newAppConfig.PrimaryDNSServer))
				goto ConfigFailure;
		}
		else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"dns2"))
		{// Read new secondary DNS server
			if(!StringToIPAddress(curHTTP.data+6, &newAppConfig.SecondaryDNSServer))
				goto ConfigFailure;
		}
		else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"host"))
		{// Read new hostname
			FormatNetBIOSName(&curHTTP.data[6]);
			memcpy((void*)newAppConfig.NetBIOSName, (void*)curHTTP.data+6, 16);
		}
		else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"dhcp"))
		{// Read new DHCP Enabled flag
			if(curHTTP.data[6] == '1')
				newAppConfig.Flags.bIsDHCPEnabled = 1;
		}
	}

  memcpy((void*)AppConfig.NetBIOSName, (void*)newAppConfig.NetBIOSName, 16);
	// All parsing complete!  Save new settings and force a reboot
	SaveAppConfig(&newAppConfig);
	strcpypgm2ram((char*)curHTTP.data, "/boot/reboot.htm");
	curHTTP.httpStatus = HTTP_REDIRECT;	
	return HTTP_IO_DONE;

ConfigFailure:
	lastFailure = TRUE;
	strcpypgm2ram((char*)curHTTP.data, "/protect/config.htm");
	curHTTP.httpStatus = HTTP_REDIRECT;
			
	return HTTP_IO_DONE;
}



/*****************************************************************************
  Function:
	static HTTP_IO_RESULT HTTPPostEmail(void)

  Summary:
	Processes the e-mail form on email/index.htm

  Description:
	This function setup an e-mail message

  Precondition:
	None

  Parameters:
	None

  Return Values:
	HTTP_IO_DONE - the message has been sent
	HTTP_IO_WAITING - the function is waiting for the SMTP process to complete
	HTTP_IO_NEED_DATA - data needed by this function has not yet arrived
  ***************************************************************************/
static HTTP_IO_RESULT HTTPPostEmail(void)
{
	BYTE *dest;
	BYTE bSetTestEmail = FALSE;
  IP_ADDR mIP;
	
	if(curHTTP.byteCount > TCPIsGetReady(sktHTTP) + TCPGetRxFIFOFree(sktHTTP))
		goto ConfigFailure;
	
	// Ensure that all data is waiting to be parsed.  If not, keep waiting for 
	// all of it to arrive.
	if(TCPIsGetReady(sktHTTP) < curHTTP.byteCount)
		return HTTP_IO_NEED_DATA;

	while(curHTTP.byteCount)
	{
			
			if(HTTPReadPostName(curHTTP.data, 8) != HTTP_READ_OK)
			      goto ConfigFailure;
			
		  // Read a form field value
		  if(HTTPReadPostValue(curHTTP.data + 8, sizeof(curHTTP.data)-8-2) != HTTP_READ_OK)
			     goto ConfigFailure;
		   
			// Try to match the name value
			if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"server"))
			{// Read the server name
				dest = curHTTP.data + 8;
				if (*dest != 0x00u) 
				{
				        XEEWriteStrWithLength(EMAIL_SERVER_ADDR, dest);
				        strcpy((char*)EmailServer, (char*)dest);
				        XEEWrite1BYTE(EMAIL_EPROM_SUCCESS, 0x01); // 01- success
				        bSMTPWriteEPROMSuccess.bits.vServer = TRUE;
				        IsEmailServerChanged = TRUE;
				        ResetEmail();
				}
				else 
				    goto ConfigFailure;
			}
			else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"port"))
			{// Read the server port
				dest = curHTTP.data + 8;
				if (*dest != 0x00u) 
				{
				     	SMTPClient.ServerPort = (WORD)atol((char*)dest);
				     	XEEWriteStrWithLength(EMAIL_PORT_ADDR, dest);
				     	XEEWrite1BYTE(EMAIL_EPROM_SUCCESS + 1ul, 0x01); // 01- success
				      bSMTPWriteEPROMSuccess.bits.vPort = TRUE;
				} 
				else 
				    goto ConfigFailure;
			}
			
			else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"set"))
			{
				dest = curHTTP.data + 8;
				if (*dest != 0x00)
				{
				   if (SMTPClient.UseSecurity != *dest - 0x30)
				   {
				       ResetEmail();
				       SMTPClient.UseSecurity = *dest - 0x30;
				       XEEWrite1BYTE(EMAIL_SSL_ADDR, SMTPClient.UseSecurity);
				   }
				}
        else 
				{
			       lastFailure = TRUE;
			       goto ConfigFailure;
				}
			}
	
			else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"user"))
			{// Read the user name
				dest = curHTTP.data + 8;
				if (*dest != 0x00u) 
				{
           strcpy((char *)EmailUsername, (char*)dest); 
           XEEWriteStrWithLength(EMAIL_USERNAME_ADDR, dest);
				   XEEWrite1BYTE(EMAIL_EPROM_SUCCESS + 2ul, 0x01); // 01- success
				   bSMTPWriteEPROMSuccess.bits.vUsername = TRUE; 
				}
				else  // username is NULL;
				{
       		*EmailUsername = 0x00;
       		XEEWrite1BYTE(EMAIL_EPROM_SUCCESS + 2ul, 0x00); // 01- success
				   bSMTPWriteEPROMSuccess.bits.vUsername = FALSE; 
				}
			}
			
			else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"pass"))
			{// Read the password
				dest = curHTTP.data + 8;
				if (*dest != 0x00u) 
				{
				     strcpy((char *)EmailPassword, (char*)dest); 
				     XEEWriteStrWithLength(EMAIL_PASSWORD_ADDR, dest);
				     XEEWrite1BYTE(EMAIL_EPROM_SUCCESS + 3ul, 0x01); // 01- success
				     bSMTPWriteEPROMSuccess.bits.vPassword = TRUE; 
        }
        else 
        {
            *EmailPassword = 0x00;
             XEEWrite1BYTE(EMAIL_EPROM_SUCCESS + 3ul, 0x00); // 01- success
				     bSMTPWriteEPROMSuccess.bits.vPassword = FALSE;
        }
			}
			
			else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"from"))
			{// Read the To string
				dest = curHTTP.data + 8;
				if (*dest != 0x00u) 
				{
				     while (*dest== 0x20)
				       dest++;
				           
				     if (!IsValidEmailAddress(dest))
				           goto ConfigFailure;
				     XEEWriteStrWithLength(EMAIL_FROM_ADDR, dest);
				     strcpy((char *)EmailFrom, (char*)dest);  
				     XEEWrite1BYTE(EMAIL_EPROM_SUCCESS + 4ul, 0x01); // 01- success
				     bSMTPWriteEPROMSuccess.bits.vFrom = TRUE;
				}
				else 
				    goto ConfigFailure;
			}
			
			else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"to"))
			{// Read the To string
				dest = curHTTP.data + 8;
				if (*dest != 0x00u)
				{ 
				     while (*dest== 0x20)
				       dest++;
				     if (!IsValidEmailAddress(dest))
				       goto ConfigFailure;
				     XEEWriteStrWithLength(EMAIL_TO_ADDR, dest);
				     strcpy((char *)EmailSendTo, (char*)dest);  
				     XEEWrite1BYTE(EMAIL_EPROM_SUCCESS + 5ul, 0x01); // 01- success
				     bSMTPWriteEPROMSuccess.bits.vTo = TRUE;
				}
				else 
				    goto ConfigFailure;
			}
			
			else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"cc"))
			{// Read the To string
				dest = curHTTP.data + 8;
				if (*dest != 0x00u)  
				{
				     while (*dest== 0x20)
				       dest++;
				     if (!IsValidEmailAddress(dest))
				       goto ConfigFailure;
				     strcpy((char *)EmailSendCc, (char*)dest);
				     XEEWrite1BYTE(EMAIL_EPROM_SUCCESS + 6ul, 0x01); // 01- success
				     bSMTPWriteEPROMSuccess.bits.vCC = TRUE; 
       			 XEEWriteStrWithLength(EMAIL_CC_ADDR, dest);
				}
				else 
				{
				     *EmailSendCc = 0x00;
				     XEEWrite1BYTE(EMAIL_EPROM_SUCCESS + 6ul, 0x00); // 01- success
				     bSMTPWriteEPROMSuccess.bits.vCC = FALSE;
				}

			}
			else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"tmail"))
			{
			     bSetTestEmail = TRUE;
			     XEEWrite1BYTE(EMAIL_TEST_ADDR, 0x01);
           mIP.Val = 0;
			     AddEmail2Queue(EMAIL_TEST, 0, 0, mIP);
			}
			
	}  //end while(curHTTP.byteCount)
	
	if (!bSetTestEmail)
	{
	    XEEWrite1BYTE(EMAIL_TEST_ADDR, 0x00);	
	}
	lastSuccess = TRUE;
	strcpypgm2ram((char*)curHTTP.data, "/email/index.htm");
	curHTTP.httpStatus = HTTP_REDIRECT;
	return HTTP_IO_DONE;
	
ConfigFailure:
  lastFailure = TRUE;
	strcpypgm2ram((char*)curHTTP.data, "/email/index.htm");
	curHTTP.httpStatus = HTTP_REDIRECT;
	return HTTP_IO_DONE;
}


/*****************************************************************************
  Function:
	static HTTP_IO_RESULT  HTTPPostPassword(void)

  Summary:
	Processes the password form on password/index.htm

  Description:
	This function setup password

  Precondition:
	None

  Parameters:
	None

  Return Values:
	HTTP_IO_DONE - the message has been sent
	HTTP_IO_WAITING - the function is waiting for the SMTP process to complete
	HTTP_IO_NEED_DATA - data needed by this function has not yet arrived
  ***************************************************************************/
static HTTP_IO_RESULT  HTTPPostPassword(void)
{
	
	BYTE len;
	BYTE *dest;

	if(curHTTP.byteCount > TCPIsGetReady(sktHTTP) + TCPGetRxFIFOFree(sktHTTP))
		  goto ConfigFailure;
	
	// Ensure that all data is waiting to be parsed.  If not, keep waiting for 
	// all of it to arrive.
	if(TCPIsGetReady(sktHTTP) < curHTTP.byteCount)
		  return HTTP_IO_NEED_DATA;	
	while(curHTTP.byteCount)
	{
			if(HTTPReadPostName(curHTTP.data, 8) != HTTP_READ_OK)
			   goto ConfigFailure;
			
		  // Read a form field value
		   if(HTTPReadPostValue(curHTTP.data + 8, sizeof(curHTTP.data)-8-2) != HTTP_READ_OK)
			   goto ConfigFailure;
			
			// Try to match the name value
			if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"cpsw"))  
			{// Read current password;
				dest = curHTTP.data + 8;
				
				if (*dest != 0x00u) 
				{
				   if (bPasswordInEPROM == 0x01)
				   { 
				       XEEReadStr2Buffer(PASSWORD_ADDR, StringBuffer, &len);
				       if(strcmp((char*)dest, (char*)StringBuffer) != 0x00)  // the password submited is not same as EPROM, end
				           goto ConfigFailure;
				   }
				   else if (bPasswordInEPROM == 0x00)  // compare the default password
				   {
				   	   if(strcmppgm2ram((char*)dest, (ROM char*)"admin") != 0x00)  // the password submited is not same as default password,end
				   	        goto ConfigFailure;
				   }
				}
				else 
				{
				     goto ConfigFailure;	
				}
			}
			else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"npsw"))  
			{// Read new password
				dest = curHTTP.data + 8;
				if (*dest != 0x00u) 
				{
				     	strcpy((char *)StringBuffer, (char*)dest);  // copy to temp buffer
				} 
				else 
				{
				     goto ConfigFailure;	
				}
			}
						
			else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"fpsw"))  //confirm new password
			{// Read the user name
				dest = curHTTP.data + 8;
				if (*dest != 0x00u) 
				{
				 	if(strcmp((char*)dest, (char*)StringBuffer) == 0x00)  //compare the confirm password and the new password
				 	{
				 	   XEEWriteStrWithLength(PASSWORD_ADDR, dest);  //write the new password to EPROM.
             XEEWrite1BYTE(PASSWORD_IN_EPROM, 0x01);  // 010101- Password is in the EPROM
				 	   bPasswordInEPROM = 0x01;  // 0x01 In EPROM;
				 	}
			    else 
          {
             goto ConfigFailure;
          }
				}
				else 
				{
				     goto ConfigFailure;	
				}
			}
			
	}  //end while(curHTTP.byteCount)
	
	lastSuccess = TRUE;
	strcpypgm2ram((char*)curHTTP.data, "/password/index.htm");
	curHTTP.httpStatus = HTTP_REDIRECT;
	return HTTP_IO_DONE;
	
ConfigFailure:
  lastFailure = TRUE;
	strcpypgm2ram((char*)curHTTP.data, "/password/index.htm");
	curHTTP.httpStatus = HTTP_REDIRECT;
	return HTTP_IO_DONE;	
}


static HTTP_IO_RESULT  HTTPPostResetPassword(void)
{
	
	BYTE len;
	BYTE *dest;

	if(curHTTP.byteCount > TCPIsGetReady(sktHTTP) + TCPGetRxFIFOFree(sktHTTP))
		goto ConfigFailure;
	
	// Ensure that all data is waiting to be parsed.  If not, keep waiting for 
	// all of it to arrive.
	if(TCPIsGetReady(sktHTTP) < curHTTP.byteCount)
		return HTTP_IO_NEED_DATA;	
	while(curHTTP.byteCount)
	{
			if(HTTPReadPostName(curHTTP.data, 8) != HTTP_READ_OK)
			      goto ConfigFailure;
		  // Read a form field value
		  if(HTTPReadPostValue(curHTTP.data + 8, sizeof(curHTTP.data)-8-2) != HTTP_READ_OK)
			      goto ConfigFailure;
			
			if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"rpsw"))  
			{// Read password;
				dest = curHTTP.data + 8;
				if (*dest != 0x00u) 
				{
				   if (bPasswordInEPROM == 0x01)
				   { 
				       XEEReadStr2Buffer(PASSWORD_ADDR, StringBuffer, &len);
				       if(strcmp((char*)dest, (char*)StringBuffer) != 0x00)  // the password submited is not same as EPROM, end
				           goto ConfigFailure;
				   }
				   else if (bPasswordInEPROM == 0x00)  // compare the default password
				   {
				   	  if(strcmppgm2ram((char*)dest, (ROM char*)"admin") != 0x00)  // the password submited is not same as default password,end
				   	       goto ConfigFailure;
				   }
				}
				else 
				{
				     goto ConfigFailure;	
				}
			}
	}  //end while(curHTTP.byteCount)
	
	lastSuccess = TRUE;
	strcpypgm2ram((char*)curHTTP.data, "/boot/reboot.htm");
	curHTTP.httpStatus = HTTP_REDIRECT;
	return HTTP_IO_DONE;
	
ConfigFailure:
  lastFailure = TRUE;
	strcpypgm2ram((char*)curHTTP.data, "/boot/rbtpsw.htm");
	curHTTP.httpStatus = HTTP_REDIRECT;
	return HTTP_IO_DONE;	
	
}

/*****************************************************************************
  Function:
	static HTTP_IO_RESULT HTTPPostSNMPCommunity(void)

  Summary:
	Processes setup form on snmp/snmpconfig.htm
	
  Description:
	none

  Precondition:
	None

  Parameters:
	None

  Return Values:
	HTTP_IO_DONE - the message has been sent
	HTTP_IO_WAITING - the function is waiting for the SMTP process to complete
	HTTP_IO_NEED_DATA - data needed by this function has not yet arrived
  ***************************************************************************/
static HTTP_IO_RESULT HTTPPostSNMPCommunity(void)
{
 
  //static BYTE *ptrData;
  BYTE   *ptrData;
  BYTE   code;
  WORD   tPort;
	static BYTE IsEnableSNMPv2 = FALSE;
	static BYTE IsEnableSNMPv3 = FALSE;
	static BYTE IsEnableTRAP   = FALSE;
	
	static BYTE step = 0;
	static BYTE switchcode = 0;
	
	IP_ADDR t_ReceiverIP;

	#define SM_READ_NAME			        (0u)
	#define SM_READ_VALUE			        (1u)
        
	static enum
	{
		READ_SNMPV2 = 0,
		READ_SNMPV3,
		READ_PORT,
		READ_RCM0,
		READ_RCM1,
		READ_WCM0,
		READ_WCM1,
		READ_USER,
		READ_AUTH,
		READ_AKEY,
		READ_PRIV,
		READ_PKEY,
		READ_TRAP,
		READ_TRAPPORT,
		READ_TRAPIP,
		READ_TRAPCM,
		READ_TRAPPORT2,
		READ_TRAPIP2,
		READ_TRAPCM2,
		//READ_MMODEL,
	} ReadValueState = READ_SNMPV2;
	
	if (step==0)
	{
	     IsEnableSNMPv2 = FALSE; 
       IsEnableSNMPv3 = FALSE; 
       IsEnableTRAP   = FALSE; 
    	 step++;
  }
	
	switch(curHTTP.smPost)
	{
			
		case SM_READ_NAME:
			// Search for a parameter name in POST data
			if (curHTTP.byteCount==0)
			{
				  goto  ConfigNothing;
			}
			else if(HTTPReadPostName(curHTTP.data, HTTP_MAX_DATA_LEN) == HTTP_READ_INCOMPLETE)
				return HTTP_IO_NEED_DATA;

			// Try to match the name value
			if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"snmpv2"))
			{
				curHTTP.smPost = SM_READ_VALUE;
				ReadValueState = READ_SNMPV2;
			}
			
			else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"snmpv3"))
			{
				  curHTTP.smPost = SM_READ_VALUE;
				  ReadValueState = READ_SNMPV3;
			}
		  else if(!strcmppgm2ram((char*)curHTTP.data, (char*)"port"))
		  {
			    curHTTP.smPost = SM_READ_VALUE;
			    ReadValueState = READ_PORT;
		  }
		  else if(!strcmppgm2ram((char*)curHTTP.data, (char*)"rcm0"))
		  {
			    curHTTP.smPost = SM_READ_VALUE;
			    ReadValueState = READ_RCM0;
		  }
		  else if(!strcmppgm2ram((char*)curHTTP.data, (char*)"rcm1"))
		  {
		  	  curHTTP.smPost = SM_READ_VALUE;
				  ReadValueState = READ_RCM1;
		 }
		 else if(!strcmppgm2ram((char*)curHTTP.data, (char*)"wcm0"))
		 {
		    curHTTP.smPost = SM_READ_VALUE;
				 ReadValueState = READ_WCM0;
		 }
		  else if(!strcmppgm2ram((char*)curHTTP.data, (char*)"wcm1"))
		  {
		     curHTTP.smPost = SM_READ_VALUE;
			   ReadValueState = READ_WCM1;
		  }
		  
			else if (!strcmppgm2ram((char*)curHTTP.data, (char*)"user"))
			{
		      curHTTP.smPost = SM_READ_VALUE;
			    ReadValueState = READ_USER;
		  }
		  else if (!strcmppgm2ram((char*)curHTTP.data, (char*)"auth"))
			{
		        curHTTP.smPost = SM_READ_VALUE;
			       ReadValueState = READ_AUTH;	
		  }
		  else if (!strcmppgm2ram((char*)curHTTP.data, (char*)"akey"))
			{
		         curHTTP.smPost = SM_READ_VALUE;
			       ReadValueState = READ_AKEY;	
		  }
		  else if (!strcmppgm2ram((char*)curHTTP.data, (char*)"priv"))
			{
		         curHTTP.smPost = SM_READ_VALUE;
			       ReadValueState = READ_PRIV;
		  }
		  else if (!strcmppgm2ram((char*)curHTTP.data, (char*)"pkey"))
			{
		         curHTTP.smPost = SM_READ_VALUE;
			       ReadValueState = READ_PKEY;	
		  }
		   else if (!strcmppgm2ram((char*)curHTTP.data, (char*)"trap"))
		   {
		        curHTTP.smPost = SM_READ_VALUE;
			      ReadValueState = READ_TRAP;	
		   }
		   else if(!strcmppgm2ram((char*)curHTTP.data, (char*)"trapport"))
		   {
			      curHTTP.smPost = SM_READ_VALUE;
			      ReadValueState = READ_TRAPPORT;
		   }
		   else if (!strcmppgm2ram((char*)curHTTP.data, (char*)"trapip"))
		   {
		       curHTTP.smPost = SM_READ_VALUE;
			     ReadValueState = READ_TRAPIP;	
		   }
		   else if (!strcmppgm2ram((char*)curHTTP.data, (char*)"trapcm"))
		   {
		       curHTTP.smPost = SM_READ_VALUE;
			     ReadValueState = READ_TRAPCM;
		   }
		   else if(!strcmppgm2ram((char*)curHTTP.data, (char*)"trapport2"))
		   {
			      curHTTP.smPost = SM_READ_VALUE;
			      ReadValueState = READ_TRAPPORT2;
		   }
		   else if (!strcmppgm2ram((char*)curHTTP.data, (char*)"trapip2"))
		   {
		       curHTTP.smPost = SM_READ_VALUE;
			     ReadValueState = READ_TRAPIP2;	
		   }
		   else if (!strcmppgm2ram((char*)curHTTP.data, (char*)"trapcm2"))
		   {
		       curHTTP.smPost = SM_READ_VALUE;
			     ReadValueState = READ_TRAPCM2;
		   }
			else
			{// Don't know what we're receiving
				curHTTP.smPost = SM_READ_VALUE;
			}
			
		case SM_READ_VALUE:
			//Search for a parameter value in POST data
			if(HTTPReadPostValue(curHTTP.data, HTTP_MAX_DATA_LEN) == HTTP_READ_INCOMPLETE)
				  return HTTP_IO_NEED_DATA;
		  switch (ReadValueState)
		  {
		      case  READ_SNMPV2:
		            IsEnableSNMPv2 = TRUE;
		            AppConfig.Flags.bEnableSNMPv2 = TRUE;
		            break;
		      case  READ_SNMPV3:
			   	      IsEnableSNMPv3 = TRUE;  
		            AppConfig.Flags.bEnableSNMPv3 = TRUE;
		            break;
		      case  READ_PORT:
		            ptrData = curHTTP.data;
		            if (*ptrData != 0x00u) 
			          {
			               	tPort = (WORD)atol((char*)ptrData);
			               	if (tPort != snmp_agent_port)
			               	{
			               	  snmp_agent_port = tPort;
			               	  XEEWriteStrWithLength(SNMP_PORT_ADDR, ptrData);
			               	  XEEWrite1BYTE(SNMP_PORT_SUCCESS,1);
			               	  if (SNMPAgentSocket != INVALID_UDP_SOCKET)
			               	  {
			               	     UDPClose(SNMPAgentSocket);
			               	     SNMPAgentSocket = UDPOpenEx(0,UDP_OPEN_SERVER,snmp_agent_port,INVALID_UDP_PORT);	
			               	  }
			                }
			          } 
			          else 
			              goto ConfigFailure;
		            break;
		      case  READ_RCM0:
		            ptrData = curHTTP.data;
		            strcpy((char*)AppConfig.readCommunity[0], (char*)ptrData);
		            break;
          case  READ_RCM1:
                 ptrData = curHTTP.data;
		            strcpy((char*)AppConfig.readCommunity[1], (char*)ptrData);
                 break;
		      case  READ_WCM0:
		            ptrData = curHTTP.data;
		            strcpy((char*)AppConfig.writeCommunity[0], (char*)ptrData);
		            break;
		      case  READ_WCM1:
		            ptrData = curHTTP.data;
		            strcpy((char*)AppConfig.writeCommunity[1], (char*)ptrData);
		            break;
		      case  READ_USER:
		           ptrData = curHTTP.data;
		           if (strlen(ptrData) == 0)
		           	 goto ConfigFailure;
		           strcpy((char*)AppConfig.usmUser, (char*)ptrData);	
		           break;
		      case  READ_AUTH:
		            ptrData = curHTTP.data;
		            AppConfig.bSNMPv3Auth = *ptrData - 0x30;
		            break;
		      case  READ_AKEY:
		            ptrData = curHTTP.data;
		            if (strlen(ptrData) == 0)
		      	       goto ConfigFailure;
		            strcpy((char*)AppConfig.authKey, (char*)ptrData);
		            break;
		      case  READ_PRIV:
		            ptrData = curHTTP.data;
		            AppConfig.bSNMPv3Priv = *ptrData - 0x30;
		            break;
		      case  READ_PKEY:
		            ptrData = curHTTP.data;
		            if (strlen(ptrData) == 0)
		            	 goto ConfigFailure;
		            strcpy((char*)AppConfig.privKey, (char*)ptrData);
		            break;
		      case  READ_TRAP:
		  	        IsEnableTRAP = TRUE;
		  	        trapInfo.table[0].Flags.bEnabled = 1;
		  	        XEEWrite1BYTE(TRAP_ENABLE_ADDR, 1);
		  	        break;
		      case  READ_TRAPPORT:
		            ptrData = curHTTP.data;
			          if (*ptrData != 0x00u) 
			          {
			               	snmp_nms_port = (WORD)atol((char*)ptrData);
			               	XEEWriteStrWithLength(TRAP_PORT_ADDR, ptrData);
			               	XEEWrite1BYTE(TRAP_PORT_SUCCESS,1);
			          } 
			          else 
			              goto ConfigFailure;
		            break;
		      case  READ_TRAPIP:
		            ptrData = curHTTP.data;
			          if (*ptrData != 0x00u) 
			          {
			               if(!StringToIPAddress(ptrData, &t_ReceiverIP))
			               goto ConfigFailure;
			               
			                if (t_ReceiverIP.Val != trapInfo.table[0].IPAddress.Val)
			                {
			                   trapInfo.table[0].IPAddress.Val =  t_ReceiverIP.Val ;
			                   XEEBeginWrite(TRAP_RECVIP_ADDR);
	                       XEEWriteArray((BYTE*)&t_ReceiverIP, sizeof(IP_ADDR));
	                       XEEWrite1BYTE(TRAP_RECVIP_SUCCESS,1);  
			                }      
		            }
		            break;
		      case  READ_TRAPCM:
		            ptrData = curHTTP.data;
		            strcpy(trapInfo.table[0].community, (char*)ptrData);
			          XEEWriteStrWithLength(TRAP_COMMUNITY_ADDR, ptrData);
			          XEEWrite1BYTE(TRAP_COMMUNITY_SUCCESS,1);
		            break;
		      case  READ_TRAPPORT2:
		            ptrData = curHTTP.data;
			          if (*ptrData != 0x00u) 
			          {
			               	snmp_nms_port2 = (WORD)atol((char*)ptrData);
			               	XEEWriteStrWithLength(TRAP_PORT2_ADDR, ptrData);
			               	XEEWrite1BYTE(TRAP_PORT2_SUCCESS,1);
			          } 
			          else 
			              goto ConfigFailure;
		            break;
		      case  READ_TRAPIP2:
		            ptrData = curHTTP.data;
			          if (*ptrData != 0x00u) 
			          {
			               if(!StringToIPAddress(ptrData, &t_ReceiverIP))
			               goto ConfigFailure;
			               
			                if (t_ReceiverIP.Val != trapInfo.table[1].IPAddress.Val)
			                {
			                   trapInfo.table[1].IPAddress.Val =  t_ReceiverIP.Val ;
			                   XEEBeginWrite(TRAP_RECVIP2_ADDR);
	                       XEEWriteArray((BYTE*)&t_ReceiverIP, sizeof(IP_ADDR));
	                       XEEWrite1BYTE(TRAP_RECVIP2_SUCCESS,1);  
			                }      
		            }
		            break;
		      case  READ_TRAPCM2:
		            ptrData = curHTTP.data;
		            strcpy(trapInfo.table[1].community, (char*)ptrData);
			          XEEWriteStrWithLength(TRAP_COMMUNITY2_ADDR, ptrData);
			          XEEWrite1BYTE(TRAP_COMMUNITY2_SUCCESS,1);
		            break;      
		      default:
		            break;
		  	
		  }
		        
		  if (IsEnableSNMPv2)
		      switchcode = switchcode | 0x01;
		  if (IsEnableSNMPv3)
		      switchcode = switchcode | 0x02;
		  if (IsEnableTRAP)
		      switchcode = switchcode | 0x04;
		  
			switch(switchcode)
			{
			   case 0:
			      break;
			   case 1:
			      if (ReadValueState != READ_WCM1)
			      {
			      	curHTTP.smPost = SM_READ_NAME;
			        return HTTP_IO_WAITING;
			      }
			      break;
         case 2:
         case 3:
			      if (ReadValueState != READ_PKEY)
			      {
			         curHTTP.smPost = SM_READ_NAME;
			         return HTTP_IO_WAITING;
			      }
			      break;
         case 4:
         case 5:
         case 6:
         case 7:
			      if (ReadValueState != READ_TRAPCM2)
			      {
			         curHTTP.smPost = SM_READ_NAME;
			         return HTTP_IO_WAITING;
			      }
			      break;
			}
	}
ConfigNothing:	
	if (!IsEnableSNMPv2)
	{
	    AppConfig.Flags.bEnableSNMPv2 = FALSE;
	    switchcode &= 0x0e;
  }
	if (!IsEnableSNMPv3)
	{
	    AppConfig.Flags.bEnableSNMPv3 = FALSE;
	    switchcode &= 0x0d;
  }
  if (!IsEnableTRAP)
	{
	    trapInfo.table[0].Flags.bEnabled = 0;
	    XEEWrite1BYTE(TRAP_ENABLE_ADDR, 0);
	    switchcode &= 0x0d;
  }
  else 
  {
      SetTrapCtrDataStructure();
  }
  SaveAppConfig(&AppConfig);
	if (AppConfig.Flags.bEnableSNMPv3)
	{
	    memcpy(snmpV3UserDataBase[0].userName,AppConfig.usmUser,strlen(AppConfig.usmUser));
      snmpV3UserDataBase[0].userNameLength=strlen(AppConfig.usmUser);
      memcpy(snmpV3UserDataBase[0].userAuthPswd,AppConfig.authKey,strlen(AppConfig.authKey));
      snmpV3UserDataBase[0].userAuthPswdLen = strlen(AppConfig.authKey);
      memcpy(snmpV3UserDataBase[0].userPrivPswd, AppConfig.privKey, strlen(AppConfig.privKey));
      snmpV3UserDataBase[0].userPrivPswdLen = strlen(AppConfig.privKey);
      snmpV3UserDataBase[0].userHashType = AppConfig.bSNMPv3Auth;
      snmpV3UserDataBase[0].userPrivType = AppConfig.bSNMPv3Priv;
      Snmpv3Init();
  }
	
	step = 0;
	switchcode = 0;
	IsEnableSNMPv2 = FALSE; 
  IsEnableSNMPv3 = FALSE; 
  IsEnableTRAP   = FALSE; 
  lastSuccess = TRUE;
	strcpypgm2ram((char*)curHTTP.data, "/snmp/snmpconfig.htm");
	curHTTP.httpStatus = HTTP_REDIRECT;
	return HTTP_IO_DONE;
	
ConfigFailure:
  step = 0;
  IsEnableSNMPv2 = FALSE; 
  IsEnableSNMPv3 = FALSE; 
  IsEnableTRAP   = FALSE; 
  lastFailure = TRUE;
	strcpypgm2ram((char*)curHTTP.data, "/snmp/snmpconfig.htm");
	curHTTP.httpStatus = HTTP_REDIRECT;
	return HTTP_IO_DONE;
}



/*****************************************************************************
  Function:
	static HTTP_IO_RESULT  HTTPPostUpdateFirmware(void)

  Summary:
	Processes the form on boot/firmware.htm
	
  Description:
	none

  Precondition:
	None

  Parameters:
	None

  Return Values:
	HTTP_IO_DONE - the message has been sent
	HTTP_IO_WAITING - the function is waiting for the SMTP process to complete
	HTTP_IO_NEED_DATA - data needed by this function has not yet arrived
  ***************************************************************************/
static HTTP_IO_RESULT  HTTPPostUpdateFirmware(void)
{
	
	BYTE len;
	BYTE *dest;

	if(curHTTP.byteCount > TCPIsGetReady(sktHTTP) + TCPGetRxFIFOFree(sktHTTP))
		   goto ConfigFailure;
	
	// Ensure that all data is waiting to be parsed.  If not, keep waiting for 
	// all of it to arrive.
	if(TCPIsGetReady(sktHTTP) < curHTTP.byteCount)
		  return HTTP_IO_NEED_DATA;	
	while(curHTTP.byteCount)
	{
			if(HTTPReadPostName(curHTTP.data, 8) != HTTP_READ_OK)
			      goto ConfigFailure;
			
		  // Read a form field value
		  if(HTTPReadPostValue(curHTTP.data + 8, sizeof(curHTTP.data)-8-2) != HTTP_READ_OK)
			      goto ConfigFailure;
			
			if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"rpsw"))  
			{// Read password;
				dest = curHTTP.data + 8;
				if (*dest != 0x00u) 
				{
				    if(strcmp((char*)dest, (ROM char *)"updateadmin") != 0x00)  // the password submited is not same as EPROM, end
				           goto ConfigFailure;
				}
				else 
				{
				     goto ConfigFailure;	
				}
			}
	}  //end while(curHTTP.byteCount)
	
	NVMErasePage((void*)USER_APP_RESET_ADDRESS);
	//NVMemWriteWord((void*)USER_APP_RESET_ADDRESS, 0xffffffff);
	lastSuccess = TRUE;
	strcpypgm2ram((char*)curHTTP.data, "/boot/update.htm");
	curHTTP.httpStatus = HTTP_REDIRECT;
  JumpToBootloader();
	return HTTP_IO_DONE;
	
ConfigFailure:
  lastFailure = TRUE;
	strcpypgm2ram((char*)curHTTP.data, "/boot/firmware.htm");
	curHTTP.httpStatus = HTTP_REDIRECT;
	return HTTP_IO_DONE;	
	
}


/*****************************************************************************
  Function:
	static HTTP_IO_RESULT HTTPPostDate(void)

  Summary:
	Processes the form on protect/date.htm
	
  Description:
	none

  Precondition:
	None

  Parameters:
	None

  Return Values:
	HTTP_IO_DONE - the message has been sent
	HTTP_IO_WAITING - the function is waiting for the SMTP process to complete
	HTTP_IO_NEED_DATA - data needed by this function has not yet arrived
  ***************************************************************************/
static HTTP_IO_RESULT HTTPPostDate(void)
{
	BYTE *dest;
	
	if(curHTTP.byteCount > TCPIsGetReady(sktHTTP) + TCPGetRxFIFOFree(sktHTTP))
		goto ConfigFailure;
	
	// Ensure that all data is waiting to be parsed.  If not, keep waiting for 
	// all of it to arrive.
	if(TCPIsGetReady(sktHTTP) < curHTTP.byteCount)
		return HTTP_IO_NEED_DATA;
        
  IsDSTAdjust = 0;
  IsSync = 0;
	while(curHTTP.byteCount)
	{
			if(HTTPReadPostName(curHTTP.data, 8) != HTTP_READ_OK)
			      goto ConfigFailure;
			
		   // Read a form field value
		   if(HTTPReadPostValue(curHTTP.data + 8, sizeof(curHTTP.data)-8-2) != HTTP_READ_OK)
			   goto ConfigFailure;
		    
			// Try to match the name value
			if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"set"))
			{
				   IsSync = 1;
				   XEEWrite1BYTE(TIMESYNC_ADDR, 1);
			}
			else if (!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"ntp"))
			{
				dest = curHTTP.data + 8;
				if (*dest != 0x00u) 
				{
				     XEEWriteStrWithLength(NTP_SERVER_ADDR, dest);
				     strcpy((char*)NTP_Server, (char*)dest);
				     XEEWrite1BYTE(NTP_IN_EPROM, 0x01); // 01- success
				     bNTPInEPROM[0] = TRUE;
				}
				else 
				    goto ConfigFailure;
			}
			else if (!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"port"))
			{
				dest = curHTTP.data + 8;
				if (*dest != 0x00u) 
				{
				     	NTP_Port = (WORD)atol((char*)dest);
				     	XEEWriteStrWithLength(NTP_PORT_ADDR, dest);
			        XEEWrite1BYTE(NTP_IN_EPROM + 1, 0x01); // 01- success
				      bNTPInEPROM[1] = TRUE;
				} 
				else 
				    goto ConfigFailure;
			}
			else if (!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"timez"))
			{
			    dest = curHTTP.data + 8; 	
			    if (strlen((char*)dest)>1) 
				     TimeZone = ((*dest - 0x30)*10 + (*(dest+1) - 0x30));
		      else 
				      TimeZone = *dest - 0x30;
		      XEEWrite1BYTE(TIMEZONE_ADDR, TimeZone);
			}
			else if (!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"dst"))
			{
			    IsDSTAdjust = 1;
			    XEEWrite1BYTE(DSTADJUST_ADDR, 0x01);
			}
	}  //end while(curHTTP.byteCount)
	if (!IsDSTAdjust)
	{
	    XEEWrite1BYTE(DSTADJUST_ADDR, 0x00);
  }
	if (!IsSync)
	{
	   XEEWrite1BYTE(TIMESYNC_ADDR, 0);
  }
  else 
  {
     IsSubmitbyUser = TRUE;	
  }
	lastSuccess = TRUE;
	strcpypgm2ram((char*)curHTTP.data, "/protect/date.htm");
	curHTTP.httpStatus = HTTP_REDIRECT;
	return HTTP_IO_DONE;
	
ConfigFailure:
  lastFailure = TRUE;
	strcpypgm2ram((char*)curHTTP.data, "/protect/date.htm");
	curHTTP.httpStatus = HTTP_REDIRECT;
	return HTTP_IO_DONE;
}


/*****************************************************************************
  Function:
	static HTTP_IO_RESULT HTTPPostModBus(void)

  Summary:
	Processes the form on /protect/mb.htm
	
  Description:
	none

  Precondition:
	None

  Parameters:
	None

  Return Values:
	HTTP_IO_DONE - the message has been sent
	HTTP_IO_WAITING - the function is waiting for the SMTP process to complete
	HTTP_IO_NEED_DATA - data needed by this function has not yet arrived
  ***************************************************************************/
#if defined(STACK_USE_MODBUS_TCP_SERVER)
static HTTP_IO_RESULT HTTPPostModBus(void)
{
     BYTE IsEnableModBus;
     BYTE *dest;
     WORD t_MODBUS_Port;
     BYTE t_MODBUS_len;
     DWORD t_MODBUS_Base;
     
     if(curHTTP.byteCount > TCPIsGetReady(sktHTTP) + TCPGetRxFIFOFree(sktHTTP))
		     goto ConfigFailure;
     if(TCPIsGetReady(sktHTTP) < curHTTP.byteCount)
		     return HTTP_IO_NEED_DATA;
     IsEnableModBus = 0;
	   while(curHTTP.byteCount)
	   {
	   		
	   		if(HTTPReadPostName(curHTTP.data, 8) != HTTP_READ_OK)
	   		      goto ConfigFailure;
	   	  // Read a form field value
	   	  if(HTTPReadPostValue(curHTTP.data + 8, sizeof(curHTTP.data)-8-2) != HTTP_READ_OK)
	   		      goto ConfigFailure;
	   		// Try to match the name value
	   		if(!strcmppgm2ram((char*)curHTTP.data, (char*)"enable"))
	   		{
	   			  XEEWrite1BYTE(MODBUS_ENABLE_ADDR, 0x01); //Enable modbus
	          EnableModBus = TRUE;
	          IsEnableModBus = TRUE;
	   		}
	   		else if (!strcmppgm2ram((char*)curHTTP.data, (char*)"port"))
	   		{
	   			  dest = curHTTP.data + 8;
	   			  if (*dest != 0x00u) 
	   			  {
	   			       	t_MODBUS_Port = (WORD)atol((char*)dest);
	   			       	if (t_MODBUS_Port != MODBUS_Port)
	   			       	{
	   			       	   XEEWriteStrWithLength(MODBUS_PORT_ADDR, dest);
	   			       	   XEEWrite1BYTE(MODBUS_IN_EPROM, 0x01); // 01- success
	   			       	   bMODBUSInEPROM = TRUE;
	   			       	   IsChangedModbusPort = TRUE;
	   			       	   MODBUS_Port = t_MODBUS_Port;
	   			        }
	   			  } 
	   			  else 
	   			      goto ConfigFailure;
	   		} 
	   		else if (!strcmppgm2ram((char*)curHTTP.data, (char*)"len"))
	   	  {
	   				dest = curHTTP.data + 8;
	   			  if (*dest != 0x00u) 
	   			  {
	   			       	t_MODBUS_len = *dest - 0x30;
	   			       	if (t_MODBUS_len != MODBUS_len)
	   			       	{
	   			       	   if (t_MODBUS_len>8) t_MODBUS_len = 8;
	   			       	   XEEWrite1BYTE(MODBUS_LEN_ADDR, t_MODBUS_len);
	   			       	   MODBUS_len = t_MODBUS_len;
	   			        }
	   			  } 
	   			  else 
	   			      goto ConfigFailure;
	   		}
	   		else if (!strcmppgm2ram((char*)curHTTP.data, (char*)"base"))
	   	  {
	   				dest = curHTTP.data + 8;
	   			  if (*dest != 0x00u) 
	   			  {
	   			       	t_MODBUS_Base = atol((char*)dest);
	   			       	if (t_MODBUS_Base != MODBUS_Base)
	   			       	{
	   			       	   XEEWrite1BYTE(MODBUS_BASE_IN, 0x01); // 01- success
	   			       	   bMODBUSBaseInEPROM = TRUE;
	   			       	   if (t_MODBUS_Base > 65535)  
	   			       	   {
	   			       	   	t_MODBUS_Base = 0;
	   			       	   	XEEWriteStrWithLength(MODBUS_BASE_ADDR, "0");
	   			       	   }
	   			       	   else 
	   			       	   {
	   			       	      XEEWriteStrWithLength(MODBUS_BASE_ADDR, dest);
	   			       	      MODBUS_Base = t_MODBUS_Base;
	   			       	   }
	   			        }
	   			  } 
	   			  else 
	   			      goto ConfigFailure;
	   		}
	   		else if (!strcmppgm2ram((char*)curHTTP.data, (char*)"len1"))
	   	  {
	   				dest = curHTTP.data + 8;
	   			  if (*dest != 0x00u) 
	   			  {
	   			       	t_MODBUS_len = *dest - 0x30;
	   			       	if (t_MODBUS_len != MODBUS_len1)
	   			       	{
	   			       	   if (t_MODBUS_len>8) t_MODBUS_len = 8;
	   			       	   XEEWrite1BYTE(MODBUS_LEN1_ADDR, t_MODBUS_len);
	   			       	   MODBUS_len1 = t_MODBUS_len;
	   			        }
	   			  } 
	   			  else 
	   			      goto ConfigFailure;
	   		}
	   		else if (!strcmppgm2ram((char*)curHTTP.data, (char*)"base1"))
	   	  {
	   				dest = curHTTP.data + 8;
	   			  if (*dest != 0x00u) 
	   			  {
	   			       	t_MODBUS_Base = atol((char*)dest);
	   			       	if (t_MODBUS_Base != MODBUS_Base1)
	   			       	{
	   			       	   XEEWrite1BYTE(MODBUS_BASE1_IN, 0x01); // 01- success
	   			       	   bMODBUSBase1InEPROM = TRUE;
	   			       	   if (t_MODBUS_Base > 65535)  
	   			       	   {
	   			       	   	t_MODBUS_Base = 0;
	   			       	   	XEEWriteStrWithLength(MODBUS_BASE1_ADDR, "0");
	   			       	   }
	   			       	   else 
	   			       	   {
	   			       	      XEEWriteStrWithLength(MODBUS_BASE1_ADDR, dest);
	   			       	      MODBUS_Base1 = t_MODBUS_Base;
	   			       	   }
	   			        }
	   			  } 
	   			  else 
	   			      goto ConfigFailure;
	   		}
	   }  //end while(curHTTP.byteCount)
	   if (!IsEnableModBus)
	   {
	       XEEWrite1BYTE(MODBUS_ENABLE_ADDR, 0x00); //Disable modbus
	       EnableModBus = FALSE;
     }
     lastSuccess = TRUE;
	   strcpypgm2ram((char*)curHTTP.data, "/protect/mb.htm");
	   curHTTP.httpStatus = HTTP_REDIRECT;
	   return HTTP_IO_DONE;
	
  ConfigFailure:	
    lastFailure = TRUE;
    strcpypgm2ram((char*)curHTTP.data, "/protect/mb.htm");
    curHTTP.httpStatus = HTTP_REDIRECT;
    return HTTP_IO_DONE;
}
#endif



/*****************************************************************************
  Function:
	static static HTTP_IO_RESULT HTTPPostDNPv3(void)

  Summary:
	Processes the setup form on protect/dnp.htm
	
  Description:
	none

  Precondition:
	None

  Parameters:
	None

  Return Values:
	HTTP_IO_DONE - the message has been sent
	HTTP_IO_WAITING - the function is waiting for the SMTP process to complete
	HTTP_IO_NEED_DATA - data needed by this function has not yet arrived
  ***************************************************************************/
#if defined(STACK_USE_DNPV3)    
static HTTP_IO_RESULT HTTPPostDNPv3(void)
{
   BYTE tIsEnableDNPv3, tIsClass60, tIsEnableUnsol, tIsEnableSecure,tIsEnableTime,tIsEnableTTC;
   BYTE *dest;
   WORD t_DNP_Port,sadr,dadr;
   WORD t_timeout;
   IP_ADDR t_DNPv3IP;
   
   if(curHTTP.byteCount > TCPIsGetReady(sktHTTP) + TCPGetRxFIFOFree(sktHTTP))
		   goto ConfigFailure;
   if(TCPIsGetReady(sktHTTP) < curHTTP.byteCount)
		   return HTTP_IO_NEED_DATA;
       
   tIsEnableDNPv3 = 0;
   tIsEnableUnsol = 0;
   //tIsEnableSecure = 0;
   tIsClass60 = 0;
   tIsEnableTime = 0;
   tIsEnableTTC = 0;
	 while(curHTTP.byteCount)
	 {
		  if(HTTPReadPostName(curHTTP.data, 8) != HTTP_READ_OK)
			   goto ConfigFailure;
			
		  // Read a form field value
		  if(HTTPReadPostValue(curHTTP.data + 8, sizeof(curHTTP.data)-8-2) != HTTP_READ_OK)
			   goto ConfigFailure;
		   
			// Try to match the name value
			if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"dnp"))
			{
				XEEWrite1BYTE(DNPV3_ENABLE_ADDR, 0x01); //Enable modbus
				if (DNPv3_Init())
				{
	         dnpCtr.enable = TRUE;
	         tIsEnableDNPv3 = TRUE;
	      }
			}
                        
			if (!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"dport"))
			{
				dest = curHTTP.data + 8;
				if (*dest != 0x00u) 
				{
				     	t_DNP_Port = (WORD)atol((char*)dest);
				     	if (t_DNP_Port != dnpCtr.port)
				     	{
				     	   XEEWrite1BYTE(DNPV3_PORT_SUCCESS, 0x01);
				     	   XEEWriteStrWithLength(DNPV3_PORT_ADDR, dest);
				     	   dnpCtr.port = t_DNP_Port;
				     	   DNPv3ServerSocket.IsBuildConnection = TRUE;
				      }
				} 
				else 
				    goto ConfigFailure;
			}
			else if (!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"sadr"))
			{
				dest = curHTTP.data + 8;
				if (*dest != 0x00u) 
				{
				     	sadr = (WORD)atol((char*)dest);
				     	if (sadr != dnpCtr.sadr)
				     	{
				     	   XEEWrite1BYTE(DNPV3_SADR_SUCCESS, 0x01);
				     	   XEEWriteStrWithLength(DNPV3_SADR_ADDR, dest);
				     	   dnpCtr.sadr = sadr;
				      }
				} 
				else 
				    goto ConfigFailure;
				
			}
			else if (!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"dadr"))
			{
				dest = curHTTP.data + 8;
				if (*dest != 0x00u) 
				{
				     	dadr = (WORD)atol((char*)dest);
				     	if (dadr != dnpCtr.dadr)
				     	{
				     	   XEEWrite1BYTE(DNPV3_DADR_SUCCESS, 0x01);
				     	   XEEWriteStrWithLength(DNPV3_DADR_ADDR, dest);
				     	   dnpCtr.dadr = dadr;
				      }
				} 
				else 
				    goto ConfigFailure;
			}
			else if (!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"cls"))
			{
				  tIsClass60 = TRUE;
				  XEEWrite1BYTE(DNPV3_CLASS60_ADDR, 0x01); 
	        dnpCtr.en_class60 = TRUE;
			}
			else if (!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"usol"))
			{
				  tIsEnableUnsol = TRUE;
				  XEEWrite1BYTE(DNPV3_UNSOLOCIT_ADDR, 0x01); 
	        dnpCtr.en_unsol = TRUE;
			}
			
			else if (!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"time"))
			{
				  tIsEnableTime = TRUE;
				  XEEWrite1BYTE(DNPV3_SYNTIME_ADDR, 0x01); 
				  dnpCtr.en_syntime = TRUE;
			}
			else if (!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"do"))
			{
			        tIsEnableTTC = TRUE; 
			        XEEWrite1BYTE(DNPV3_DOMODEL_ADDR, 0x01);	
			        dnpCtr.domodel = 1;
		          //XEEWrite1BYTE(DNPV3_DOMODEL_ADDR, dnpCtr.domodel);
			}
			else if (!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"to"))
			{
			        dest = curHTTP.data + 8;
				if (*dest != 0x00u) 
				{
				     	t_timeout = (WORD)atol((char*)dest);
				     	if (t_timeout != dnpCtr.timeout)
				     	{
				     	   XEEWrite1BYTE(DNPV3_TIMEOUT_SUCCESS, 0x01);
				     	   XEEWriteStrWithLength(DNPV3_TIMEOUT_ADDR, dest);
				     	   dnpCtr.timeout = t_timeout;
				     	   //DNPv3ServerSocket.IsBuildConnection = TRUE;
				      }
				} 
				else 
				    goto ConfigFailure;
			}
						
			
	}  //end while(curHTTP.byteCount)
	
  if (!tIsClass60)
  {
  	  XEEWrite1BYTE(DNPV3_CLASS60_ADDR, 0x00); 
  	  dnpCtr.en_class60 = FALSE;
  }
  if (!tIsEnableUnsol)
  {
  	  XEEWrite1BYTE(DNPV3_UNSOLOCIT_ADDR, 0x00); 
      dnpCtr.en_unsol = FALSE;
  }
  if (!tIsEnableTTC)
  {
  	  XEEWrite1BYTE(DNPV3_DOMODEL_ADDR, 0x00); 
  	  dnpCtr.domodel = FALSE;
  }
  if (!tIsEnableTime)
  {
  	  XEEWrite1BYTE(DNPV3_SYNTIME_ADDR, 0x00); 
  	  dnpCtr.en_syntime = FALSE;
  }
  if (!tIsEnableDNPv3)
	{
	   XEEWrite1BYTE(DNPV3_ENABLE_ADDR, 0x00); 
	   dnpCtr.enable = FALSE;
	   if (DNPv3ServerSocket.Socket != INVALID_SOCKET)
     {
        TCPClose(DNPv3ServerSocket.Socket);
     }
  }
  lastSuccess = TRUE;
	strcpypgm2ram((char*)curHTTP.data, "/protect/dnp.htm");
	curHTTP.httpStatus = HTTP_REDIRECT;
	return HTTP_IO_DONE;
	
ConfigFailure:	
  lastFailure = TRUE;
  strcpypgm2ram((char*)curHTTP.data, "/protect/dnp.htm");
  curHTTP.httpStatus = HTTP_REDIRECT;
  return HTTP_IO_DONE;
}
#endif   

/*****************************************************************************
  Function:
	static HTTP_IO_RESULT HTTPPostRelay(void)

  Summary:
	Processes the setup form on protect/relay.htm
	
  Description:
	none

  Precondition:
	None

  Parameters:
	None

  Return Values:
	HTTP_IO_DONE - the message has been sent
	HTTP_IO_WAITING - the function is waiting for the SMTP process to complete
	HTTP_IO_NEED_DATA - data needed by this function has not yet arrived
  ***************************************************************************/
static HTTP_IO_RESULT HTTPPostRelay(void)
{    
 
  BYTE *ptrData;
  BYTE i;
	static BYTE step = 0;

	#define SM_READ_NAME			        (0u)
	#define SM_READ_VALUE			        (1u)
        
  static DWORD RELAY_DES[MAX_CONTACT_NUM]  = {NO1_RELAY_DES, NO2_RELAY_DES,NO3_RELAY_DES,NO4_RELAY_DES,NO5_RELAY_DES,NO6_RELAY_DES,NO7_RELAY_DES,NO8_RELAY_DES};
	static DWORD RELAY_NAME[MAX_CONTACT_NUM] = {NO1_RELAY_NAME,NO2_RELAY_NAME,NO3_RELAY_NAME,NO4_RELAY_NAME,NO5_RELAY_NAME,NO6_RELAY_NAME,NO7_RELAY_NAME,NO8_RELAY_NAME};
	
	static enum
	{
		  READ_NO1_EMAIL = 0,
		  READ_NO1_NAME,
		  READ_NO1_DES,
		  READ_NO2_EMAIL,
		  READ_NO2_NAME,
		  READ_NO2_DES,
		  READ_NO3_EMAIL,
		  READ_NO3_NAME,
		  READ_NO3_DES,
		  READ_NO4_EMAIL,
		  READ_NO4_NAME,
		  READ_NO4_DES,
		  READ_NO5_EMAIL,
		  READ_NO5_NAME,
		  READ_NO5_DES,
		  READ_NO6_EMAIL,
		  READ_NO6_NAME,
		  READ_NO6_DES,
		  READ_NO7_EMAIL,
		  READ_NO7_NAME,
		  READ_NO7_DES,
		  READ_NO8_EMAIL,
		  READ_NO8_NAME,
		  READ_NO8_DES,
	} ReadValueState = READ_NO1_EMAIL;
	
	
	if (step==0)
	{
	     for(i=0; i<MAX_OUTPUT_NUM; i++)
	          ClearBit(&Relay_IsEmail.Val, i);
    	 step++;
  }
	
	
	switch(curHTTP.smPost)
	{
			
		case SM_READ_NAME:
			   // Search for a parameter name in POST data
			   if(HTTPReadPostName(curHTTP.data, HTTP_MAX_DATA_LEN) == HTTP_READ_INCOMPLETE)
			   	return HTTP_IO_NEED_DATA;
         
			   // Try to match the name value
			   if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"email0"))
			   {
			   	  curHTTP.smPost = SM_READ_VALUE;
			   	  ReadValueState = READ_NO1_EMAIL;
			   }
			   else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"name0"))
			   {
			   	  curHTTP.smPost = SM_READ_VALUE;
			   	  ReadValueState = READ_NO1_NAME;
			   }
			   else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"des0"))
			   {
			   	  curHTTP.smPost = SM_READ_VALUE;
			   	  ReadValueState = READ_NO1_DES;
			   }
			   else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"email1"))
			   {
			   	  curHTTP.smPost = SM_READ_VALUE;
			   	  ReadValueState = READ_NO2_EMAIL;
			   }
			   else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"name1"))
			   {
			   	  curHTTP.smPost = SM_READ_VALUE;
			   	  ReadValueState = READ_NO2_NAME;
			   }
			   else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"des1"))
			   {
			   	  curHTTP.smPost = SM_READ_VALUE;
			   	  ReadValueState = READ_NO2_DES;
			   }
			   else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"email2"))
			   {
			   	  curHTTP.smPost = SM_READ_VALUE;
			   	  ReadValueState = READ_NO3_EMAIL;
			   }
			   else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"name2"))
			   {
			   	  curHTTP.smPost = SM_READ_VALUE;
			   	  ReadValueState = READ_NO3_NAME;
			   }
			   else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"des2"))
			   {
			   	  curHTTP.smPost = SM_READ_VALUE;
			   	  ReadValueState = READ_NO3_DES;
			   }
			   else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"email3"))
			   {
			   	  curHTTP.smPost = SM_READ_VALUE;
			   	  ReadValueState = READ_NO4_EMAIL;
			   }
			   else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"name3"))
			   {
			   	  curHTTP.smPost = SM_READ_VALUE;
			   	  ReadValueState = READ_NO4_NAME;
			   }
			   else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"des3"))
			   {
			   	  curHTTP.smPost = SM_READ_VALUE;
			   	  ReadValueState = READ_NO4_DES;
			   }
			   else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"email4"))
			   {
			   	  curHTTP.smPost = SM_READ_VALUE;
			   	  ReadValueState = READ_NO5_EMAIL;
			   }
			   else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"name4"))
			   {
			   	  curHTTP.smPost = SM_READ_VALUE;
			   	  ReadValueState = READ_NO5_NAME;
			   }
			   else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"des4"))
			   {
			   	  curHTTP.smPost = SM_READ_VALUE;
			   	  ReadValueState = READ_NO5_DES;
			   }
			   else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"email5"))
			   {
			   	  curHTTP.smPost = SM_READ_VALUE;
			   	  ReadValueState = READ_NO6_EMAIL;
			   }
			   else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"name5"))
			   {
			   	  curHTTP.smPost = SM_READ_VALUE;
			   	  ReadValueState = READ_NO6_NAME;
			   }
			   else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"des5"))
			   {
			   	  curHTTP.smPost = SM_READ_VALUE;
			   	  ReadValueState = READ_NO6_DES;
			   }
			   else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"email6"))
			   {
			   	  curHTTP.smPost = SM_READ_VALUE;
			   	  ReadValueState = READ_NO7_EMAIL;
			   }
			   else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"name6"))
			   {
			   	  curHTTP.smPost = SM_READ_VALUE;
			   	  ReadValueState = READ_NO7_NAME;
			   }
			   else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"des6"))
			   {
			   	  curHTTP.smPost = SM_READ_VALUE;
			   	  ReadValueState = READ_NO7_DES;
			   }
			   else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"email7"))
			   {
			   	  curHTTP.smPost = SM_READ_VALUE;
			   	  ReadValueState = READ_NO8_EMAIL;
			   }
			   else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"name7"))
			   {
			   	  curHTTP.smPost = SM_READ_VALUE;
			   	  ReadValueState = READ_NO8_NAME;
			   }
			   else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"des7"))
			   {
			   	  curHTTP.smPost = SM_READ_VALUE;
			   	  ReadValueState = READ_NO8_DES;
			   }
			   else
			   {// Don't know what we're receiving
			   	  curHTTP.smPost = SM_READ_VALUE;
			   }
			   
			   // No break...continue to try reading the value
		     
		case SM_READ_VALUE:
			   //Search for a parameter value in POST data
			   if(HTTPReadPostValue(curHTTP.data, HTTP_MAX_DATA_LEN) == HTTP_READ_INCOMPLETE)
				    return HTTP_IO_NEED_DATA;
		     switch (ReadValueState)
		     {
		         case  READ_NO1_EMAIL:
		               Relay_IsEmail.bits.vRelay1 = 1;
		               XEEWrite1BYTE(RELAY_ISEMAIL, 0x01);
		               break;
		         case  READ_NO2_EMAIL:
		               Relay_IsEmail.bits.vRelay2 = 1;
		               XEEWrite1BYTE(RELAY_ISEMAIL+1, 0x01);
		               break;
		         case  READ_NO3_EMAIL:
		               Relay_IsEmail.bits.vRelay3 = 1;
		               XEEWrite1BYTE(RELAY_ISEMAIL+2, 0x01);
		               break;
		         case  READ_NO4_EMAIL:
		               Relay_IsEmail.bits.vRelay4 = 1;
		               XEEWrite1BYTE(RELAY_ISEMAIL+3, 0x01);
		               break;
		         case  READ_NO5_EMAIL:
		               Relay_IsEmail.bits.vRelay5 = 1;
		               XEEWrite1BYTE(RELAY_ISEMAIL+4, 0x01);
		               break;
		         case  READ_NO6_EMAIL:
		               Relay_IsEmail.bits.vRelay6 = 1;
		               XEEWrite1BYTE(RELAY_ISEMAIL+5, 0x01);
		               break;
		         case  READ_NO7_EMAIL:
		               Relay_IsEmail.bits.vRelay7 = 1;
		               XEEWrite1BYTE(RELAY_ISEMAIL+6, 0x01);
		               break;
		         case  READ_NO8_EMAIL:
		               Relay_IsEmail.bits.vRelay8 = 1;
		               XEEWrite1BYTE(RELAY_ISEMAIL+7, 0x01);
		               break;
		               
		         case  READ_NO1_NAME:
		               ptrData = curHTTP.data;
		               if (*ptrData != 0x00)
		               {
		                  RelayNameInEEPROM.bits.vRelay1 = 1;
		                  XEEWrite1BYTE(RELAY_NAME_SUCCESS, 0x01);
		                  XEEWriteStrWithLength(RELAY_NAME[0], ptrData);
		                  strcpy(TrapBuffer_First[0],ptrData);
                      //strcpy(TrapBuffer_Second[0],ptrData);
		               }
		               else 
		               {
                     TrapBuffer_First[0][0] = '\0';
                     //TrapBuffer_Second[0][0] = '\0';
                     RelayNameInEEPROM.bits.vRelay1 = 0;
		                 XEEWrite1BYTE(RELAY_NAME_SUCCESS, 0x00);	
		               }
		               break;
		         case  READ_NO2_NAME:
		               ptrData = curHTTP.data;
		               if (*ptrData != 0x00)
		               {
		                  RelayNameInEEPROM.bits.vRelay2 = 1;
		                  XEEWrite1BYTE(RELAY_NAME_SUCCESS+1, 1);
		                  XEEWriteStrWithLength(RELAY_NAME[1], ptrData);
		                  strcpy(TrapBuffer_First[1],ptrData);
                      //strcpy(TrapBuffer_Second[1],ptrData);
		               }
		               else 
		               {
                     TrapBuffer_First[1][0] = '\0';
                     //TrapBuffer_Second[1][0] = '\0';
                     RelayNameInEEPROM.bits.vRelay2 = 0;
		                 XEEWrite1BYTE(RELAY_NAME_SUCCESS+1, 0);	
		               }
		               break;
		         case  READ_NO3_NAME:
		               ptrData = curHTTP.data;
		               if (*ptrData != 0x00)
		               {
		                  RelayNameInEEPROM.bits.vRelay3 = 1;
		                  XEEWrite1BYTE(RELAY_NAME_SUCCESS+2, 0x01);
		                  XEEWriteStrWithLength(RELAY_NAME[2], ptrData);
		                  strcpy(TrapBuffer_First[2],ptrData);
                      //strcpy(TrapBuffer_Second[2],ptrData);
		               }
		               else 
		               {
                     TrapBuffer_First[2][0] = '\0';
                     //TrapBuffer_Second[2][0] = '\0';
                     RelayNameInEEPROM.bits.vRelay3 = 0;
		                 XEEWrite1BYTE(RELAY_NAME_SUCCESS+2, 0x00);	
		               }
		               break;
		         case  READ_NO4_NAME:
		               ptrData = curHTTP.data;
		               if (*ptrData != 0x00)
		               {
		                  RelayNameInEEPROM.bits.vRelay4 = 1;
		                  XEEWrite1BYTE(RELAY_NAME_SUCCESS+3, 0x01);
		                  XEEWriteStrWithLength(RELAY_NAME[3], ptrData);
		                  strcpy(TrapBuffer_First[3],ptrData);
                      //strcpy(TrapBuffer_Second[3],ptrData);
		               }
		               else 
		               {
                     TrapBuffer_First[3][0] = '\0';
                     //TrapBuffer_Second[3][0] = '\0';
                     RelayNameInEEPROM.bits.vRelay4 = 0;
		                 XEEWrite1BYTE(RELAY_NAME_SUCCESS+3, 0x00);	
		               }
		               break;
		         case  READ_NO5_NAME:
		               ptrData = curHTTP.data;
		               if (*ptrData != 0x00)
		               {
		                  RelayNameInEEPROM.bits.vRelay5 = 1;
		                  XEEWrite1BYTE(RELAY_NAME_SUCCESS+4, 0x01);
		                  XEEWriteStrWithLength(RELAY_NAME[4], ptrData);
		                  strcpy(TrapBuffer_First[4],ptrData);
                      //strcpy(TrapBuffer_Second[4],ptrData);
		               }
		               else 
		               {
                     TrapBuffer_First[4][0] = '\0';
                     //TrapBuffer_Second[4][0] = '\0';
                     RelayNameInEEPROM.bits.vRelay5 = 0;
		                 XEEWrite1BYTE(RELAY_NAME_SUCCESS+4, 0x00);	
		               }
		               break;
		         case  READ_NO6_NAME:
		               ptrData = curHTTP.data;
		               if (*ptrData != 0x00)
		               {
		                  RelayNameInEEPROM.bits.vRelay6 = 1;
		                  XEEWrite1BYTE(RELAY_NAME_SUCCESS+5, 0x01);
		                  XEEWriteStrWithLength(RELAY_NAME[5], ptrData);
		                  strcpy(TrapBuffer_First[5],ptrData);
                      //strcpy(TrapBuffer_Second[5],ptrData);
		               }
		               else 
		               {
                     TrapBuffer_First[5][0] = '\0';
                     //TrapBuffer_Second[5][0] = '\0';
                     RelayNameInEEPROM.bits.vRelay6 = 0;
		                 XEEWrite1BYTE(RELAY_NAME_SUCCESS+5, 0x00);	
		               }
		               break;
		         case  READ_NO7_NAME:
		               ptrData = curHTTP.data;
		               if (*ptrData != 0x00)
		               {
		                  RelayNameInEEPROM.bits.vRelay7 = 1;
		                  XEEWrite1BYTE(RELAY_NAME_SUCCESS+6, 0x01);
		                  XEEWriteStrWithLength(RELAY_NAME[6], ptrData);
		                  strcpy(TrapBuffer_First[6],ptrData);
                      //strcpy(TrapBuffer_Second[6],ptrData);
		               }
		               else 
		               {
                     TrapBuffer_First[6][0] = '\0';
                     //TrapBuffer_Second[6][0] = '\0';
                     RelayNameInEEPROM.bits.vRelay7 = 0;
		                 XEEWrite1BYTE(RELAY_NAME_SUCCESS+6, 0x00);	
		               }
		               break;
		         case  READ_NO8_NAME:
		               ptrData = curHTTP.data;
		               if (*ptrData != 0x00)
		               {
		                  RelayNameInEEPROM.bits.vRelay8 = 1;
		                  XEEWrite1BYTE(RELAY_NAME_SUCCESS+7, 0x01);
		                  XEEWriteStrWithLength(RELAY_NAME[7], ptrData);
		                  strcpy(TrapBuffer_First[7],ptrData);
                      //strcpy(TrapBuffer_Second[7],ptrData);
		               }
		               else 
		               {
                     TrapBuffer_First[7][0] = '\0';
                     //TrapBuffer_Second[7][0] = '\0';
                     RelayNameInEEPROM.bits.vRelay8 = 0;
		                 XEEWrite1BYTE(RELAY_NAME_SUCCESS+7, 0x00);	
		               }
		               break;
		                
		         case  READ_NO1_DES:
		               ptrData = curHTTP.data;
		               if (*ptrData != 0x00)
		               {
                      RelayDesInEEPROM.bits.vRelay1 = 1;
		                  XEEWrite1BYTE(RELAY_DES_SUCCESS + 0, 0x01);
		                  XEEWriteStrWithLength(RELAY_DES[0], ptrData);
		               }
		               else 
		               {
                     RelayDesInEEPROM.bits.vRelay1 = 0;
		                 XEEWrite1BYTE(RELAY_DES_SUCCESS + 0, 0x00);	
		               }
		               break;
		         case  READ_NO2_DES:
		               ptrData = curHTTP.data;
		               if (*ptrData != 0x00)
		               {
                      RelayDesInEEPROM.bits.vRelay2 = 1;
		                  XEEWrite1BYTE(RELAY_DES_SUCCESS + 1, 0x01);
		                  XEEWriteStrWithLength(RELAY_DES[1], ptrData);
		               }
		               else 
		               {
                     RelayDesInEEPROM.bits.vRelay2 = 0;
		                 XEEWrite1BYTE(RELAY_DES_SUCCESS + 1, 0x00);	
		               }
		               break;
		         case  READ_NO3_DES:
		               ptrData = curHTTP.data;
		               if (*ptrData != 0x00)
		               {
                      RelayDesInEEPROM.bits.vRelay3 = 1;
		                  XEEWrite1BYTE(RELAY_DES_SUCCESS + 2, 0x01);
		                  XEEWriteStrWithLength(RELAY_DES[2], ptrData);
		               }
		               else 
		               {
                     RelayDesInEEPROM.bits.vRelay3 = 0;
		                 XEEWrite1BYTE(RELAY_DES_SUCCESS + 2, 0x00);	
		               }
		               break;      
	         	case  READ_NO4_DES:
		               ptrData = curHTTP.data;
		               if (*ptrData != 0x00)
		               {
                      RelayDesInEEPROM.bits.vRelay4 = 1;
		                  XEEWrite1BYTE(RELAY_DES_SUCCESS + 3, 0x01);
		                  XEEWriteStrWithLength(RELAY_DES[3], ptrData);
		               }
		               else 
		               {
                     RelayDesInEEPROM.bits.vRelay4 = 0;
		                 XEEWrite1BYTE(RELAY_DES_SUCCESS + 3, 0x00);	
		               }
		               break;
		         case  READ_NO5_DES:
		               ptrData = curHTTP.data;
		               if (*ptrData != 0x00)
		               {
                      RelayDesInEEPROM.bits.vRelay5 = 1;
		                  XEEWrite1BYTE(RELAY_DES_SUCCESS + 4, 0x01);
		                  XEEWriteStrWithLength(RELAY_DES[4], ptrData);
		               }
		               else 
		               {
                     RelayDesInEEPROM.bits.vRelay5 = 0;
		                 XEEWrite1BYTE(RELAY_DES_SUCCESS + 4, 0x00);	
		               }
		               break;
		         case  READ_NO6_DES:
		               ptrData = curHTTP.data;
		               if (*ptrData != 0x00)
		               {
                      RelayDesInEEPROM.bits.vRelay6 = 1;
		                  XEEWrite1BYTE(RELAY_DES_SUCCESS + 5, 0x01);
		                  XEEWriteStrWithLength(RELAY_DES[5], ptrData);
		               }
		               else 
		               {
                     RelayDesInEEPROM.bits.vRelay6 = 0;
		                 XEEWrite1BYTE(RELAY_DES_SUCCESS + 5, 0x00);	
		               }
		               break;
		         case  READ_NO7_DES:
		               ptrData = curHTTP.data;
		               if (*ptrData != 0x00)
		               {
                      RelayDesInEEPROM.bits.vRelay7 = 1;
		                  XEEWrite1BYTE(RELAY_DES_SUCCESS + 6, 0x01);
		                  XEEWriteStrWithLength(RELAY_DES[6], ptrData);
		               }
		               else 
		               {
                     RelayDesInEEPROM.bits.vRelay7 = 0;
		                 XEEWrite1BYTE(RELAY_DES_SUCCESS + 6, 0x00);	
		               }
		               break;	
		         case  READ_NO8_DES:
		               ptrData = curHTTP.data;
		               if (*ptrData != 0x00)
		               {
                      RelayDesInEEPROM.bits.vRelay8 = 1;
		                  XEEWrite1BYTE(RELAY_DES_SUCCESS + 7, 0x01);
		                  XEEWriteStrWithLength(RELAY_DES[7], ptrData);
		               }
		               else 
		               {
                     RelayDesInEEPROM.bits.vRelay8 = 0;
		                 XEEWrite1BYTE(RELAY_DES_SUCCESS + 7, 0x00);	
		               }
		               break;  
		         default:
		               break;
		     	
		     }
			   if (ReadValueState != READ_NO8_DES) 
			   {
			       // Try reading the next parameter
			       curHTTP.smPost = SM_READ_NAME;
			       return HTTP_IO_WAITING;
		     }

	}
	
	for(i=0;i<MAX_OUTPUT_NUM; i++)
	{
		  if (!IsSet(Relay_IsEmail.Val,i)) 
	    {
	       	XEEWrite1BYTE(RELAY_ISEMAIL + i, 0x00);
	    }
	}
		
	step = 0;
	lastSuccess = TRUE;
	strcpypgm2ram((char*)curHTTP.data, "/protect/relay.htm");
	curHTTP.httpStatus = HTTP_REDIRECT;
	return HTTP_IO_DONE;
} 
  
/*****************************************************************************
  Function:
	static HTTP_IO_RESULT HTTPPostListening(void)

  Summary:
	 Process the setup form on protect/link.htm 

  Description:
   none

  Precondition:
	none

  Parameters:
	None

  Return Values:
	HTTP_IO_DONE - the message has been sent
	HTTP_IO_WAITING - the function is waiting for the SMTP process to complete
	HTTP_IO_NEED_DATA - data needed by this function has not yet arrived
  ***************************************************************************/
static HTTP_IO_RESULT HTTPPostListening(void)
{
   BYTE *dest, code, i;
   WORD tempPort;
   IP_ADDR t_ListeningIP;
   
   BYTE IsSynupdated = FALSE;
   BYTE IsLinkAlarm = FALSE;
   BYTE IsRetain = FALSE;
   
   if(curHTTP.byteCount > TCPIsGetReady(sktHTTP) + TCPGetRxFIFOFree(sktHTTP))
		  goto ConfigFailure;
	
	// Ensure that all data is waiting to be parsed.  If not, keep waiting for 
	// all of it to arrive.
	if(TCPIsGetReady(sktHTTP) < curHTTP.byteCount)
		  return HTTP_IO_NEED_DATA;
	while(curHTTP.byteCount)
	{
		if(HTTPReadPostName(curHTTP.data, 8) != HTTP_READ_OK)
		      goto ConfigFailure;
			
		// Read a form field value
	  if(HTTPReadPostValue(curHTTP.data + 8, sizeof(curHTTP.data)-8-2) != HTTP_READ_OK)
		      goto ConfigFailure;
		      
		if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"link"))
			{
				dest = curHTTP.data + 8;
				if (*dest != 0x00)
				{
				   	IsSynEvent2Input = TRUE;
				   	XEEWrite1BYTE(SYN_EVENT_ADDR, 0x01);
				   	IsSynupdated = TRUE;
				}
        else 
				{
			      lastFailure = TRUE;
			      goto ConfigFailure;
				}
			}      
			// Try to match the name value
		else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"set"))
			{
				dest = curHTTP.data + 8;
				if (*dest != 0x00)
				{
				     code = *dest - 0x30;
				     if (code == MULTICAST_NETWORKING && !IsMulticast)
				     {
                  ResetAppSocket();  //reset all TCP sockets
				     }
				     else if (code == TCP_NETWORKING && IsMulticast)
				     {
				     	 ClearRxHashTableEntry();
				     	 IGMPLeaveGroup(); 
				     }
				     IsMulticast = code;
				     XEEWrite1BYTE(MULTICAST_ADDR, IsMulticast);
				}
        else 
				{
			       lastFailure = TRUE;
			       goto ConfigFailure;
				}
		  }
		
		else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"ip1"))
		{// Read the server name
			dest = curHTTP.data + 8;
			if (*dest != 0x00u) 
			{
			        if(!StringToIPAddress(curHTTP.data+8, &t_ListeningIP))
				         goto ConfigFailure;
			        if (t_ListeningIP.Val != Listening_IP.Val)
			        {
			           Listening_IP.Val =  t_ListeningIP.Val ;
			           XEEBeginWrite(LISTENING_IP_ADDR);
	               XEEWriteArray((BYTE*)&Listening_IP, sizeof(IP_ADDR));
	               XEEWrite1BYTE(LISTENING_IP_SUCCESS , 0x01); // 01- success
                 if (Listening_IP.Val == 0x0000ul)
                 {
                    MaxServerConnection = 8;
                    ResetAppSocket(); 
                 }
                 else 
                 {
                     ResetAppSocket();  //inside the function, we used the MaxServerConnection which is 8;
                     MaxServerConnection = 1; 
                 }
                 //ResetAppSocket();
	               for (i=0; i<MaxServerConnection; i++)
	                   ServerSocket[i].IsBuildConnection = TRUE;
			        }
		  }
		}
		else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"port1"))
		{
			dest = curHTTP.data + 8;
			if (*dest != 0x00u) 
			{
			     	    tempPort = (WORD)atol((char*)dest);
			     	    if (SocketPort != tempPort)
			     	    {
			     	      SocketPort = tempPort; 
			     	      XEEWriteStrWithLength(SOCKET_PORT_ADDR, dest);
			     	      XEEWrite1BYTE(SOCK_PORT_SUCCESS, 0x01); // 01- success
			     	      ResetAppSocket(); 
			     	      for (i=0; i<MaxServerConnection; i++)
	                     ServerSocket[i].IsBuildConnection = TRUE;
			          }
			} 
			else 
			{
			    lastFailure = TRUE;
			    goto ConfigFailure;
			}
			
		}

		else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"ip2"))
		{// Read the server name
			dest = curHTTP.data + 8;
			if (*dest != 0x00u) 
			{
			  if(!StringToIPAddress(curHTTP.data+8, &t_ListeningIP))
			  {
				    lastFailure = TRUE;
				    goto ConfigFailure;
				}
				 
				if (!CheckIsValidMulticastIP(t_ListeningIP))
				{
				    lastincorrect = TRUE;
				    goto ConfigFailure;	
				}
			  if (t_ListeningIP.Val != MulticastIP.Val || PreNetworking == TCP_NETWORKING)
			  {
			     if (PreNetworking == MULTICAST_NETWORKING)
			     {
			          IGMPLeaveGroup();
			     }     
			     IGMPJoinGroup(DELAY_JOIN_REPORT);
			     LeaveMulticastIP.Val = MulticastIP.Val;
			     
			     MulticastIP.Val  =  t_ListeningIP.Val ;
			     XEEBeginWrite(LISTENING_IP_ADDR + 4ul);
	         XEEWriteArray((BYTE*)&MulticastIP, sizeof(IP_ADDR));
	         XEEWrite1BYTE(LISTENING_IP_SUCCESS + 1, 0x01); // 01- success
	         ServerSocket[8].IsBuildConnection = TRUE;
			  }
		  }
		}
		else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"mport"))
		{
			dest = curHTTP.data + 8;
			if (*dest != 0x00u) 
			{
			   tempPort = (WORD)atol((char*)dest);
			   if (MulticastPort != tempPort )
			   {
			     MulticastPort = tempPort; 
			     XEEWriteStrWithLength(SOCKET_MPORT_ADDR, dest);
			     XEEWrite1BYTE(SOCK_PORT_SUCCESS + 1, 0x01); // 01- success
			     ServerSocket[8].IsBuildConnection = TRUE;
			   }
			} 
			else 
			{
			    lastFailure = TRUE;
			    goto ConfigFailure;
			}
		}
		else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"alarm"))
		{
		  dest = curHTTP.data + 8;
			if (*dest != 0x00)
			{
			   	IsEnableLinkAlarm = TRUE;
			   	XEEWrite1BYTE(ENABLE_LINKALARM_ADDR, 0x01);
			   	IsLinkAlarm = TRUE;
			}
      else 
			{
			   lastFailure = TRUE;
			   goto ConfigFailure;
			}
		}
		else if(!strcmppgm2ram((char*)curHTTP.data, (ROM char*)"retain"))
		{
		  dest = curHTTP.data + 8;
			if (*dest != 0x00)
			{
			   	IsRetainRelayState = TRUE;
			   	XEEWrite1BYTE(ENABLE_RETAINRELAY_ADDR, 0x01);
			   	IsRetain = TRUE;
			}
      else 
			{
			    lastFailure = TRUE;
			    goto ConfigFailure;
			}
		}		
	}
	PreNetworking = IsMulticast;
	if (!IsSynupdated)
	{
	   IsSynEvent2Input = FALSE;
	   XEEWrite1BYTE(SYN_EVENT_ADDR, 0x00);
	}
	
	if (!IsLinkAlarm)
	{
	    IsEnableLinkAlarm = FALSE;	
	    XEEWrite1BYTE(ENABLE_LINKALARM_ADDR, 0x00);	
	}
	
	if (!IsRetain)
	{
	    IsRetainRelayState = FALSE;	
	    XEEWrite1BYTE(ENABLE_RETAINRELAY_ADDR, 0x00);	
	}
	lastSuccess = TRUE;
  ConfigFailure:	
    strcpypgm2ram((char*)curHTTP.data, "/protect/link.htm");
	  curHTTP.httpStatus = HTTP_REDIRECT;
	  return HTTP_IO_DONE;
}


/*****************************************************************************
  Function:
	BOOL CheckIsValidMulticastIP(IP_ADDR addr)

  Summary:
	Check a IP is a valid Muticast IP address. 

  Description:
        The first Byte should be >= 224 or <=239, and also need can not be a reserved IP address

  Precondition:
	ipaddress: the ip address is the group address the host want to leave

  Parameters:
	None

  Returns:
  	TRUE - It is a valid.
  	FALSE - Not valid.
  ***************************************************************************/
BOOL CheckIsValidMulticastIP(IP_ADDR addr)
{
    static BYTE IP30[19] = {0, 1, 2, 4, 5, 6, 9, 10, 13, 18, 19, 20, 21, 22, 102, 107, 251, 252, 253};
    static BYTE IP31[8] = {1 ,39, 40, 41, 129, 130, 131, 132};
    BYTE i;
    
    if (addr.v[0] < 224 || addr.v[0] > 239 || (addr.v[0] == 239 && addr.v[1] == 255 && addr.v[2] == 255 && addr.v[3] == 250)) 
        return FALSE;
    if (addr.v[2] == 0)
    {
    	for (i= 0; i< 19; i++)
    	{
    	    if (addr.v[3] == IP30[i])
    	      return FALSE;
    	}
    }
    if (addr.v[2] == 1)
    {
    	for (i= 0; i< 8; i++)
    	{
    	    if (addr.v[3] == IP31[i])
    	      return FALSE;
    	}
    }
    
    return TRUE;
}


static HTTP_IO_RESULT HTTPPostSetFactory(void)
{
        
      //  ConfigFactoryDefault();
        
     //   lastSuccess = TRUE;
        strcpypgm2ram((char*)curHTTP.data, "/boot/donefd.htm");
        curHTTP.httpStatus = HTTP_REDIRECT;	

        return HTTP_IO_DONE;
}


void ConfigFactoryDefault(void)
{
        DWORD k;
        static ROM BYTE SerializedMACAddress[6] = {MY_DEFAULT_MAC_BYTE1, MY_DEFAULT_MAC_BYTE2, MY_DEFAULT_MAC_BYTE3, MY_DEFAULT_MAC_BYTE4, MY_DEFAULT_MAC_BYTE5, MY_DEFAULT_MAC_BYTE6};
        BYTE i;
        static ROM char * ROM cReadCommunities[] = SNMP_READ_COMMUNITIES;
        static ROM char * ROM cWriteCommunities[] = SNMP_WRITE_COMMUNITIES;
        ROM char * strCommunity;
 
        memset((void*)&AppConfig, 0x00, sizeof(AppConfig));
        
        AppConfig.Flags.bIsDHCPEnabled = FALSE;
        AppConfig.Flags.bInConfigMode = TRUE;
        memcpypgm2ram((void*)&AppConfig.MyMACAddr, (ROM void*)SerializedMACAddress, sizeof(AppConfig.MyMACAddr));

        AppConfig.MyIPAddr.Val = MY_DEFAULT_IP_ADDR_BYTE1 | MY_DEFAULT_IP_ADDR_BYTE2<<8ul | MY_DEFAULT_IP_ADDR_BYTE3<<16ul | MY_DEFAULT_IP_ADDR_BYTE4<<24ul;
        AppConfig.DefaultIPAddr.Val = AppConfig.MyIPAddr.Val;
        AppConfig.MyMask.Val = MY_DEFAULT_MASK_BYTE1 | MY_DEFAULT_MASK_BYTE2<<8ul | MY_DEFAULT_MASK_BYTE3<<16ul | MY_DEFAULT_MASK_BYTE4<<24ul;
        AppConfig.DefaultMask.Val = AppConfig.MyMask.Val;
        AppConfig.MyGateway.Val = MY_DEFAULT_GATE_BYTE1 | MY_DEFAULT_GATE_BYTE2<<8ul | MY_DEFAULT_GATE_BYTE3<<16ul | MY_DEFAULT_GATE_BYTE4<<24ul;
        AppConfig.PrimaryDNSServer.Val = MY_DEFAULT_PRIMARY_DNS_BYTE1 | MY_DEFAULT_PRIMARY_DNS_BYTE2<<8ul  | MY_DEFAULT_PRIMARY_DNS_BYTE3<<16ul  | MY_DEFAULT_PRIMARY_DNS_BYTE4<<24ul;
        AppConfig.SecondaryDNSServer.Val = MY_DEFAULT_SECONDARY_DNS_BYTE1 | MY_DEFAULT_SECONDARY_DNS_BYTE2<<8ul  | MY_DEFAULT_SECONDARY_DNS_BYTE3<<16ul  | MY_DEFAULT_SECONDARY_DNS_BYTE4<<24ul;
    
           
        for(i = 0; i < SNMP_MAX_COMMUNITY_SUPPORT; i++)
        {
            // Get a pointer to the next community string
            strCommunity = cReadCommunities[i];
            if(i >= sizeof(cReadCommunities)/sizeof(cReadCommunities[0]))
                strCommunity = "";
    
            if(strlenpgm(strCommunity) >= sizeof(AppConfig.readCommunity[0]))
                while(1);
            
            // Copy string into AppConfig
            strcpypgm2ram((char*)AppConfig.readCommunity[i], strCommunity);
    
            // Get a pointer to the next community string
            strCommunity = cWriteCommunities[i];
            if(i >= sizeof(cWriteCommunities)/sizeof(cWriteCommunities[0]))
                strCommunity = "";
 
            if(strlenpgm(strCommunity) >= sizeof(AppConfig.writeCommunity[0]))
                while(1);
    
            // Copy string into AppConfig
            strcpypgm2ram((char*)AppConfig.writeCommunity[i], strCommunity);
        }

        // Load the default NetBIOS Host Name
        memcpypgm2ram(AppConfig.NetBIOSName, (ROM void*)MY_DEFAULT_HOST_NAME, 16);
        FormatNetBIOSName(AppConfig.NetBIOSName);
        AppConfig.Flags.bEnableSNMPv2 = 1;
        SaveAppConfig(&AppConfig);
        bPasswordInEPROM = FALSE;
        XEEWrite1BYTE(PASSWORD_IN_EPROM, 0x00);
        
        for (k=0 ; k<MAX_CONTACT_NUM; k++)
        {
	         XEEWrite1BYTE(RELAY_ISEMAIL + k,       0);
	         XEEWrite1BYTE(RELAY_DES_SUCCESS + k,   0);
           XEEWrite1BYTE(RELAY_NAME_SUCCESS + k,  0);
	         XEEWrite1BYTE(CONTACT_METHOD_ADDR + k, 0);
        }
        
        memset((void*)&ContactAlarmTimes, 0x00, 8*sizeof(WORD));
        Connection.recordtimes = 0x00;
        XEEWrite1BYTE(CONTACT_CONTROL_EMAIL, 0x00);
        bSMTPWriteEPROMSuccess.Val = 0x00;
        for(k=0; k<7; k++)
        {   
           XEEWrite1BYTE(EMAIL_EPROM_SUCCESS + k , 0x00);
        }
        EmailServer[0] = 0x00;
        EmailServer[0] = 0x00;  
        EmailUsername[0] = 0x00;
        EmailPassword[0] = 0x00;
        EmailFrom[0] = 0x00;    
        EmailSendTo[0] = 0x00;  
        EmailSendCc[0] = 0x00;  
        
        SMTPClient.UseSecurity = 0;
        XEEWrite1BYTE(EMAIL_SSL_ADDR, 0x00);
        //IsSync = 0;
        XEEWrite1BYTE(TIMESYNC_ADDR , 0x00);
        //TimeZone = 2;
        XEEWrite1BYTE(TIMEZONE_ADDR , 0x02);
        //IsDSTAdjust = 1;
        XEEWrite1BYTE(DSTADJUST_ADDR , 0x01);
        
        for(k=0; k<2; k++)
        {   
           bNTPInEPROM[k] = FALSE;
           XEEWrite1BYTE(NTP_IN_EPROM + k , 0x00);
        }
        
        for(k=0; k<4; k++)
        {
           XEEWrite1BYTE(SNMP_PORT_SUCCESS   + k, 0x00);
           XEEWrite1BYTE(DNPV3_PORT_SUCCESS   + k, 0x00);
        }
        
        #if defined(STACK_USE_DNPV3)    
        for(k=0; k<5; k++)
        {
            XEEWrite1BYTE(DNPV3_ENABLE_ADDR   + k, 0x00);
        }
        #endif
        
        for(k=0; k<7; k++)
        {
            XEEWrite1BYTE(SNMP_PORT_SUCCESS    + k, 0x00);
        }        
        //strcpypgm2ram((char*)NTP_Server, "pool.ntp.org");
        
        //NTP_Port = 123;
        
        XEEWrite1BYTE(CONTACT_CONTROL_EMAIL, 0x00);
        
        for(k=0; k<2; k++)
        {   
             XEEWrite1BYTE(LISTENING_IP_SUCCESS + k, 0x00); 
             XEEWrite1BYTE(SOCK_PORT_SUCCESS   + k, 0x00); 
        }
       
        XEEWrite1BYTE(MULTICAST_ADDR, 0x00);
        XEEWrite1BYTE(ENABLE_LINKALARM_ADDR, 0x00);
        XEEWrite1BYTE(ENABLE_RETAINRELAY_ADDR, 0x00);
        XEEWrite1BYTE(MODBUS_ENABLE_ADDR, 0x00);  //enable Modbus
        bMODBUSInEPROM = FALSE;
        XEEWrite1BYTE(MODBUS_IN_EPROM, 0x00);
        bMODBUSBaseInEPROM = FALSE;
        bMODBUSBase1InEPROM = FALSE;
        XEEWrite1BYTE(MODBUS_BASE_IN, 0x00);
        XEEWrite1BYTE(MODBUS_BASE1_IN, 0x00);
        XEEWrite1BYTE(MODBUS_LEN_ADDR, 0x8); 
      	XEEWrite1BYTE(MODBUS_LEN1_ADDR, 0x8);
        XEEWrite1BYTE(TRAP_MESSAGE_MODEL_ADDR,0);
        XEEWrite1BYTE(TRAP_ENABLE_ADDR,0);
        XEEWrite1BYTE(SNMP_V2_ENABLE_ADDR,1);
        XEEWrite1BYTE(SNMP_V3_ENABLE_ADDR,0);
        Reset();
}


/****************************************************************************
  Section:
	Dynamic Variable Callback Functions
  ***************************************************************************/

/*****************************************************************************
  Function:
	void HTTPPrint_varname(void)
	
  Internal:
  	See documentation in the TCP/IP Stack API or HTTP2.h for details.
  ***************************************************************************/

void HTTPPrint_builddate(void)
{
    curHTTP.callbackPos = 0x01;
    if(TCPIsPutReady(sktHTTP) < strlenpgm((ROM char*)__DATE__))
        return;
 
    curHTTP.callbackPos = 0x00;
    TCPPutROMString(sktHTTP, (ROM void*)__DATE__);
}
/***
void HTTPPrint_tcpipversion(void)
{
	TCPPutROMString(sktHTTP, (ROM void*)TCPIP_STACK_VERSION);
}

void HTTPPrint_version(void)
{
	TCPPutROMString(sktHTTP, (ROM void*)"v1.1.0");
}
***/


void HTTPPrintIP(IP_ADDR ip)
{
	BYTE digits[4];
	BYTE i;
	
	for(i = 0; i < 4u; i++)
	{
		if(i)
			TCPPut(sktHTTP, '.');
		uitoa(ip.v[i], digits);
		TCPPutString(sktHTTP, digits);
	}
}

void HTTPPrint_config_hostname(void)
{
	  TCPPutString(sktHTTP, AppConfig.NetBIOSName);
}

void HTTPPrint_smtp_server(void)
{
	WORD Length;
 
  Length = strlen((char *)EmailServer);
  if (Length)
  {
     if(TCPIsPutReady(sktHTTP) < Length)
     {
       curHTTP.callbackPos = 0x01;  //when curHTTP.callbackPos is non-zero, the function will be called again when more buffer space is available.
       return;
     }
     TCPPutString(sktHTTP, EmailServer);
     curHTTP.callbackPos = 0x00;
  }
  else 	
  {
     TCPPutROMString(sktHTTP, (ROM BYTE*)"");	
  }
}

void HTTPPrint_smtp_port(void)
{
	BYTE Length;
	if (bSMTPWriteEPROMSuccess.bits.vPort)
	{
	    XEEReadStr2Buffer(EMAIL_PORT_ADDR, StringBuffer, &Length);
	    TCPPutString(sktHTTP, StringBuffer);
  }
  else 
  {
  	  TCPPutROMString(sktHTTP, (ROM BYTE*)"25");
  }
}


void HTTPPrint_smtp_user(void)
{
	WORD Length;

	Length = strlen((char *)EmailUsername);
	if (Length)
	{
		  if(TCPIsPutReady(sktHTTP) < Length)
      {
		     curHTTP.callbackPos = 0x01;  //when curHTTP.callbackPos is non-zero, the function will be called again when more buffer space is available.
		     return;
	    }	
	    TCPPutString(sktHTTP, EmailUsername);
	    curHTTP.callbackPos = 0x00;
  }
  else 
  {
      TCPPutROMString(sktHTTP, (ROM BYTE*)"");
  }
}

void HTTPPrint_smtp_pass(void)
{
	WORD Length;

	Length = strlen((char *)EmailPassword);
	if (Length)
	{
	   TCPPutString(sktHTTP, EmailPassword);
  }
  else {
     TCPPutROMString(sktHTTP, (ROM BYTE*)"");
  }
}

void HTTPPrint_smtp_from(void)
{
	WORD Length;
	Length = strlen((char *)EmailFrom);
	if (Length)
	{
		if(TCPIsPutReady(sktHTTP) < Length)
    {
	     curHTTP.callbackPos = 0x01;  //when curHTTP.callbackPos is non-zero, the function will be called again when more buffer space is available.
	     return;
	  }
	  TCPPutString(sktHTTP, EmailFrom);
	  curHTTP.callbackPos = 0x00;
  }
  else {
        TCPPutROMString(sktHTTP, (ROM BYTE*)"");
  }
}

void HTTPPrint_smtp_to(void)
{
	WORD Length;

	Length = strlen((char *)EmailSendTo);
	if (Length)
	{
		if(TCPIsPutReady(sktHTTP) < Length)
    {
		  curHTTP.callbackPos = 0x01;  //when curHTTP.callbackPos is non-zero, the function will be called again when more buffer space is available.
		  return;
	  }
	  TCPPutString(sktHTTP, EmailSendTo);
	  curHTTP.callbackPos = 0x00;
  }
  else {
     TCPPutROMString(sktHTTP, (ROM BYTE*)"");	
  }
}

void HTTPPrint_smtp_cc(void)
{
	WORD Length;
	Length = strlen((char *)EmailSendCc);
	if (Length)
	{
		if(TCPIsPutReady(sktHTTP) < Length)
    {
		  curHTTP.callbackPos = 0x01;  //when curHTTP.callbackPos is non-zero, the function will be called again when more buffer space is available.
		  return;
	  }
	    TCPPutString(sktHTTP, EmailSendCc);
	    curHTTP.callbackPos = 0x00;
  }
  else 
  {
     TCPPutROMString(sktHTTP, (ROM BYTE*)"");		
  }
}

void HTTPPrint_temail(void)
{
    BYTE code;
    code = XEERead1BYTE(EMAIL_TEST_ADDR) & 0x01;
    if (code)
	      TCPPutROMString(sktHTTP, (ROM BYTE *)"checked");
	
}

void HTTPPrint_config_dhcpchecked(void)
{
	if(AppConfig.Flags.bIsDHCPEnabled)
		TCPPutROMString(sktHTTP, (ROM BYTE*)"checked");
}

void HTTPPrint_config_ip(void)
{
    HTTPPrintIP(AppConfig.MyIPAddr);
}

void HTTPPrint_config_gw(void)
{
	  HTTPPrintIP(AppConfig.MyGateway);
}

void HTTPPrint_config_subnet(void)
{
	  HTTPPrintIP(AppConfig.MyMask);
}

void HTTPPrint_config_dns1(void)
{
	  HTTPPrintIP(AppConfig.PrimaryDNSServer);
}

void HTTPPrint_config_dns2(void)
{
	  HTTPPrintIP(AppConfig.SecondaryDNSServer);
}

void HTTPPrint_config_mac(void)
{
	BYTE i;
	
	if(TCPIsPutReady(sktHTTP) < 18u)
	{//need 17 bytes to write a MAC
		curHTTP.callbackPos = 0x01;
		return;
	}	
	
	// Write each byte
	for(i = 0; i < 6u; i++)
	{
		if(i)
			TCPPut(sktHTTP, ':');
		TCPPut(sktHTTP, btohexa_high(AppConfig.MyMACAddr.v[i]));
		TCPPut(sktHTTP, btohexa_low(AppConfig.MyMACAddr.v[i]));
	}
	
	// Indicate that we're done
	curHTTP.callbackPos = 0x00;
}


void HTTPPrint_reboot(void)
{
	Reset();
}

void HTTPPrint_donefd(void)
{
	ConfigFactoryDefault();
}


void HTTPPrint_rebootaddr(void)
{// This is the expected address of the board upon rebooting
    TCPPutString(sktHTTP, AppConfig.NetBIOSName);
}


void HTTPPrint_status_ok(void)
{
	if(lastSuccess)
		TCPPutROMString(sktHTTP, (ROM BYTE*)"block");
	else
		TCPPutROMString(sktHTTP, (ROM BYTE*)"none");
	lastSuccess = FALSE;
}

void HTTPPrint_reset_ok(void)
{
	if(lastSuccess)
		TCPPutROMString(sktHTTP, (ROM BYTE*)"block");
	else
		TCPPutROMString(sktHTTP, (ROM BYTE*)"none");
	lastSuccess = FALSE;
}

void HTTPPrint_status_fail(void)
{
	if(lastFailure)
		TCPPutROMString(sktHTTP, (ROM BYTE*)"block");
	else
		TCPPutROMString(sktHTTP, (ROM BYTE*)"none");
	lastFailure = FALSE;
}

void HTTPPrint_status_incorrect(void)
{
	if(lastincorrect)
		TCPPutROMString(sktHTTP, (ROM BYTE*)"block");
	else
		TCPPutROMString(sktHTTP, (ROM BYTE*)"none");
	lastincorrect = FALSE;
}


void HTTPPrint_conctl(BYTE num, BYTE state)
{
   if (state == bContactMethod[num-1])
       TCPPutROMString(sktHTTP, (ROM BYTE*)"SELECTED");
}

void HTTPPrint_Statedis(BYTE num)
{
	// Determine which LED to check

	switch(num)
	{
		case 0:
			   num = CH0_IO;
			   break;
    case 1:
			   num = CH1_IO;
			   break;	
    case 2:
			   num = CH2_IO;
			   break;					
    case 3:
			   num = CH3_IO;
			   break;
		case 4:
			   num = CH4_IO;
			   break;
    case 5:
			   num = CH5_IO;
			   break;	
    case 6:
			   num = CH6_IO;
			   break;					
    case 7:
			   num = CH7_IO;
			   break;			
		default:
			   num = 0;			
	}
	
	if(num)
	{
		    TCPPutROMString(sktHTTP, (ROM BYTE*)"ON"); 
	}
  else 
  {
	      TCPPutROMString(sktHTTP, (ROM BYTE*)"OFF");
  }
	return;
}


void HTTPPrint_smtps_no(void)
{
   if (SMTPClient.UseSecurity == SMTP_NO_SECURITY)
        TCPPutROMString(sktHTTP, (ROM BYTE*)"checked");
}  

void HTTPPrint_smtps_ssl(void)
{
   if (SMTPClient.UseSecurity == SMTP_SSL)
        TCPPutROMString(sktHTTP, (ROM BYTE*)"checked");
}  

void HTTPPrint_smtps_tls(void)
{
   if (SMTPClient.UseSecurity == SMTP_TLS)
        TCPPutROMString(sktHTTP, (ROM BYTE*)"checked");
}  


void HTTPPrint_env2(void)
{
   if (AppConfig.Flags.bEnableSNMPv2)
   {
   	TCPPutROMString(sktHTTP, (ROM BYTE*)"checked");
   }	
}

void HTTPPrint_env3(void)
{
   if (AppConfig.Flags.bEnableSNMPv3)
   {
   	TCPPutROMString(sktHTTP, (ROM BYTE*)"checked");
   }	
}

// SNMP Read communities configuration page
void HTTPPrint_read_comm(WORD num)
{
	#if defined(STACK_USE_SNMP_SERVER)
	// Ensure no one tries to read illegal memory addresses by specifying 
	// illegal num values.
	if(num >= SNMP_MAX_COMMUNITY_SUPPORT)
		return;
		
	// Send proper string
	TCPPutString(sktHTTP, AppConfig.readCommunity[num]);
	#endif
}

// SNMP Write communities configuration page
void HTTPPrint_write_comm(WORD num)
{
	#if defined(STACK_USE_SNMP_SERVER)
	// Ensure no one tries to read illegal memory addresses by specifying 
	// illegal num values.
	if(num >= SNMP_MAX_COMMUNITY_SUPPORT)
		return;
		
	// Send proper string
	TCPPutString(sktHTTP, AppConfig.writeCommunity[num]);
	#endif
}

void HTTPPrint_usm_user(void)
{
       TCPPutROMString(sktHTTP, AppConfig.usmUser);
}

void HTTPPrint_auth(WORD state)
{
   if (state == AppConfig.bSNMPv3Auth)
       TCPPutROMString(sktHTTP, (ROM BYTE*)"SELECTED");
}

void HTTPPrint_auth_key(void)
{
    TCPPutROMString(sktHTTP, AppConfig.authKey);	
}

void HTTPPrint_priv(WORD state)
{
   if (state == AppConfig.bSNMPv3Priv)
       TCPPutROMString(sktHTTP, (ROM BYTE*)"SELECTED");
}

void HTTPPrint_priv_key(void)
{
    TCPPutROMString(sktHTTP, AppConfig.privKey);	
}


void HTTPPrint_snmp_port(void)
{
      uitoa(snmp_agent_port, StringBuffer);
      TCPPutString(sktHTTP, StringBuffer);
}


void HTTPPrint_trap_port(void)
{
     #if !defined(SNMP_TRAP_DISABLED)
      uitoa(snmp_nms_port, StringBuffer);
      TCPPutString(sktHTTP, StringBuffer);
    #endif
}

void HTTPPrint_trap_ip(void)
{
   #if !defined(SNMP_TRAP_DISABLED)
    HTTPPrintIP(trapInfo.table[0].IPAddress);
   #endif
}


void HTTPPrint_trap_cm(void)
{
	#if !defined(SNMP_TRAP_DISABLED)
	TCPPutString(sktHTTP, trapInfo.table[0].community);
	#endif
}

void HTTPPrint_trap_port2(void)
{
      #if !defined(SNMP_TRAP_DISABLED)
      uitoa(snmp_nms_port2, StringBuffer);
      TCPPutString(sktHTTP, StringBuffer);
      #endif
}

void HTTPPrint_trap_ip2(void)
{
    #if !defined(SNMP_TRAP_DISABLED)
    HTTPPrintIP(trapInfo.table[1].IPAddress);
    #endif
}

void HTTPPrint_trap_cm2(void)
{
	#if !defined(SNMP_TRAP_DISABLED)
	TCPPutString(sktHTTP, trapInfo.table[1].community);
	#endif
}

void HTTPPrint_entrap(void)
{
  #if !defined(SNMP_TRAP_DISABLED)	
   if (trapInfo.table[0].Flags.bEnabled)
   {
   	TCPPutROMString(sktHTTP, (ROM BYTE*)"checked");
   }
  #endif	
}


void HTTPPrint_msgmodel(WORD state)
{
  #if !defined(SNMP_TRAP_DISABLED) 
   BYTE code;
   code = XEERead1BYTE(TRAP_MESSAGE_MODEL_ADDR);
   if (state == code)	
	TCPPutROMString(sktHTTP, (ROM BYTE*)"SELECTED");
  #endif	
}

void HTTPPrint_dnp(void)
{
#if defined(STACK_USE_DNPV3)    
   
   if (dnpCtr.enable)
   {
   	TCPPutROMString(sktHTTP, (ROM BYTE*)"checked");
   }	
#endif      
}

void HTTPPrint_cls(void)
{
#if defined(STACK_USE_DNPV3)    

   if (dnpCtr.en_class60)
   {
   	TCPPutROMString(sktHTTP, (ROM BYTE*)"checked");
   }	
#endif      
}

void HTTPPrint_usol(void)
{
#if defined(STACK_USE_DNPV3)    

   if (dnpCtr.en_unsol)
   {
   	TCPPutROMString(sktHTTP, (ROM BYTE*)"checked");
   }	
#endif      
}

void HTTPPrint_secu(void)
{
#if defined(STACK_USE_DNPV3)    
   if (dnpCtr.en_secure)
   {
   	TCPPutROMString(sktHTTP, (ROM BYTE*)"checked");
   }	
#endif      
}

void HTTPPrint_time(void)
{
#if defined(STACK_USE_DNPV3)    
   if (dnpCtr.en_syntime)
   {
   	TCPPutROMString(sktHTTP, (ROM BYTE*)"checked");
   }	
#endif      
}

//void HTTPPrint_dip(void)
//{
//    HTTPPrintIP(dnpCtr.host_ip);
//}

void HTTPPrint_dport(void)
{
#if defined(STACK_USE_DNPV3)    
      uitoa(dnpCtr.port, StringBuffer);
      TCPPutString(sktHTTP, StringBuffer);
#endif      
}

void HTTPPrint_sadr(void)
{
#if defined(STACK_USE_DNPV3)    
      uitoa(dnpCtr.sadr, StringBuffer);
      TCPPutString(sktHTTP, StringBuffer);
#endif      
}

void HTTPPrint_dadr(void)
{
#if defined(STACK_USE_DNPV3)    
      uitoa(dnpCtr.dadr, StringBuffer);
      TCPPutString(sktHTTP, StringBuffer);
#endif      
}

void HTTPPrint_do(vois)
{
#if defined(STACK_USE_DNPV3)    
   if (dnpCtr.domodel)
   {
   	TCPPutROMString(sktHTTP, (ROM BYTE*)"checked");
   }	
#endif      
}

void HTTPPrint_to(void)
{
#if defined(STACK_USE_DNPV3)    
      uitoa(dnpCtr.timeout, StringBuffer);
      TCPPutString(sktHTTP, StringBuffer);
#endif      
}


void SetInitDateTime(void)
{
   rtccTime     localTime;
   rtccDate     localDate;	
   localDate.year = 0x16;
   localDate.mday = 1;
   localDate.mon = 1;
   localDate.wday = 5;
   localTime.min = 1;
   localTime.sec = 1;
   localTime.hour = 1;
   
	 RtccSetTimeDate(localTime.l, localDate.l);
}
/****
//void HTTPPrint_year(void)
{
   if (gDate.year<0x99)
   {
     uitoa(BCDTOBYTE(gDate.year), StringBuffer);
     TCPPutROMString(sktHTTP, StringBuffer);        	
   }
   else 
   {
      SetInitDateTime();
      TCPPutROMString(sktHTTP, (BYTE*)"16"); 
   }
}

//void HTTPPrint_mon(void)
{
     BYTE monbcd;
     RtccGetTimeDate(&gTime, &gDate);
     monbcd = (gDate.mon >> 4)*10 + (gDate.mon & 0x0f);
     
     switch(monbcd)
     {
     	   case 1:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"Jan");
     	   	break;
     	   case 2:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"Feb");
     	   	break;
     	  case 3:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"Mar");
     	   	break;
     	  case 4:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"Apr");
     	   	break;
     	  case 5:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"May");
     	   	break;
     	  case 6:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"Jun");
     	   	break;
     	  case 7:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"Jul");
     	   	break;
     	  case 8:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"Aug");
     	   	break;
     	  case 9:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"Sep");
     	   	break;
     	  case 10:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"Oct");
     	   	break; 	
     	  case 11:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"Nov");
     	   	break;
     	  case 12:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"Dec");
     	   	break;
     	  default:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"Jan");
     	   	break;
     	
     }
 
}

//void HTTPPrint_day(void)
{
        if (gDate.mday<=0x31)
        {
          uitoa(BCDTOBYTE(gDate.mday), StringBuffer);
          TCPPutROMString(sktHTTP, StringBuffer);        	
        }
        else 
        {
           SetInitDateTime();
           TCPPutROMString(sktHTTP, (BYTE*)"1"); 
        }
}

//void HTTPPrint_hour(void)
{
        if (gTime.hour<0x24)
        {
           uitoa(BCDTOBYTE(gTime.hour), StringBuffer);
           TCPPutROMString(sktHTTP, StringBuffer);        	
        }
        else 
        {
           SetInitDateTime();
           TCPPutROMString(sktHTTP, (BYTE*)"1"); 
        }
}

//void HTTPPrint_minute(void)
{
        if (gTime.min<0x60)
        {
           uitoa(BCDTOBYTE(gTime.min), StringBuffer);
           TCPPutROMString(sktHTTP, StringBuffer);        	
        }
        else 
        {
           SetInitDateTime();
           TCPPutROMString(sktHTTP, (BYTE*)"1"); 
        }
}

//void HTTPPrint_second(void)
{
        uitoa(BCDTOBYTE(gTime.sec), StringBuffer);
        TCPPutROMString(sktHTTP, StringBuffer);        	
}
****/
void HTTPPrint_calendar(void)
{
     BYTE monbcd;
     BYTE tempBuff[6];
     
     if (!IsSync)
     {
     		 TCPPutROMString(sktHTTP, (ROM BYTE*)"  Not Available");
     	   return;
     }
     
     RtccGetTimeDate(&gTime, &gDate);
     
     if (!IsWrongTimeFormat(gDate.year, gDate.mday, gTime.hour, gTime.min, gTime.sec))
     	{
     		  TCPPutROMString(sktHTTP, (ROM BYTE*)"  Not Available");
     	    return;
     	}
     
     monbcd = (gDate.mon >> 4)*10 + (gDate.mon & 0x0f);	
     switch(monbcd)
     {
     	   case 1:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"  Jan-");
     	   	break;
     	   case 2:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"  Feb-");
     	   	break;
     	  case 3:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"  Mar-");
     	   	break;
     	  case 4:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"  Apr-");
     	   	break;
     	  case 5:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"  May-");
     	   	break;
     	  case 6:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"  Jun-");
     	   	break;
     	  case 7:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"  Jul-");
     	   	break;
     	  case 8:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"  Aug-");
     	   	break;
     	  case 9:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"  Sep-");
     	   	break;
     	  case 10:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"  Oct-");
     	   	break; 	
     	  case 11:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"  Nov-");
     	   	break;
     	  case 12:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"  Dec-");
     	   	break;
     	  default:
     	   	TCPPutROMString(sktHTTP, (ROM BYTE*)"  Jan-");
     	   	break;
     }
 	   uitoa(BCDTOBYTE(gDate.mday), StringBuffer);   //day
 	   tempBuff[0] = gDate.mday>>4 | 0x30;
 	   tempBuff[1] = (gDate.mday & 0x0f) | 0x30;
 	   tempBuff[2] = 0x00;
     TCPPutROMString(sktHTTP, tempBuff); 
     
     TCPPutROMString(sktHTTP, (ROM BYTE*)"-20");  //year
     tempBuff[0] = gDate.year>>4 | 0x30;
 	   tempBuff[1] = (gDate.year & 0x0f) | 0x30;
 	   tempBuff[2] = 0x00;
     TCPPutROMString(sktHTTP, tempBuff); 
	   
	   //TCPPutROMString(sktHTTP, (ROM BYTE*)"   ");  //space
	   
	   tempBuff[0] = 0x20;
 	   tempBuff[1] = (gTime.hour >> 4) | 0x30;
 	   tempBuff[2] = (gTime.hour & 0x0f) | 0x30;
 	   tempBuff[3] = 0x00;
     TCPPutROMString(sktHTTP, tempBuff); 
     
     tempBuff[0] = 0x3a;
 	   tempBuff[1] = (gTime.min >> 4) | 0x30;
 	   tempBuff[2] = (gTime.min & 0x0f) | 0x30;
 	   tempBuff[3] = 0x00;
     TCPPutROMString(sktHTTP, tempBuff); 
     
     tempBuff[0] = 0x3a;
 	   tempBuff[1] = (gTime.sec >> 4) | 0x30;
 	   tempBuff[2] = (gTime.sec & 0x0f) | 0x30;
 	   tempBuff[3] = 0x00;
     TCPPutROMString(sktHTTP, tempBuff);
}


void HTTPPrint_ntpserver(void)
{
	 WORD Length;
   Length = strlen((char *)NTP_Server);
   if (Length)
   {
      if(TCPIsPutReady(sktHTTP) < Length)
      {
	      curHTTP.callbackPos = 0x01;  //when curHTTP.callbackPos is non-zero, the function will be called again when more buffer space is available.
	      return;
	    }
	    TCPPutString(sktHTTP, NTP_Server);
	    curHTTP.callbackPos = 0x00;
	 }
	 else 	
   {
      TCPPutROMString(sktHTTP, (ROM BYTE*)"pool.ntp.org");	
   }	
}

void HTTPPrint_ntpport(void)
{
	BYTE Length;
	if (bNTPInEPROM[1])
	{
	  XEEReadStr2Buffer(NTP_PORT_ADDR, StringBuffer, &Length);
	  TCPPutString(sktHTTP, StringBuffer);
  }
  else 
  {
  	  TCPPutROMString(sktHTTP, (ROM BYTE*)"123");
  }
}

void HTTPPrint_alarmresult(WORD mContact, WORD row)
{
	DWORD LOGCONTACTADDR[MAX_CONTACT_NUM] = {LOG_NO1CONTACT_RECORD, LOG_NO2CONTACT_RECORD, LOG_NO3CONTACT_RECORD, LOG_NO4CONTACT_RECORD,
	                           LOG_NO5CONTACT_RECORD, LOG_NO6CONTACT_RECORD, LOG_NO7CONTACT_RECORD, LOG_NO8CONTACT_RECORD};
    
        DWORD FirstRowEEPROM, TakeDataRowEEPROM, ADDR;
        
        BYTE IP_Buff[16] = {0};
    
        BYTE i;
        BYTE code;
        IP_ADDR IP;
        
        if (ContactAlarmTimes[mContact] > 10ul)
           // FirstRowEEPROM = PingResult_PingTimes[ip] % 10ul - 1ul;
              FirstRowEEPROM = ContactAlarmTimes[mContact] % 10ul;
        else 
        {
            if (row >= ContactAlarmTimes[mContact])
            {
            	if(TCPIsPutReady(sktHTTP) < 40u)
	            {
		             curHTTP.callbackPos = 0x01;
		             return;
	            }
	            curHTTP.callbackPos = 0x00;
              TCPPutROMString(sktHTTP, (ROM BYTE*)"&nbsp</td><td>&nbsp</td><td>&nbsp");
              return;
            }
            FirstRowEEPROM = 0ul;
        }
        if(TCPIsPutReady(sktHTTP) < 80u)
	      {
		       curHTTP.callbackPos = 0x01;
		       return;
	      }
        curHTTP.callbackPos = 0x00;
        TakeDataRowEEPROM = (FirstRowEEPROM + (DWORD)row) % 10ul;
        
        ADDR = LOGCONTACTADDR[mContact] + TakeDataRowEEPROM * LOG_ITEM_LEN;
        
        XEEReadArray(ADDR, LocalBuffer, LOG_ITEM_LEN);
        
        TCPPutROMString(sktHTTP, LocalBuffer);
        
        TCPPutROMString(sktHTTP,(ROM BYTE*)"</td><td>");
        
        code = LocalBuffer[LEN_DATETIME];  //output contact state
        
        if (code == 0u)  
        {
             TCPPutROMString(sktHTTP,(ROM BYTE*)"OFF</td><td>");
        }
        else 
        {
             TCPPutROMString(sktHTTP,(ROM BYTE*)"ON</td><td>");
        }
        code = LocalBuffer[LEN_DATETIME + 1];   //contact method
        if (code == 1)  
        {
             for(i=0; i<4; i++)
             {
                IP.v[i] = LocalBuffer[LEN_DATETIME + 2 + i];
             }
             PrintIP2Buff(IP, IP_Buff);
             TCPPutROMString(sktHTTP,IP_Buff);
        }
        else if (code == 0)
        {
             TCPPutROMString(sktHTTP, (ROM BYTE*)"Manual");
        }
} 
/****
void HTTPPrint_alarmresult(WORD mContact, WORD row)
{
	      BYTE* LOGCONTACTADDR[MAX_CONTACT_NUM] = {mLOG_NO1CONTACT_RECORD, mLOG_NO2CONTACT_RECORD, mLOG_NO3CONTACT_RECORD, mLOG_NO4CONTACT_RECORD,
	                                               mLOG_NO5CONTACT_RECORD, mLOG_NO6CONTACT_RECORD, mLOG_NO7CONTACT_RECORD, mLOG_NO8CONTACT_RECORD};
    
        DWORD FirstRowEEPROM, TakeDataRowEEPROM;
        BYTE* ADDR;
        
        BYTE IP_Buff[16] = {0};
    
        BYTE i;
        BYTE code;
        IP_ADDR IP;
        
        if (ContactAlarmTimes[mContact] > 10ul)
           // FirstRowEEPROM = PingResult_PingTimes[ip] % 10ul - 1ul;
              FirstRowEEPROM = ContactAlarmTimes[mContact] % 10ul;
        else 
        {
            if (row >= ContactAlarmTimes[mContact])
            {
            	if(TCPIsPutReady(sktHTTP) < 40u)
	            {
		             curHTTP.callbackPos = 0x01;
		             return;
	            }
	            curHTTP.callbackPos = 0x00;
              TCPPutROMString(sktHTTP, (ROM BYTE*)"&nbsp</td><td>&nbsp</td><td>&nbsp");
              return;
            }
            FirstRowEEPROM = 0ul;
        }
        if(TCPIsPutReady(sktHTTP) < 80u)
	      {
		       curHTTP.callbackPos = 0x01;
		       return;
	      }
        curHTTP.callbackPos = 0x00;
        TakeDataRowEEPROM = (FirstRowEEPROM + (DWORD)row) % 10ul;
        
        ADDR = LOGCONTACTADDR[mContact] + TakeDataRowEEPROM * LOG_ITEM_LEN;
        memcpy(LocalBuffer, ADDR, LOG_ITEM_LEN);
        //XEEReadArray(ADDR, LocalBuffer, LOG_ITEM_LEN);
        
        TCPPutROMString(sktHTTP, LocalBuffer);
        TCPPutROMString(sktHTTP,(ROM BYTE*)"</td><td>");
        code = LocalBuffer[LEN_DATETIME];  //output contact state
        
        if (code == 0u)  
        {
             TCPPutROMString(sktHTTP,(ROM BYTE*)"OFF</td><td>");
        }
        else 
        {
             TCPPutROMString(sktHTTP,(ROM BYTE*)"ON</td><td>");
        }
        code = LocalBuffer[LEN_DATETIME + 1];   //contact method
        if (code == 1)  
        {
             for(i=0; i<4; i++)
             {
                IP.v[i] = LocalBuffer[LEN_DATETIME + 2 + i];
             }
             PrintIP2Buff(IP, IP_Buff);
             TCPPutROMString(sktHTTP,IP_Buff);
        }
        else if (code == 0)
        {
             TCPPutROMString(sktHTTP, (ROM BYTE*)"Manual");
        }
} 
****/

void PrintIP2Buff(IP_ADDR ip, BYTE *Buff)
{
	BYTE digits[4];
	BYTE i, j, k;
	j = 0;
	for(i = 0; i < 4u; i++)
	{
		if(i)
		{
		   *(Buff + j) = '.' ;
		   j++;
		}
		uitoa(ip.v[i], digits);
		k = 0;
		while (digits[k])
		{
		    *(Buff + j) = digits[k++]; 
		    j++;
		}
	}
  *(Buff + j) = 0x00; // terminating NULL
}


void HTTPPrint_IsManu(void)
{
   if (!IsSync)
   {
   	TCPPutROMString(sktHTTP, (ROM BYTE*)"checked");
   }	
}

void HTTPPrint_IsSync(void)
{
   if (IsSync)
   {
   	TCPPutROMString(sktHTTP, (ROM BYTE*)"checked");
   }
}

void HTTPPrint_link(void)
{
   if (IsSynEvent2Input)
   {
      TCPPutROMString(sktHTTP, (ROM BYTE*)"checked");
   }		
}

void HTTPPrint_daylight(void)
{
  if (IsDSTAdjust)
  {
  	TCPPutROMString(sktHTTP, (ROM BYTE*)"checked");
  }   
}

void HTTPPrint_zone(WORD num)
{
   if (num == TimeZone)
   {
   	TCPPutROMString(sktHTTP, (ROM BYTE*)"selected");
   }
}


void HTTPPrint_ise(WORD i)
{
  if (IsSet(Relay_IsEmail.Val, i))
     TCPPutROMString(sktHTTP, (ROM BYTE*)"checked");
}


void HTTPPrint_name(WORD num)
{
   BYTE  wLen;
   BYTE  code;
   DWORD NAME[MAX_CONTACT_NUM] = {NO1_RELAY_NAME, NO2_RELAY_NAME, NO3_RELAY_NAME, NO4_RELAY_NAME, NO5_RELAY_NAME, NO6_RELAY_NAME, NO7_RELAY_NAME, NO8_RELAY_NAME};

   if (IsSet(RelayNameInEEPROM.Val,num))
   {
       if(TCPIsPutReady(sktHTTP) < 30)
       {
	        curHTTP.callbackPos = 0x01;  //when curHTTP.callbackPos is non-zero, the function will be called again when more buffer space is available.
	        return;
       }
       XEEReadStr2Buffer(NAME[num], StringBuffer, &wLen);
       TCPPutString(sktHTTP,StringBuffer);
       curHTTP.callbackPos = 0x00;
   }
   else 
   {
   	   TCPPutROMString(sktHTTP, (ROM BYTE*)"");
   }

}

void HTTPPrint_name1(WORD num)
{
   BYTE  wLen;
   BYTE  code;
   DWORD NAME[MAX_CONTACT_NUM] = {NO1_RELAY_NAME, NO2_RELAY_NAME, NO3_RELAY_NAME, NO4_RELAY_NAME, NO5_RELAY_NAME, NO6_RELAY_NAME, NO7_RELAY_NAME, NO8_RELAY_NAME};

   if (IsSet(RelayNameInEEPROM.Val,num))
   {
       TCPPutROMString(sktHTTP, (ROM BYTE*)" - ");
       XEEReadStr2Buffer(NAME[num], StringBuffer, &wLen);
       TCPPutString(sktHTTP,StringBuffer);
       curHTTP.callbackPos = 0x00;
   }
   else 
   {
   	   TCPPutROMString(sktHTTP, (ROM BYTE*)"");
   }

}

void HTTPPrint_des(WORD num)
{
   BYTE wLen;
   DWORD MSG[MAX_CONTACT_NUM] = {NO1_RELAY_DES, NO2_RELAY_DES, NO3_RELAY_DES, NO4_RELAY_DES, NO5_RELAY_DES, NO6_RELAY_DES, NO7_RELAY_DES, NO8_RELAY_DES};

   if (IsSet(RelayDesInEEPROM.Val,num))
   {
       if(TCPIsPutReady(sktHTTP) < 60)
       {
	        curHTTP.callbackPos = 0x01;  //when curHTTP.callbackPos is non-zero, the function will be called again when more buffer space is available.
	        return;
       }
       XEEReadStr2Buffer(MSG[num], StringBuffer, &wLen);
       TCPPutString(sktHTTP,StringBuffer);
       curHTTP.callbackPos = 0x00;
   }
   else 
   {
   	TCPPutROMString(sktHTTP, (ROM BYTE*)"");
   }

}


BYTE BCDTOBYTE(BYTE bcd)
{
  BYTE temp,result;
  
  temp=bcd>>4 & 0x0f;
  result=temp*10+(bcd &0x0f);
  
  return result;
}


void HTTPPrint_clearlog(void)
{
   memset((void*)&ContactAlarmTimes, 0x00, MAX_CONTACT_NUM * sizeof(WORD));
   Connection.recordtimes = 0x00;
}


void HTTPPrint_mb(void)  //modbus button
{
  if (EnableModBus)
  {
  	TCPPutROMString(sktHTTP, (ROM BYTE*)"checked");
  }   
}


void HTTPPrint_mbport(void)
{
	BYTE Length;
	if (bMODBUSInEPROM)
	{
	  XEEReadStr2Buffer(MODBUS_PORT_ADDR, StringBuffer, &Length);
	  TCPPutString(sktHTTP, StringBuffer);
  }
  else 
  {
  	  TCPPutROMString(sktHTTP, (ROM BYTE*)"502");
  }
}

void HTTPPrint_len(void)
{
	BYTE length;
	length = XEERead1BYTE(MODBUS_LEN_ADDR) + 0x30;
	if (length >= 0x30 && length <= 0x38)
	   TCPPut(sktHTTP, length);
	else 
		 TCPPutROMString(sktHTTP, (ROM BYTE*)"8");
}

void HTTPPrint_base(void)
{
	BYTE Length;  
    if (bMODBUSBaseInEPROM)
	  {
	    XEEReadStr2Buffer(MODBUS_BASE_ADDR, StringBuffer, &Length);
	    TCPPutString(sktHTTP, StringBuffer);
	  }
	  else 
	  {
	  		TCPPutROMString(sktHTTP, (ROM BYTE*)"0");
	  }
}

void HTTPPrint_len1(void)
{
	BYTE length;
	length = XEERead1BYTE(MODBUS_LEN1_ADDR) + 0x30;
	if (length >= 0x30 && length <= 0x38)
	   TCPPut(sktHTTP, length);
	else 
		 TCPPutROMString(sktHTTP, (ROM BYTE*)"8");
}

void HTTPPrint_base1(void)
{
	BYTE Length;  
    if (bMODBUSBase1InEPROM)
	  {
	    XEEReadStr2Buffer(MODBUS_BASE1_ADDR, StringBuffer, &Length);
	    TCPPutString(sktHTTP, StringBuffer);
	  }
	  else 
	  {
	  		TCPPutROMString(sktHTTP, (ROM BYTE*)"0");
	  }
}


//Log Connection record
void HTTPPrint_connect(BYTE row)
{
        int FirstRow, TakeDataRow;
    
        BYTE len = 0;
        BYTE code;
        
        if (Connection.recordtimes > 10ul)
              FirstRow = Connection.recordtimes % 10ul;
        else 
        {
            if (row >= Connection.recordtimes)
            {
            	if(TCPIsPutReady(sktHTTP) < 30u)
	            {
		             curHTTP.callbackPos = 0x01;
		             return;
	            }
	            curHTTP.callbackPos = 0x00;
              TCPPutROMString(sktHTTP, (ROM BYTE*)"&nbsp</td><td>&nbsp</td><td>&nbsp");
              return;
            }
            FirstRow = 0ul;
        }
        
        TakeDataRow = (FirstRow + row) % 10ul;
        len = strlen((char *)Connection.eventtime[TakeDataRow]);
        memcpy(LocalBuffer, Connection.eventtime[TakeDataRow], len);
        memcpy(&LocalBuffer[len], (ROM void*)"</td><td>TCP", 12);
        memcpy(&LocalBuffer[len+12], (ROM void*)"</td><td>", 9);
        code = Connection.state[TakeDataRow];
        if (code == 0u)
             memcpy(&LocalBuffer[len+21], (ROM void*)"Disconnected", 12);
        else 
             memcpy(&LocalBuffer[len+21], (ROM void*)"Connected   ", 12);
        
       LocalBuffer[len + 33] = 0x00;
       if(TCPIsPutReady(sktHTTP) < 40u)
	     {
	     	curHTTP.callbackPos = 0x01;
	     	return;
	     }
	     TCPPutString(sktHTTP, LocalBuffer);
	     curHTTP.callbackPos = 0x00;      
} 

//Receiver web page connection status
void HTTPPrint_IsConnectRecv(void)
{
    BYTE i;
    for (i=0; i<MaxServerConnection; i++)
    { 
    	if (ServerSocket[i].ValidConnection && IsSynEvent2Input)
        {
        	TCPPutROMString(sktHTTP, (ROM BYTE*)"Connected");
        	return;
        }
    }
    TCPPutROMString(sktHTTP, (ROM BYTE*)"Not Connected");
}

//Recevier web page port
void HTTPPrint_uport(void)
{
     uitoa(SocketPort, StringBuffer);
     TCPPutString(sktHTTP, StringBuffer);
}

void HTTPPrint_mport(void)
{
     uitoa(MulticastPort, StringBuffer);
     TCPPutString(sktHTTP, StringBuffer);
}

//Recevier web page ip
void HTTPPrint_mip(void)
{
   HTTPPrintIP(MulticastIP);
}

void HTTPPrint_lip(void)
{
   HTTPPrintIP(Listening_IP);
}

//Recevier web page radio check
void HTTPPrint_ucast(void)
{
     if (!IsMulticast && IsSynEvent2Input)
     {
   	     TCPPutROMString(sktHTTP, (ROM BYTE*)"checked");
     }		
}
//Recevier web page radio check
void HTTPPrint_mcast(void)
{
     if (IsMulticast && IsSynEvent2Input)
     {
   	  TCPPutROMString(sktHTTP, (ROM BYTE*)"checked");
     }		
}


void HTTPPrint_Valid(void)
{
	if (!IsMulticast && MaxServerConnection == 1 && IsSynEvent2Input)
		TCPPutROMString(sktHTTP, (ROM BYTE*)"block");
	else
		TCPPutROMString(sktHTTP, (ROM BYTE*)"none");
}

void HTTPPrint_linkalm(void)
{
     if (IsEnableLinkAlarm)
     {
   	    TCPPutROMString(sktHTTP, (ROM BYTE*)"checked");
     }	
}

void HTTPPrint_retain(void)
{ 
     if (IsRetainRelayState)
     {
   	    TCPPutROMString(sktHTTP, (ROM BYTE*)"checked");
     }
}


void HTTPPrint_vrec(WORD i)
{
   if (ContactAlarmTimes[i])
	   TCPPutROMString(sktHTTP, (ROM BYTE*)"block");
   else
	   TCPPutROMString(sktHTTP, (ROM BYTE*)"none");	
}


void JumpToBootloader(void)
{	
	void (*fptr)(void);
	fptr = (void (*)(void))BOOTLOADER_RESET_ADDRESS;
	fptr();
}	










