/*********************************************************************
 *
 *  Application to Demo SNMP Server
 *  Support for SNMP module in Microchip TCP/IP Stack
 *	 - Implements the SNMP application
 *
 *********************************************************************
 * FileName:        CustomSNMPApp.c
 * Dependencies:    TCP/IP stack
 * Processor:       PIC24F
 * Compiler:        Microchip C30 v3.12 or higher
 
 * Company:         RLH Industries, Inc.
 
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Frank K. Yang    		6/24/2013 9:24AM
 ********************************************************************/
#define __CUSTOMSNMPAPP_C

#include "TCPIPConfig.h"


#include "TCPIP_Stack/TCPIP.h"
#include "Main.h"
#include "application.h"
#include "TCPIP_Stack/SNMP.h"
#include "TCPIP_Stack/SNMPv3.h"

extern BYTE StringBuffer[];
extern void ResetEmail(void);
extern BYTE BCDTOBYTE(BYTE bcd);
extern void ConfigFactoryDefault(void);
extern BOOL CheckIsValidMulticastIP(IP_ADDR addr);
extern void SetTrapCtrDataStructure(void);



/****************************************************************************
  Section:
	Global Variables
  ***************************************************************************/
/****************************************************************************
  Section:
	Global Variables
  ***************************************************************************/
/*This Macro is used to provide maximum try for a failure Trap server address  */
#if !defined(SNMP_TRAP_DISABLED)
#define MAX_TRY_TO_SEND_TRAP (10)
BYTE gSendTrapFlag=FALSE;//global flag to send Trap
BYTE gOIDCorrespondingSnmpMibID=RLH;
BYTE gGenericTrapNotification=ENTERPRISE_SPECIFIC;
BYTE gSpecificTrapNotification=VENDOR_TRAP_DEFAULT; // Vendor specific trap code
#endif 

#ifdef STACK_USE_SNMPV3_SERVER
static BYTE gSnmpv3UserSecurityName[SNMPV3_USER_SECURITY_NAME_LEN_MEM_USE];
#endif

/*
*  Default STACK_USE_SMIV2 is enabled . For Stack V5.31,  STACK_USE_SMIV2 should be disabled.
*/
#define STACK_USE_SMIV2

/* Update the Non record id OID value 
   which is part of CustomSnmpDemo.c file
*/
#define SNMP_MAX_NON_REC_ID_OID  3

/*
* gSnmpNonMibRecInfo[] is the list of static variable Parent OIDs which are not part of MIB.h file. 
* This structure is used to restrict access to static variables of SNMPv3 OIDs from SNMPv2c and SNMPv1 version. 
* With SNMPv3 all the OIDs accessible but when we are using SNMPv2c version , static variables of the SNMPv3 
* cannot be accessible with SNMPversion v2c.
* With V5.31 there was no MODULE-IDENTITY number in the SNMP.mib file. Now onwards we have supported SMIv2 
* standard and SNMP.mib has been updated with respect to SMIV2 standard and it also includes 
* MODULE-IDENTITY ( number 1)after ENTERPRISE-ID.
*/

/*
* This structure has been moved from snmp.c file to here. 
*/
#ifdef STACK_USE_SMIV2
/*
* With SMIv2 standard which includes MODULE-IDENTITY number with the existing OID string.
* For New snmp.mib file with SMIv2 standard
*/
/*
* ENTERPRISEID - 17095(Microchip) as per BER encoding standard 0x81,0x85,0x47
* Need to be modified with respect to customer enterprise ID 
*/

#if !defined(SNMP_TRAP_DISABLED)
/*
#if defined(SNMP_STACK_USE_V2_TRAP) || defined(SNMP_V1_V2_TRAP_WITH_SNMPV3)
//if gSetTrapSendFlag == FALSE then the last varbind variable for 
//multiple varbind variable pdu structure or if there is only varbind variable send.
// if gSetTrapSendFlag == TRUE, then v2 trap pdu is expecting more varbind variable.
BYTE	gSetTrapSendFlag = FALSE;
#endif 
*/
BYTE	gSetTrapSendFlag = FALSE;

/*Initialize trap table with no entries.*/
TRAP_INFO trapInfo = { TRAP_TABLE_SIZE };

static DWORD SNMPGetTimeStamp(void);

BOOL SendNotification_First(BYTE, SNMP_ID var[], SNMP_VAL val[]);//,UINT8 targetIndex); 
BOOL SendNotification_Second(SNMP_ID var[], SNMP_VAL val[]);//,UINT8 targetIndex); 
//BOOL SendNotification(IP_ADDR IP, BYTE *cm, BYTE len, DWORD trap_port, SNMP_ID var, SNMP_VAL val);
//static BOOL SendNotification(void);//,UINT8 targetIndex);

void SNMPV2TrapApp(void);

#if defined(SNMP_V1_V2_TRAP_WITH_SNMPV3)
//UINT8 	gSendTrapSMstate=0;
#endif
#endif


SNMPNONMIBRECDINFO gSnmpNonMibRecInfo[SNMP_MAX_NON_REC_ID_OID] =
{
	#ifdef STACK_USE_SNMPV3_SERVER		
	/* SNMPv3 Static Variable OID string which is not part of mib.h file */
        #endif
	
	{{43,6,1,2,1,1},SNMP_V2C}, /* Max matching Subids of the iso+org (43),dod(6),internet(1),mgmt(2),MIB2(1),system(1) tree*/	
	{{43,6,1,4,1,0x81,0x85,0x47,0x1,1},SNMP_V2C}, 
	/*Max matching Subids of the iso+org (43),dod(6),internet(1),private(4),ENTERPRISE(17095),MODULE-IDENTITY(1),product tree*/			
	
};
/*
 * if snmp.mib file doesnot have MODULE-IDENTITY number then this is the following structure should be used
 */
#else 
/*
* OLD snmp.mib file with SMIv1 standard 
*/

SNMPNONMIBRECDINFO gSnmpNonMibRecInfo[SNMP_MAX_NON_REC_ID_OID] =
{
#ifdef STACK_USE_SNMPV3_SERVER		
	{{43,6,1,4,1,0x81,0x85,0x47,6},SNMP_V3},  /* SNMPv3 PVT test MIB OID is not part of mib.h file */
#endif			
	{{43,6,1,2,1,1},SNMP_V2C}, /* Max matching Subids of the iso+org (43),dod(6),internet(1),mgmt(2),MIB2(1),system(1) tree*/	
	{{43,6,1,4,1,0x81,0x85,0x47,0x1},SNMP_V2C}, 
	/*Max matching Subids of the iso+org (43),dod(6),internet(1),private(4),ENTERPRISE(17095),product tree*/			
	
};

#endif /* STACK_USE_SMIV2 */


/****************************************************************************
  ===========================================================================
  Section:
	SNMP Routines
  ===========================================================================
  ***************************************************************************/

/****************************************************************************
  ===========================================================================
  Section:
	SNMP Routines
  ===========================================================================
  ***************************************************************************/

#if !defined(SNMP_TRAP_DISABLED)
/****************************************************************************
  Function:
 	 BOOL SendNotification(SNMP_ID var, SNMP_VAL val)
 
  Summary:			
	Prepare, validate remote node which will receive trap and send trap pdu.
 	  	  
  Description:		
        This routine prepares the trap notification pdu, sends ARP and get
	remote device MAC address to which notification to sent, sends
	the notification. 
	Notofication state machine is getting updated if there is any ARP resolution failure for 
	a perticular trap destination address.
	
  PreCondition:
	SNMPV2TrapApp() is called.
 	
  parameters:
         var		   - SNMP var ID that is to be used in notification
	 val           - Value of var. Only value of BYTE, WORD or DWORD can be sent.
  Return Values:          
 	 TRUE	-	If notification send is successful.
 	 FALSE	-	If send notification failed.
 	 
  Remarks:
     None.
 *************************************************************************/
BOOL SendNotification_First(BYTE trapid, SNMP_ID var[], SNMP_VAL val[])
{
    IP_ADDR IPAddress;
    BOOL success;
    static enum
	  {
	  	TRAP_HOME_IP1 = 0,
	  	TRAP_UDP_IS_OPENED_IP1,
	  	TRAP_SEND_IP1,
	  	TRAP_HOME_IP2,
	  	TRAP_UDP_IS_OPENED_IP2,
	  	TRAP_SEND_IP2,
	  	TRAP_QUEUE_RESIZE,
	  	TRAP_DONE
	  } TrapState = TRAP_HOME_IP1;
    static DWORD Timer = 0;
	  switch(TrapState)
	  {
            case TRAP_HOME_IP1:
                 SNMPNotifyPrepare(&trapInfo.table[0].IPAddress, trapInfo.table[0].community, trapInfo.table[0].communityLen, INPUTNotify1, gSpecificTrapNotification, SNMPGetTimeStamp());
                 if(SNMPNotifyInfo.socket == INVALID_UDP_SOCKET)
                 {
                    SNMPNotifyInfo.socket = UDPOpenEx(trapInfo.table[0].IPAddress.Val, UDP_OPEN_IP_ADDRESS, AGENT_NOTIFY_PORT,snmp_nms_port);
                    if (SNMPNotifyInfo.socket != INVALID_UDP_SOCKET)
                    	{
                    	      TrapState = TRAP_UDP_IS_OPENED_IP1;
                    	      Timer = TickGet();
                    	}
                 }
                 return FALSE;
               //break;
            case TRAP_UDP_IS_OPENED_IP1:
                 if(UDPIsOpened(SNMPNotifyInfo.socket)!= TRUE)
                   {
                   	   if (TickGet() - Timer > TICK_SECOND*3ul)
                   	   {
                           UDPClose(SNMPNotifyInfo.socket);
                           SNMPNotifyInfo.socket = INVALID_UDP_SOCKET;
                   	   		 TrapState = TRAP_HOME_IP1; 
                   	   }
                       return FALSE;
                   }
                   else 
                   	{
                       TrapState = TRAP_SEND_IP1;
                    }
            case TRAP_SEND_IP1:
                success = SNMPNotify(trapid, var, val, 0);
                	
                if (success)
                {	
                   UDPClose(SNMPNotifyInfo.socket);
                   SNMPNotifyInfo.socket = INVALID_UDP_SOCKET;
                   TrapState = TRAP_HOME_IP2;
                }
                return success;
               break;
               
            case TRAP_HOME_IP2:
                 SNMPNotifyPrepare(&trapInfo.table[1].IPAddress, trapInfo.table[1].community, trapInfo.table[1].communityLen, INPUTNotify1, gSpecificTrapNotification, SNMPGetTimeStamp());
                 if(SNMPNotifyInfo.socket == INVALID_UDP_SOCKET)
                 {
                    SNMPNotifyInfo.socket = UDPOpenEx(trapInfo.table[1].IPAddress.Val, UDP_OPEN_IP_ADDRESS, AGENT_NOTIFY_PORT,snmp_nms_port2);
                    if (SNMPNotifyInfo.socket != INVALID_UDP_SOCKET)
                    	{
                    	      TrapState = TRAP_UDP_IS_OPENED_IP2;
                    	      Timer = TickGet();
                    	}
                 }
                 return FALSE;
               //break;
            case TRAP_UDP_IS_OPENED_IP2:
                 if(UDPIsOpened(SNMPNotifyInfo.socket)!= TRUE)
                   {
                   	   if (TickGet() - Timer > TICK_SECOND*3ul)
                   	   {
                           UDPClose(SNMPNotifyInfo.socket);
                           SNMPNotifyInfo.socket = INVALID_UDP_SOCKET;
                   	   		 TrapState = TRAP_HOME_IP2; 
                   	   }
                       return FALSE;
                   }
                   else 
                   	{
                       TrapState = TRAP_SEND_IP1;
                    }
            case TRAP_SEND_IP2:
                success = SNMPNotify(trapid, var, val, 0);
                	
                if (success)
                {	
                   UDPClose(SNMPNotifyInfo.socket);
                   SNMPNotifyInfo.socket = INVALID_UDP_SOCKET;
                   TrapState = TRAP_QUEUE_RESIZE;
                }
                //return success;
               break;
            case TRAP_QUEUE_RESIZE:
            	   TrapQueue.front++;
	     	         if ( TrapQueue.size != 0)
		             {
		                  TrapQueue.size--;
		             }
	     	   
                 if (TrapQueue.front > TRAP_QUEUE_LENGTH -1)
                       TrapQueue.front = 0;
                       
                 TrapState = TRAP_HOME_IP1;      
               break;   
            
               
            default:
               return FALSE;
               break;
    }

    return FALSE;
}



/**************************************************************************
  Function:
 	void SNMPV2TrapApp(void)
 
  Summary:	
  	Send SNMP V2 notification with multiple varbinds.
 	  	  
  Description:		
	This routine sends a trap v2 pdu with multiple varbind variables
	for the predefined ip addresses with the agent. And as per RFC1905 
	the first two variable bindings in the varbind pdu list of an
   	SNMPv2-Trap-PDU are sysUpTime.0 and snmpTrapOID.0 respectively.
   	To support multiple varbind, user need to call SendNotification()
        for the first varbind variable and SendNotification() will do the 
        arp resolve and adds sysUpTime.0 and snmpTrapOID.0 variable to 
        the pdu. For the second varbind variable onwards user need to 
   	call only SNMPNotify().
	//In this demo , snmpv2 trap includes ANALOG_POT0,PUSH_BUTTON and LED_D5
	//variable bindings and TrapCommunity variable is being used as part of the fourth varbind of
	//the TRAP PDU which is ASCII string format.
	//and this trap can be generated by using Analog portmeter value.
	//and SNMPv2-Trap-PDU will be generated only when pot meter reading exceeds 12.
	
	gSetTrapSendFlag Should be set to TRUE when user is trying to send first 
	variable binding and gSetTrapSendFlag should be set to FALSE before 
        sending the last variable binding.

	* if user is sending only one variable binding then 
	* gSetTrapSendFlag should be set to False.	
        * user can add more variable bindings.
        * For ASCII STR trap , argument VAL contains the pointer address of the string variable.
  PreCondition:
 	Application defined event occurs to send the trap.
 	
  parameters:
         None.
 
  Returns:          
 	 None.
 
  Remarks:
         This routine guides how to build a event generated trap notification.
 *************************************************************************/
void SNMPV2TrapApp(void)
{
	//static BOOL retVal[2]  = {FALSE};
	BOOL retVal[2]  = {FALSE};  
	//static SNMP_VAL SNMPVal;
	
	if(!trapInfo.table[0].Flags.bEnabled)     //disable TRAP
		return;

	gSpecificTrapNotification = 1;                   //expecting 1 should be the specific trap.
	gGenericTrapNotification  = ENTERPRISE_SPECIFIC;
	gSetTrapSendFlag          = FALSE;                //第一个数据，为TRUE
	
	if (TrapQueue.size !=0)
	{
	     //SNMPNotifyInfo[0].trapIDVar = TrapQueue[0].oid[TrapQueue.front][0];
	     retVal[0]  = SendNotification_First(TrapQueue.trapid[TrapQueue.front],TrapQueue.oid[TrapQueue.front], TrapQueue.value[TrapQueue.front]);  
	     //if (retVal[0])
	     //{
	     //	  TrapQueue[0].front++;
	     //	  if ( TrapQueue[0].size != 0)
		   //    {
		   //         TrapQueue[0].size--;
		   //    }
	     //	   
       //    if (TrapQueue[0].front > TRAP_QUEUE_LENGTH -1)
       //          TrapQueue[0].front = 0;
	     //}
  }

	//gSendTrapSMstate = 0;
}
#endif

/*********************************************************************
  Function:
 	 BYTE SNMPValidateCommunity(BYTE* community)
 
  Summary:			
 	 Validates community name for access control. 
 
  Description:		
     This function validates the community name for the mib access to NMS.
 	 The snmp community name received in the request pdu is validated for
 	 read and write community names. The agent gives an access to the mib
 	 variables only if the community matches with the predefined values.
  	 This routine also sets a gloabal flag to send trap if authentication
 	 failure occurs.
  
  PreCondition:
 	 SNMPInit is already called.
 
  parameters:
     community - Pointer to community string as sent by NMS.
 
  Returns:          
 	 This routine returns the community validation result as 
  	 READ_COMMUNITY or WRITE_COMMUNITY or INVALID_COMMUNITY	
 
  Remarks:
     This is a callback function called by module. User application must 
  	 implement this function and verify that community matches with 
 	 predefined value. This validation occurs for each NMS request.
 ********************************************************************/
BYTE SNMPValidateCommunity(BYTE * community)
{
	BYTE i;
	BYTE *ptr;
	
	/*
	If the community name is encrypted in the request from the Manager,
	agent required to decrypt it to match with the community it is
	configured for. The response from the agent should contain encrypted community 
	name using the same encryption algorithm which Manager used while
	making the request.
	*/ 		

	// Validate that community string is a legal size
	if(strlen((char*)community) <= SNMP_COMMUNITY_MAX_LEN)
	{
		// Search to see if this is a write community.  This is done before 
		// searching read communities so that full read/write access is 
		// granted if a read and write community name happen to be the same.
		for(i = 0; i < SNMP_MAX_COMMUNITY_SUPPORT; i++)
		{
			ptr = AppConfig.writeCommunity[i];
			if(ptr == NULL)
				continue;
			if(*ptr == 0x00u)
				continue;
			if(strncmp((char*)community, (char*)ptr, SNMP_COMMUNITY_MAX_LEN) == 0)
				return WRITE_COMMUNITY;
		}
		
		// Did not find in write communities, search read communities
		for(i = 0; i < SNMP_MAX_COMMUNITY_SUPPORT; i++)
		{
			ptr = AppConfig.readCommunity[i];
			if(ptr == NULL)
				continue;
			if(*ptr == 0x00u)
				continue;
			if(strncmp((char*)community, (char*)ptr, SNMP_COMMUNITY_MAX_LEN) == 0)
				return READ_COMMUNITY;
		}
	}
#if !defined(SNMP_TRAP_DISABLED)	
	// Could not find any matching community, set up to send a trap
	gSpecificTrapNotification=VENDOR_TRAP_DEFAULT;
	gGenericTrapNotification=AUTH_FAILURE;
	gSendTrapFlag=TRUE;
#endif		

	return INVALID_COMMUNITY;
	
}

/*********************************************************************
  Function:
  	BOOL SNMPIsValidSetLen(SNMP_ID var, BYTE len,BYTE index)

  Summary: 	
	Validates the set variable data length to data type.
	
  Description:
  	This routine is used to validate the dyanmic variable data length
  	to the variable data type. It is used when SET request is processed.
  	This is a callback function called by module. User application
  	must implement this function.
  	
  PreCondition:
  	ProcessSetVar() is called.
 
  Parameters:  
  	var	-	Variable id whose value is to be set
  	len	-	Length value that is to be validated.
 	index -   instance of a OID
  Return Values:  
  	TRUE  - if given var can be set to given len
    FALSE - if otherwise.
 
  Remarks:
  	This function will be called for only dynamic variables that are
  	defined as ASCII_STRING and OCTET_STRING (i.e. data length greater
  	than 4 bytes)
 ********************************************************************/
BOOL SNMPIsValidSetLen(SNMP_ID var, BYTE len,BYTE index)
{
    switch(var)
    {

        #ifdef STACK_USE_SNMPV3_SERVER			
	      case USMUSER:
	      	if(len <= USER_SECURITY_NAME_LEN)
	      	{
	      		//snmpV3UserDataBase[index].userNameLength = len;
	      		//memset(snmpV3UserDataBase[index].userName,'\0',USER_SECURITY_NAME_LEN);
	      		memset(gSnmpv3UserSecurityName,'\0',USER_SECURITY_NAME_LEN);
	      		return TRUE;
	      	}
	      	break;
	      case AUTHKEY:
	      	if(len <= AUTH_LOCALIZED_PASSWORD_KEY_LEN)
	      	{
	      		memset(snmpV3UserDataBase[0].userAuthPswdLoclizdKey,'\0',AUTH_LOCALIZED_PASSWORD_KEY_LEN);
	      		return TRUE;
	      	}
	      	break;
	      case PRIVKEY:
	      	if(len <= PRIV_LOCALIZED_PASSWORD_KEY_LEN)
	      	{
	      		memset(snmpV3UserDataBase[0].userPrivPswdLoclizdKey,'\0',PRIV_LOCALIZED_PASSWORD_KEY_LEN);
	      		return TRUE;
	      	}
	      	break;
        
        #endif        
        case READCOMM1:
        case READCOMM2:
        case WRITECOMM1:
        case WRITECOMM2:
        case TRAP_COMMUNITY:
        case TRAP_COMMUNITY2:
            if (len<9)
               return TRUE;
            break;
        
        
        
        case MAC:
            if ( len == 17 )
               return TRUE;
            else 
               return FALSE;
       /****
        case CALENDAR:
            if (len ==17)
               return TRUE;
            else 
               return FALSE;
        ***/
        case My_HostName:
        	if (len<=15)
        		return TRUE;
          break;
        case EMAIL_SERVER:
        case EMAIL_USENAME:
            if ( len < 51 && len >= 6) 
               return TRUE;
        break;
        
        case NTP_SERVER:
            if ( len < 41) 
               return TRUE;
        break;
        
        case NO1Comment:
        case NO2Comment:
        case NO3Comment:
        case NO4Comment:
        case NO5Comment:
        case NO6Comment:
        case NO7Comment:
        case NO8Comment:

           if (len < 91)
               return TRUE;
           else 
               return FALSE;
           break;
        case NO1SUB:
        case NO2SUB:
        case NO3SUB:
        case NO4SUB:
        case NO5SUB:
        case NO6SUB:
        case NO7SUB:
        case NO8SUB:
           if (len < 31)
               return TRUE;
           else 
               return FALSE;  
           break;          
        //case EMAIL_PASSWORD:
        //    if ( len < 21 && len >= 3 )
        //       return TRUE;
        //break;
        
        case EMAIL_FROM:
        case EMAIL_TO:
        case EMAIL_CC:
          if ( len < 101 && len >= 6 )
               return TRUE;
        break;
    }  
      return FALSE;
}

/*********************************************************************
  Function:  
 	BOOL SNMPSetVar(SNMP_ID var, SNMP_INDEX index,
                                   BYTE ref, SNMP_VAL val)
 
  Summary:
  	This routine Set the mib variable with the requested value.
 
  Description:
  	This is a callback function called by module for the snmp
  	SET request.User application must modify this function 
 	for the new variables address.

  Precondition:
 	ProcessVariables() is called.
 	
  Parameters:        
    var	-	Variable id whose value is to be set

    ref -   Variable reference used to transfer multi-byte data
            0 if first byte is set otherwise nonzero value to indicate
            corresponding byte being set.
            
    val -   Up to 4 byte data value.
            If var data type is BYTE, variable
               value is in val->byte
            If var data type is WORD, variable
               value is in val->word
            If var data type is DWORD, variable
               value is in val->dword.
            If var data type is IP_ADDRESS, COUNTER32,
               or GAUGE32, value is in val->dword
            If var data type is OCTET_STRING, ASCII_STRING
               value is in val->byte; multi-byte transfer
               will be performed to transfer remaining
               bytes of data.
 
  Return Values:  
  	TRUE	-	if it is OK to set more byte(s).
    FALSE	-	if otherwise.
 
  Remarks: 
  	This function may get called more than once depending on number 
	of bytes in a specific set request for given variable.
	only dynamic read-write variables needs to be handled.
********************************************************************/
BOOL SNMPSetVar(SNMP_ID var, SNMP_INDEX index, BYTE ref, SNMP_VAL val)
{
    static BYTE wLen;

    rtccTime     localTime;
    rtccDate     localDate;
    
    IP_ADDR t_ReceiverIP;
  

    switch(var)
    {
    	
    	case SNMPPORT:
    		 if (val.word > 65535)
       	   	   return FALSE;
    	   if (val.word != snmp_agent_port)
	       {
	         snmp_agent_port = val.word;
	         uitoa(val.word, StringBuffer);
	         XEEWriteStrWithLength(SNMP_PORT_ADDR, StringBuffer);
           XEEWrite1BYTE(SNMP_PORT_SUCCESS,1);
	         if (SNMPAgentSocket != INVALID_UDP_SOCKET)
	         {
	            UDPClose(SNMPAgentSocket);
	            SNMPAgentSocket = UDPOpenEx(0,UDP_OPEN_SERVER,snmp_agent_port,INVALID_UDP_PORT);	
	         }
    	   }
           return TRUE;
           
    	case SNMPV2ENABLE:
    	    if (val.byte > 1) 
                 return FALSE;
            AppConfig.Flags.bEnableSNMPv2 = val.byte;
            SaveAppConfig(&AppConfig);
            //gSnmpv3TrapConfigData[0].messageProcessingModelType = SNMPV2C_MSG_PROCESSING_MODEL;
    	    return TRUE;
    	
    	case READCOMM1:
    		 if ( ref !=  SNMP_END_OF_VAR )
         {
              if (ref == SNMP_START_OF_VAR) 
                 wLen = 0;
              StringBuffer[ref] = val.byte;
              wLen++;
         }
         else 
         {
           StringBuffer[wLen] = 0x00;
           strcpy(AppConfig.readCommunity[0], StringBuffer);
           SaveAppConfig(&AppConfig); 
	       } 
         return TRUE; 
    	
    	case READCOMM2:
    	   if ( ref !=  SNMP_END_OF_VAR )
         {
              if (ref == SNMP_START_OF_VAR) 
                 wLen = 0;
              StringBuffer[ref] = val.byte;
              wLen++;
         }
         else 
         {
           StringBuffer[wLen] = 0x00;
           strcpy(AppConfig.readCommunity[1], StringBuffer);
           SaveAppConfig(&AppConfig); 
	       } 
         return TRUE; 
    	
    	case WRITECOMM1:
    		 if ( ref !=  SNMP_END_OF_VAR )
         {
              if (ref == SNMP_START_OF_VAR) 
                 wLen = 0;
              StringBuffer[ref] = val.byte;
              wLen++;
         }
         else 
         {
           StringBuffer[wLen] = 0x00;
           strcpy(AppConfig.writeCommunity[0], StringBuffer);
           SaveAppConfig(&AppConfig); 
	       } 
         return TRUE; 
    	
    	case WRITECOMM2:
    	   if ( ref !=  SNMP_END_OF_VAR )
         {
              if (ref == SNMP_START_OF_VAR) 
                 wLen = 0;
              StringBuffer[ref] = val.byte;
              wLen++;
         }
         else 
         {
           StringBuffer[wLen] = 0x00;
           strcpy(AppConfig.writeCommunity[1], StringBuffer);
           SaveAppConfig(&AppConfig); 
	       } 
         return TRUE;
    	
    	case SNMPV3ENABLE:
           if (val.byte > 1)// || (val.byte==1 && SMTPClient.UseSecurity==2)) 
                return FALSE;
           AppConfig.Flags.bEnableSNMPv3 = val.byte;
           SaveAppConfig(&AppConfig);
           //#if !defined(SNMP_TRAP_DISABLED)
           //SetTrapCtrDataStructure();
           //#endif
    	    return TRUE;
    	
    	case USMUSER:
    		   if ( ref !=  SNMP_END_OF_VAR )
           {
                if (ref == SNMP_START_OF_VAR) 
                   wLen = 0;
                StringBuffer[ref] = val.byte;
                wLen++;
           }
           else 
           {
             StringBuffer[wLen] = 0x00;
             strcpy(AppConfig.usmUser, StringBuffer);
             memcpy(snmpV3UserDataBase[0].userName,AppConfig.usmUser,strlen(AppConfig.usmUser));
             snmpV3UserDataBase[0].userNameLength=strlen(AppConfig.usmUser);
             SaveAppConfig(&AppConfig); 
             Snmpv3Init();
	         } 
    	     return TRUE;
    	
    	case SNMPV3AUTH:
    	    if (val.byte > 2) 
                 return FALSE;
            AppConfig.bSNMPv3Auth = val.byte;
            snmpV3UserDataBase[0].userHashType = AppConfig.bSNMPv3Auth;
            SaveAppConfig(&AppConfig);
            Snmpv3Init();
    	     return TRUE;
    	
    	case AUTHKEY:
    		   if ( ref !=  SNMP_END_OF_VAR )
           {
                if (ref == SNMP_START_OF_VAR) 
                   wLen = 0;
                StringBuffer[ref] = val.byte;
                wLen++;
           }
           else 
           {
             StringBuffer[wLen] = 0x00;
             strcpy(AppConfig.authKey, StringBuffer);
             memcpy(snmpV3UserDataBase[0].userAuthPswd,AppConfig.authKey,strlen(AppConfig.authKey));
             snmpV3UserDataBase[0].userAuthPswdLen = strlen(AppConfig.authKey);
              SaveAppConfig(&AppConfig);
              Snmpv3Init();
	         } 
    	     return TRUE;
    	
    	case SNMPV3PRIV:
    	    if (val.byte > 1) 
                 return FALSE;
            AppConfig.bSNMPv3Priv = val.byte;
            snmpV3UserDataBase[0].userPrivType = AppConfig.bSNMPv3Priv;
            SaveAppConfig(&AppConfig);
            Snmpv3Init();
    	      return TRUE;
    	
    	case PRIVKEY:
    		   if ( ref !=  SNMP_END_OF_VAR )
           {
                if (ref == SNMP_START_OF_VAR) 
                   wLen = 0;
                StringBuffer[ref] = val.byte;
                wLen++;
           }
           else 
           {
             StringBuffer[wLen] = 0x00;
             strcpy(AppConfig.privKey, StringBuffer);
             memcpy(snmpV3UserDataBase[0].userPrivPswd, AppConfig.privKey, strlen(AppConfig.privKey));
             snmpV3UserDataBase[0].userPrivPswdLen = strlen(AppConfig.privKey);
             SaveAppConfig(&AppConfig);
             Snmpv3Init();
	         } 
    	     return TRUE;
    	    
      #if !defined(SNMP_TRAP_DISABLED)
      case TRAPPORT:
      	   if (val.word > 65535)
       	   	   return FALSE;
           if (val.word != snmp_nms_port)
           {
    	       snmp_nms_port = val.word;
               uitoa(val.word, StringBuffer);
               XEEWriteStrWithLength(TRAP_PORT_ADDR, StringBuffer);
               XEEWrite1BYTE(TRAP_PORT_SUCCESS,1);
           }
           return TRUE;
      case TRAPPORT2:
      	   if (val.word > 65535)
       	   	   return FALSE;
           if (val.word != snmp_nms_port2)
           {
    	         snmp_nms_port2 = val.word;
               uitoa(val.word, StringBuffer);
               XEEWriteStrWithLength(TRAP_PORT2_ADDR, StringBuffer);
               XEEWrite1BYTE(TRAP_PORT2_SUCCESS,1);
           }
           return TRUE;
    	    
      case TRAP_RECEIVER_IP:
           // Make sure that index is within our range.
           trapInfo.table[0].IPAddress.Val = swapl(val.dword);
           XEEWrite1BYTE(TRAP_RECVIP_SUCCESS, 1);
           XEEBeginWrite(TRAP_RECVIP_ADDR);
	         XEEWriteArray((BYTE*)&trapInfo.table[0].IPAddress.Val, sizeof(IP_ADDR));
           return TRUE;
           
      case TRAP_RECEIVER2_IP:
           // Make sure that index is within our range.
           trapInfo.table[1].IPAddress.Val = swapl(val.dword);
           XEEWrite1BYTE(TRAP_RECVIP2_SUCCESS, 1);
           XEEBeginWrite(TRAP_RECVIP2_ADDR);
	         XEEWriteArray((BYTE*)&trapInfo.table[1].IPAddress.Val, sizeof(IP_ADDR));
           return TRUE;

      case TRAP_RECEIVER_ENABLED:
           // Make sure that index is within our range.
           if (val.byte>1)
              return FALSE;
           if (trapInfo.table[0].Flags.bEnabled != val.byte)
           {
               trapInfo.table[0].Flags.bEnabled = val.byte;
               SetTrapCtrDataStructure();
               XEEWrite1BYTE(TRAP_ENABLE_ADDR, val.byte);
               SetTrapCtrDataStructure();
           }
           return TRUE;

      case TRAP_COMMUNITY:
           if ( ref ==  SNMP_END_OF_VAR )
             {
                 trapInfo.table[0].communityLen++;
                 trapInfo.table[0].community[trapInfo.table[0].communityLen] = 0x00;
                 XEEWriteStrWithLength(TRAP_COMMUNITY_ADDR, trapInfo.table[0].community);
                 XEEWrite1BYTE(TRAP_COMMUNITY_SUCCESS,1);
                 return TRUE;
             }
             trapInfo.table[0].community[ref] = val.byte;
             trapInfo.table[0].communityLen = (BYTE)ref;
             return TRUE;
             
      case TRAP_COMMUNITY2:
           if ( ref ==  SNMP_END_OF_VAR )
             {
                 trapInfo.table[1].communityLen++;
                 trapInfo.table[1].community[trapInfo.table[1].communityLen] = 0x00;
                 XEEWriteStrWithLength(TRAP_COMMUNITY2_ADDR, trapInfo.table[1].community);
                 XEEWrite1BYTE(TRAP_COMMUNITY2_SUCCESS,1);
                 return TRUE;
             }
             trapInfo.table[1].community[ref] = val.byte;
             trapInfo.table[1].communityLen = (BYTE)ref;
             return TRUE;             
      #endif  

      #if defined(STACK_USE_DNPV3)    
      case DNP_ENABLE:
         if (val.byte > 1) 
             return FALSE;
         XEEWrite1BYTE(DNPV3_ENABLE_ADDR, val.byte);
         dnpCtr.enable = val.byte;
         if (dnpCtr.enable)
         {
         	  DNPv3_Init();
         }
         if (val.byte==0 && DNPv3ServerSocket.Socket != INVALID_SOCKET)
         {
             // TCPClose(DNPv3ServerSocket.Socket);
             IsResetDNPSocket=TRUE;
         }
         return TRUE;
         
      case DNP_UNSOL:
         if (val.byte > 1) 
             return FALSE;
         XEEWrite1BYTE(DNPV3_UNSOLOCIT_ADDR, val.byte);
         dnpCtr.en_unsol = val.byte;
         return TRUE;
         
      //case DNP_AUTH:
      //     if (val.byte > 1) 
      //             return FALSE;
      //     XEEWrite1BYTE(DNPV3_AUTH_ADDR, val.byte);
      //     dnpCtr.en_secure = val.byte;
      //     return TRUE;
         
      case DNP_SYN:
         if (val.byte > 1) 
                 return FALSE;
         XEEWrite1BYTE(DNPV3_SYNTIME_ADDR, val.byte);
         dnpCtr.en_syntime = val.byte;
         return TRUE;
         
      case DNP_CLA:
         if (val.byte > 1) 
                 return FALSE;
         XEEWrite1BYTE(DNPV3_CLASS60_ADDR, val.byte);
         dnpCtr.en_class60 = val.byte;
         return TRUE;
         
//      case DNP_DO:
//         if (val.byte > 1) 
//                 return FALSE;
//         dnpCtr.domodel = val.byte;
//	       XEEWrite1BYTE(DNPV3_DOMODEL_ADDR, dnpCtr.domodel);
//         return TRUE;
         
      case DNP_SADR:
         if (val.word != dnpCtr.sadr)
         {
    	     dnpCtr.sadr = val.word;
           uitoa(val.word, StringBuffer);
           XEEWrite1BYTE(DNPV3_SADR_SUCCESS, 0x01);
	         XEEWriteStrWithLength(DNPV3_SADR_ADDR, StringBuffer);
         }
         return TRUE;
         
      case DNP_DADR:
         if (val.word != dnpCtr.dadr)
         {
    	     dnpCtr.dadr = val.word;
           uitoa(val.word, StringBuffer);
           XEEWrite1BYTE(DNPV3_DADR_SUCCESS, 0x01);
	         XEEWriteStrWithLength(DNPV3_DADR_ADDR, StringBuffer);
         }
         return TRUE;
         
      case DNP_PORT:
      	 if (val.word > 65535)
       	   	   return FALSE;
         if (val.word != dnpCtr.port)
         {
    	       dnpCtr.port = val.word;
             uitoa(val.word, StringBuffer);
             XEEWriteStrWithLength(DNPV3_PORT_ADDR, StringBuffer);
             XEEWrite1BYTE(DNPV3_PORT_SUCCESS, 0x01);
             DNPv3ServerSocket.IsBuildConnection = TRUE;
         }
         return TRUE;
     
      case DNP_TO:
         if (val.word != dnpCtr.timeout)
           {
    	       dnpCtr.timeout = val.word;
               uitoa(val.word, StringBuffer);
               XEEWriteStrWithLength(DNPV3_TIMEOUT_ADDR, StringBuffer);
               XEEWrite1BYTE(DNPV3_TIMEOUT_SUCCESS, 0x01);
           }
         return TRUE;    
      //case DNP_IP:
      //    if (swapl(val.dword) != dnpCtr.host_ip.Val)
      //    {
      //       dnpCtr.host_ip.Val = swapl(val.dword);
      //       XEEWrite1BYTE(DNPV3_IP_SUCCESS, 0x01);
      //	   XEEBeginWrite(DNPV3_IP_ADDR);
      //	   XEEWriteArray((BYTE*)&dnpCtr.host_ip.Val, sizeof(IP_ADDR));
      //    }
      //    return TRUE;
      #endif 
 	
      case NO1ISEMAIL:
        if (val.byte > 1) 
             return FALSE;
        ContactCtr_IsEmail.bits.vContact1 = val.byte;
        XEEWrite1BYTE(CONTACT_CFG_ISEMAIL, val.byte);
        return TRUE;   
        
      case NO2ISEMAIL:
        if (val.byte > 1) 
             return FALSE;
        ContactCtr_IsEmail.bits.vContact2 = val.byte;
        XEEWrite1BYTE(CONTACT_CFG_ISEMAIL + 1ul, val.byte);
        return TRUE;
       
      case NO3ISEMAIL:
        if (val.byte > 1) 
           return FALSE;
        ContactCtr_IsEmail.bits.vContact3 = val.byte;
        XEEWrite1BYTE(CONTACT_CFG_ISEMAIL + 2ul, val.byte);
        return TRUE;
       
      case NO4ISEMAIL:
        if (val.byte > 1) 
           return FALSE;
        ContactCtr_IsEmail.bits.vContact4 = val.byte;
        XEEWrite1BYTE(CONTACT_CFG_ISEMAIL + 3ul, val.byte);
        return TRUE; 

      case NO5ISEMAIL:
        if (val.byte > 1) 
           return FALSE;
        ContactCtr_IsEmail.bits.vContact5 = val.byte;
        XEEWrite1BYTE(CONTACT_CFG_ISEMAIL + 4ul, val.byte);
        return TRUE;

      case NO6ISEMAIL:
        if (val.byte > 1) 
           return FALSE;
        ContactCtr_IsEmail.bits.vContact6 = val.byte;
        XEEWrite1BYTE(CONTACT_CFG_ISEMAIL + 5ul, val.byte);
        return TRUE;

      case NO7ISEMAIL:
        if (val.byte > 1) 
           return FALSE;
        ContactCtr_IsEmail.bits.vContact7 = val.byte;
        XEEWrite1BYTE(CONTACT_CFG_ISEMAIL + 6ul, val.byte);
        return TRUE;   

      case NO8ISEMAIL:
        if (val.byte > 1) 
           return FALSE;
        ContactCtr_IsEmail.bits.vContact8 = val.byte;
        XEEWrite1BYTE(CONTACT_CFG_ISEMAIL + 7ul, val.byte);
        return TRUE;
  
      case NO1SUB:
        if ( ref !=  SNMP_END_OF_VAR )
        {
             if (ref == SNMP_START_OF_VAR) 
                wLen = 0;
             StringBuffer[ref] = val.byte;
             wLen++;
        }
        else 
        {
          StringBuffer[wLen] = 0x00;
          XEEWriteStrWithLength(NO1_SUBJECT_MSG, StringBuffer);
          SetBit(&SubjectInEEPROM.Val, 0);
	        XEEWrite1BYTE(SUBJECT_SUCCESS, 0x01);
  	      strcpy(TrapBuffer_First[0],StringBuffer);
          strcpy(TrapBuffer_Second[0],StringBuffer);
        }
        return TRUE;
                         
      case NO2SUB:
        if ( ref !=  SNMP_END_OF_VAR )
        {
             if (ref == SNMP_START_OF_VAR) 
                wLen = 0;
             StringBuffer[ref] = val.byte;
             wLen++;
        }
        else 
        {
          StringBuffer[wLen] = 0x00;
          XEEWriteStrWithLength(NO2_SUBJECT_MSG, StringBuffer);
          SetBit(&SubjectInEEPROM.Val, 1);
	        XEEWrite1BYTE(SUBJECT_SUCCESS + 1, 0x01);
	        strcpy(TrapBuffer_First[1],StringBuffer);
          strcpy(TrapBuffer_Second[1],StringBuffer);
        }
        return TRUE;

      case NO3SUB:
        if ( ref !=  SNMP_END_OF_VAR )
        {
             if (ref == SNMP_START_OF_VAR) 
                wLen = 0;
             StringBuffer[ref] = val.byte;
             wLen++;
        }
        else 
        {
          StringBuffer[wLen] = 0x00;
          XEEWriteStrWithLength(NO3_SUBJECT_MSG, StringBuffer);
          SetBit(&SubjectInEEPROM.Val, 2);
	        XEEWrite1BYTE(SUBJECT_SUCCESS + 2, 0x01);
	        strcpy(TrapBuffer_First[2],StringBuffer);
          strcpy(TrapBuffer_Second[2],StringBuffer);
        }
        return TRUE;

      case NO4SUB:
        if ( ref !=  SNMP_END_OF_VAR )
        {
             if (ref == SNMP_START_OF_VAR) 
                wLen = 0;
             StringBuffer[ref] = val.byte;
             wLen++;
        }
        else 
        {
          StringBuffer[wLen] = 0x00;
          XEEWriteStrWithLength(NO4_SUBJECT_MSG, StringBuffer);
          SetBit(&SubjectInEEPROM.Val, 3);
	        XEEWrite1BYTE(SUBJECT_SUCCESS + 3, 0x01);
	        strcpy(TrapBuffer_First[3],StringBuffer);
          strcpy(TrapBuffer_Second[3],StringBuffer);
        }
        return TRUE;

      case NO5SUB:
        if ( ref !=  SNMP_END_OF_VAR )
        {
             if (ref == SNMP_START_OF_VAR) 
                wLen = 0;
             StringBuffer[ref] = val.byte;
             wLen++;
        }
        else 
        {
          StringBuffer[wLen] = 0x00;
          XEEWriteStrWithLength(NO5_SUBJECT_MSG, StringBuffer);
          SetBit(&SubjectInEEPROM.Val, 4);
	        XEEWrite1BYTE(SUBJECT_SUCCESS + 4, 0x01);
	        strcpy(TrapBuffer_First[4],StringBuffer);
          strcpy(TrapBuffer_Second[4],StringBuffer);
        }
        return TRUE;   
        
      case NO6SUB:
        if ( ref !=  SNMP_END_OF_VAR )
        {
             if (ref == SNMP_START_OF_VAR) 
                wLen = 0;
             StringBuffer[ref] = val.byte;
             wLen++;
        }
        else 
        {
          StringBuffer[wLen] = 0x00;
          XEEWriteStrWithLength(NO6_SUBJECT_MSG, StringBuffer);
          SetBit(&SubjectInEEPROM.Val, 5);
	        XEEWrite1BYTE(SUBJECT_SUCCESS + 5, 0x01);
	        strcpy(TrapBuffer_First[5],StringBuffer);
          strcpy(TrapBuffer_Second[5],StringBuffer);
        }
        return TRUE;
 
      case NO7SUB:
        if ( ref !=  SNMP_END_OF_VAR )
        {
             if (ref == SNMP_START_OF_VAR) 
                wLen = 0;
             StringBuffer[ref] = val.byte;
             wLen++;
        }
        else 
        {
          StringBuffer[wLen] = 0x00;
          XEEWriteStrWithLength(NO7_SUBJECT_MSG, StringBuffer);
          SetBit(&SubjectInEEPROM.Val, 6);
	        XEEWrite1BYTE(SUBJECT_SUCCESS + 6, 0x01);
	        strcpy(TrapBuffer_First[6],StringBuffer);
          strcpy(TrapBuffer_Second[6],StringBuffer);
        }
        return TRUE; 

      case NO8SUB:
        if ( ref !=  SNMP_END_OF_VAR )
        {
             if (ref == SNMP_START_OF_VAR) 
                wLen = 0;
             StringBuffer[ref] = val.byte;
             wLen++;
        }
        else 
        {
          StringBuffer[wLen] = 0x00;
          XEEWriteStrWithLength(NO8_SUBJECT_MSG, StringBuffer);
          SetBit(&SubjectInEEPROM.Val, 7);
	        XEEWrite1BYTE(SUBJECT_SUCCESS + 7, 0x01);
	        strcpy(TrapBuffer_First[7],StringBuffer);
          strcpy(TrapBuffer_Second[7],StringBuffer);
        }
        return TRUE;
    
        
      case NO1REV:
       if (val.byte > 1) 
           return FALSE;
        ReverseInEEPROM.bits.vRev1 = val.byte;
        XEEWrite1BYTE(CONTACT_CFG_REV, val.byte);
        return TRUE;
      case NO2REV:
        if (val.byte > 1) 
           return FALSE;
        ReverseInEEPROM.bits.vRev2 = val.byte;
        XEEWrite1BYTE(CONTACT_CFG_REV + 1ul, val.byte);
        return TRUE;
      case NO3REV:
        if (val.byte > 1) 
           return FALSE;
        ReverseInEEPROM.bits.vRev3 = val.byte;
        XEEWrite1BYTE(CONTACT_CFG_REV + 2ul, val.byte);
        return TRUE;
      case NO4REV:
        if (val.byte > 1) 
           return FALSE;
        ReverseInEEPROM.bits.vRev4 = val.byte;
        XEEWrite1BYTE(CONTACT_CFG_REV + 3ul, val.byte);
        return TRUE;
       
      case NO5REV:
        if (val.byte > 1) 
           return FALSE;
        ReverseInEEPROM.bits.vRev5 = val.byte;
        XEEWrite1BYTE(CONTACT_CFG_REV + 4ul, val.byte);
        return TRUE;
      case NO6REV:
        if (val.byte > 1) 
           return FALSE;
        ReverseInEEPROM.bits.vRev6 = val.byte;
        XEEWrite1BYTE(CONTACT_CFG_REV + 5ul, val.byte);
        return TRUE;
      case NO7REV:
        if (val.byte > 1) 
           return FALSE;
        ReverseInEEPROM.bits.vRev7 = val.byte;
        XEEWrite1BYTE(CONTACT_CFG_REV + 6ul, val.byte);
        return TRUE;
      case NO8REV:     
        if (val.byte > 1) 
           return FALSE;
        ReverseInEEPROM.bits.vRev8 = val.byte;
        XEEWrite1BYTE(CONTACT_CFG_REV + 7ul, val.byte);
        return TRUE;   

                                 
      case NO1Comment:
        if ( ref !=  SNMP_END_OF_VAR )
        {
             if (ref == SNMP_START_OF_VAR) 
                wLen = 0;
             StringBuffer[ref] = val.byte;
             wLen++;
        }
        else 
        {
          StringBuffer[wLen] = 0x00;
          XEEWriteStrWithLength(NO1_CONTACT_CFG_MSG, StringBuffer);
          SetBit(&ContactMsgInEEPROM.Val, 0);
	        XEEWrite1BYTE(CONTACT_CFG_MSG_SUCCESS, 0x01);
        }    
       return TRUE;
       
      case NO2Comment:
        if ( ref !=  SNMP_END_OF_VAR )
        {
             if (ref == SNMP_START_OF_VAR) 
                wLen = 0;
             StringBuffer[ref] = val.byte;
             wLen++;
        }
        else 
        {
          StringBuffer[wLen] = 0x00;
          XEEWriteStrWithLength(NO2_CONTACT_CFG_MSG, StringBuffer);
          SetBit(&ContactMsgInEEPROM.Val, 1);
	        XEEWrite1BYTE(CONTACT_CFG_MSG_SUCCESS + 1, 0x01);   
	      } 
        return TRUE;
       
      case NO3Comment:
        if ( ref !=  SNMP_END_OF_VAR )
        {
             if (ref == SNMP_START_OF_VAR) 
                wLen = 0;
             StringBuffer[ref] = val.byte;
             wLen++;
        }
        else 
        {
          StringBuffer[wLen] = 0x00;
          XEEWriteStrWithLength(NO3_CONTACT_CFG_MSG, StringBuffer);
          SetBit(&ContactMsgInEEPROM.Val, 2);
	        XEEWrite1BYTE(CONTACT_CFG_MSG_SUCCESS + 2, 0x01);   
	      } 
        return TRUE;
       
      case NO4Comment:
        if ( ref !=  SNMP_END_OF_VAR )
        {
             if (ref == SNMP_START_OF_VAR) 
                wLen = 0;
             StringBuffer[ref] = val.byte;
             wLen++;
        }
        else 
        {
          StringBuffer[wLen] = 0x00;
          XEEWriteStrWithLength(NO4_CONTACT_CFG_MSG, StringBuffer);
          SetBit(&ContactMsgInEEPROM.Val, 3);
	        XEEWrite1BYTE(CONTACT_CFG_MSG_SUCCESS + 3, 0x01);   
	      } 
        return TRUE; 

      case NO5Comment:
           if ( ref !=  SNMP_END_OF_VAR )
           {
                if (ref == SNMP_START_OF_VAR) 
                   wLen = 0;
                StringBuffer[ref] = val.byte;
                wLen++;
           }
           else 
           {
             StringBuffer[wLen] = 0x00;
             XEEWriteStrWithLength(NO5_CONTACT_CFG_MSG, StringBuffer);
             SetBit(&ContactMsgInEEPROM.Val, 4);
	           XEEWrite1BYTE(CONTACT_CFG_MSG_SUCCESS + 4, 0x01);   
	         } 
          return TRUE;
     
      case NO6Comment:
           if ( ref !=  SNMP_END_OF_VAR )
           {
                if (ref == SNMP_START_OF_VAR) 
                   wLen = 0;
                StringBuffer[ref] = val.byte;
                wLen++;
           }
           else 
           {
             StringBuffer[wLen] = 0x00;
             XEEWriteStrWithLength(NO6_CONTACT_CFG_MSG, StringBuffer);
             SetBit(&ContactMsgInEEPROM.Val, 5);
	           XEEWrite1BYTE(CONTACT_CFG_MSG_SUCCESS + 5, 0x01);   
	         } 
          return TRUE;
     
      case NO7Comment:
           if ( ref !=  SNMP_END_OF_VAR )
           {
                if (ref == SNMP_START_OF_VAR) 
                   wLen = 0;
                StringBuffer[ref] = val.byte;
                wLen++;
           }
           else 
           {
             StringBuffer[wLen] = 0x00;
             XEEWriteStrWithLength(NO7_CONTACT_CFG_MSG, StringBuffer);
             SetBit(&ContactMsgInEEPROM.Val, 6);
	           XEEWrite1BYTE(CONTACT_CFG_MSG_SUCCESS + 6, 0x01);   
	         } 
          return TRUE;
     
      case NO8Comment:
           if ( ref !=  SNMP_END_OF_VAR )
           {
                if (ref == SNMP_START_OF_VAR) 
                   wLen = 0;
                StringBuffer[ref] = val.byte;
                wLen++;
           }
           else 
           {
             StringBuffer[wLen] = 0x00;
             XEEWriteStrWithLength(NO8_CONTACT_CFG_MSG, StringBuffer);
             SetBit(&ContactMsgInEEPROM.Val, 7);
	           XEEWrite1BYTE(CONTACT_CFG_MSG_SUCCESS + 7, 0x01);   
	         } 
          return TRUE;                    
     
       case My_HostName:
            if ( ref !=  SNMP_END_OF_VAR )
            {
              if (ref == SNMP_START_OF_VAR) 
                 wLen = 0;
              StringBuffer[ref] = val.byte;
              wLen++;
            }
            else 
            {
              StringBuffer[wLen] = 0;
              FormatNetBIOSName(StringBuffer);
              strcpy((void*)AppConfig.NetBIOSName, (void*)StringBuffer);
              SaveAppConfig(&AppConfig);
            }
            return TRUE;
     
       case EnableDHCP:
           if (val.byte > 1) 
              return FALSE;
           AppConfig.Flags.bIsDHCPEnabled = val.byte;
           SaveAppConfig(&AppConfig);
           return TRUE;
       
       case My_IP_Address:
           AppConfig.MyIPAddr.Val = swapl(val.dword);
           SaveAppConfig(&AppConfig);
           return TRUE;
     
       case My_Gateway:
           AppConfig.MyGateway.Val = swapl(val.dword);
           SaveAppConfig(&AppConfig);
           return TRUE;  
           
       case Subnet_Mask:
           AppConfig.MyMask.Val = swapl(val.dword);
           SaveAppConfig(&AppConfig);
           return TRUE;  
           
       case Primary_DNS:
           AppConfig.PrimaryDNSServer.Val = swapl(val.dword);
           SaveAppConfig(&AppConfig);
           return TRUE; 
           
       case Secondary_DNS:
           AppConfig.SecondaryDNSServer.Val = swapl(val.dword);
           SaveAppConfig(&AppConfig);
           return TRUE; 
           
       case EMAIL_SERVER:
          if ( ref !=  SNMP_END_OF_VAR )
             {
                  if (ref == SNMP_START_OF_VAR) 
                     wLen = 0;
                  EmailServer[ref] = val.byte;
                  wLen++;
             }
             else 
             {
                  EmailServer[wLen] = 0x00;
                  XEEWriteStrWithLength(EMAIL_SERVER_ADDR, EmailServer);
                  XEEWrite1BYTE(EMAIL_EPROM_SUCCESS, 0x01); // 01- success
                  bSMTPWriteEPROMSuccess.bits.vServer = TRUE;
                  IsEmailServerChanged = TRUE;
                  ResetEmail();
               //}
             }
             return TRUE;
           
       case EMAIL_SMTP_PORT:
       	   if (val.word > 65535)
       	   	   return FALSE;
           SMTPClient.ServerPort = val.word;
           uitoa(SMTPClient.ServerPort, StringBuffer);
           XEEWriteStrWithLength(EMAIL_PORT_ADDR, StringBuffer);
           XEEWrite1BYTE(EMAIL_EPROM_SUCCESS + 1ul, 0x01); // 01- success
           bSMTPWriteEPROMSuccess.bits.vPort = TRUE;
          return TRUE;
           
       case EMAIL_ENABLESSL:
           if (val.byte > 2) 
              return FALSE;
	         if (SMTPClient.UseSecurity != val.byte)
	         {
	             //if (AppConfig.Flags.bEnableSNMPv3 && val.byte==2)
	             //  	   return FALSE;
	             ResetEmail();
	             SMTPClient.UseSecurity = val.byte;
               XEEWrite1BYTE(EMAIL_SSL_ADDR, val.byte);
	         }
           return TRUE;
           
       case EMAIL_USENAME:
           if ( ref !=  SNMP_END_OF_VAR )
           {
                if (ref == SNMP_START_OF_VAR) 
                   wLen = 0;
                EmailUsername[ref] = val.byte;
                wLen++;
           }
           else 
           {
             EmailUsername[wLen] = 0x00;
             XEEWriteStrWithLength(EMAIL_USERNAME_ADDR, EmailUsername);
             XEEWrite1BYTE(EMAIL_EPROM_SUCCESS + 2ul, 0x01); // 01- success
             bSMTPWriteEPROMSuccess.bits.vUsername = TRUE;          
           }
           return TRUE;
           
       //case EMAIL_PASSWORD:
       //    if ( ref !=  SNMP_END_OF_VAR )
       //    {
       //         if (ref == SNMP_START_OF_VAR) 
       //            wLen = 0;
       //         EmailPassword[ref] = val.byte;
       //         wLen++;
       //    }
       //    else 
       //    {
       //      EmailPassword[wLen] = 0x00;
       //      XEEWriteStrWithLength(EMAIL_PASSWORD_ADDR, EmailPassword);
       //      XEEWrite1BYTE(EMAIL_EPROM_SUCCESS + 3ul, 0x01); // 01- success
       //      bSMTPWriteEPROMSuccess.bits.vPassword = TRUE;          
       //    }    
       //    return TRUE;
           
       case EMAIL_FROM:
           if ( ref !=  SNMP_END_OF_VAR )
           {
                if (ref == SNMP_START_OF_VAR) 
                   wLen = 0;
                EmailFrom[ref] = val.byte;
                wLen++;
           }
           else 
           {
             EmailFrom[wLen] = 0x00;
             XEEWriteStrWithLength(EMAIL_FROM_ADDR, EmailFrom);
             XEEWrite1BYTE(EMAIL_EPROM_SUCCESS + 4ul, 0x01); // 01- success
             bSMTPWriteEPROMSuccess.bits.vFrom = TRUE;          
           } 
           return TRUE;
           
       case EMAIL_TO:
           if ( ref !=  SNMP_END_OF_VAR )
           {
                if (ref == SNMP_START_OF_VAR) 
                   wLen = 0;
                EmailSendTo[ref] = val.byte;
                wLen++;
           }
           else 
           {
             EmailSendTo[wLen] = 0x00;
             XEEWriteStrWithLength(EMAIL_TO_ADDR, EmailSendTo);
             XEEWrite1BYTE(EMAIL_EPROM_SUCCESS + 5ul, 0x01); // 01- success
             bSMTPWriteEPROMSuccess.bits.vTo = TRUE;          
           }
           return TRUE;
           
       case EMAIL_CC:
           if ( ref !=  SNMP_END_OF_VAR )
           {
                if (ref == SNMP_START_OF_VAR) 
                   wLen = 0;
                EmailSendCc[ref] = val.byte;
                wLen++;
           }
           else 
           {
             EmailSendCc[wLen] = 0x00;
             XEEWriteStrWithLength(EMAIL_CC_ADDR, EmailSendCc);
             XEEWrite1BYTE(EMAIL_EPROM_SUCCESS + 6ul, 0x01); // 01- success
             bSMTPWriteEPROMSuccess.bits.vCC = TRUE;          
           }
           return TRUE; 
           
       case EMAIL_EnableTEST:
          if (val.byte > 1) 
              return FALSE;
          if (val.byte == 0x01)
          {
            XEEWrite1BYTE(EMAIL_TEST_ADDR, 0x01);
	          AddEmail2Queue(EMAIL_TEST, 0, 0);
          }
          else 
            XEEWrite1BYTE(EMAIL_TEST_ADDR, 0x00);
          return TRUE; 
          
      case SYNEVENT:
          if (val.byte > 1)
             return FALSE;
          if (val.byte != IsSynEvent2Output)
	        {
	        	 IsSynEvent2Output = val.byte;
	        	 XEEWrite1BYTE(SYN_EVENT_ADDR, val.byte);
	        }
          return TRUE;
          
      case MULTICAST:
          if (val.byte > 1 || !IsSynEvent2Output)
             return FALSE;
          if (val.byte == MULTICAST_NETWORKING && !IsMulticast)
	        {
	        	ResetBerkeleySocket();
	        }
	        else if (val.byte == TCP_NETWORKING && IsMulticast)
	        {
	        	ClearRxHashTableEntry();
	        	IGMPLeaveGroup();
	        }   
               IsMulticast = val.byte;
          XEEWrite1BYTE(MULTICAST_ADDR, IsMulticast);
          PreNetworking = IsMulticast;
          return TRUE;
           
      case UniPort1:
          if (val.word > 65535 || !IsSynEvent2Output)
              return FALSE;
          if (val.word != SocketPort)
           {
             SocketPort = val.word;
             uitoa(SocketPort, StringBuffer);
             XEEWriteStrWithLength(SOCKET_PORT_ADDR, StringBuffer);
             XEEWrite1BYTE(SOCK_PORT_SUCCESS, 0x01); // 01- success
             MasterSocket.IsBuildConnection = TRUE;
           }
           return TRUE;
           
      case Uni_IP1:
         if (!IsSynEvent2Output)
            return FALSE;
         if (swapl(val.dword) != ReceiverIP.Val)
           {
              ReceiverIP.Val = swapl(val.dword);
              XEEBeginWrite(RECEIVER_IP_ADDR);
	            XEEWriteArray((BYTE*)&ReceiverIP, sizeof(IP_ADDR));
	            MasterSocket.IsBuildConnection = TRUE;
           }
           return TRUE;
           
      case ENABLE_ALL:
          if (val.byte > 1 || !IsSynEvent2Output || IsMulticast)
             return FALSE;
          if (val.byte == 1)
              EnableInput.Val = 0xff;
          else 
              EnableInput.Val = 0x0;
          XEEWrite1BYTE(ENABLE_INPUT_CHECK_ADDR , EnableInput.Val);
          return TRUE;
      
      case ENABLE_IN1:
          if (val.byte > 1 || !IsSynEvent2Output || IsMulticast)
             return FALSE;
          if (val.byte == 1)
               EnableInput.bits.vInput1 = 1;
          else 
               EnableInput.bits.vInput1 = 0;
          XEEWrite1BYTE(ENABLE_INPUT_CHECK_ADDR , EnableInput.Val);
          return TRUE;   
      
      case ENABLE_IN2:
          if (val.byte > 1 || !IsSynEvent2Output || IsMulticast)
             return FALSE;
          if (val.byte == 1)
               EnableInput.bits.vInput2 = 1;
          else 
               EnableInput.bits.vInput2 = 0;
          XEEWrite1BYTE(ENABLE_INPUT_CHECK_ADDR , EnableInput.Val);
          return TRUE;    
      
      case ENABLE_IN3:
          if (val.byte > 1 || !IsSynEvent2Output || IsMulticast)
             return FALSE;
          if (val.byte == 1)
               EnableInput.bits.vInput3 = 1;
          else 
               EnableInput.bits.vInput3 = 0;
          XEEWrite1BYTE(ENABLE_INPUT_CHECK_ADDR , EnableInput.Val);
          return TRUE;    
      
      case ENABLE_IN4:
          if (val.byte > 1 || !IsSynEvent2Output || IsMulticast)
             return FALSE;
          if (val.byte == 1)
              EnableInput.bits.vInput4 = 1;
          else 
              EnableInput.bits.vInput4 = 0;
          XEEWrite1BYTE(ENABLE_INPUT_CHECK_ADDR , EnableInput.Val);
          return TRUE;    
     
      case ENABLE_IN5:
          if (val.byte > 1 || !IsSynEvent2Output || IsMulticast)
             return FALSE;
          if (val.byte == 1)
              EnableInput.bits.vInput5 = 1;
          else 
              EnableInput.bits.vInput5 = 0;
          XEEWrite1BYTE(ENABLE_INPUT_CHECK_ADDR , EnableInput.Val);
          return TRUE;    
      
      case ENABLE_IN6:
          if (val.byte > 1 || !IsSynEvent2Output || IsMulticast)
             return FALSE;
          if (val.byte == 1)
               EnableInput.bits.vInput6 = 1;
          else 
               EnableInput.bits.vInput6 = 0;
          XEEWrite1BYTE(ENABLE_INPUT_CHECK_ADDR , EnableInput.Val);
          return TRUE;    
      
      case ENABLE_IN7:
          if (val.byte > 1 || !IsSynEvent2Output || IsMulticast)
             return FALSE;
          if (val.byte == 1)
               EnableInput.bits.vInput7 = 1;
          else 
               EnableInput.bits.vInput7 = 0;
          XEEWrite1BYTE(ENABLE_INPUT_CHECK_ADDR , EnableInput.Val);
          return TRUE;    
      
      case ENABLE_IN8: 
          if (val.byte > 1 || !IsSynEvent2Output || IsMulticast)
             return FALSE;
          if (val.byte == 1)
               EnableInput.bits.vInput8 = 1;
          else 
               EnableInput.bits.vInput8 = 0;
          XEEWrite1BYTE(ENABLE_INPUT_CHECK_ADDR , EnableInput.Val);
          return TRUE;           
     
      case Multi_IP:
          if (!IsSynEvent2Output)
            return FALSE;
          if (swapl(val.dword) != MulticastIP.Val)
           {
              t_ReceiverIP.Val = swapl(val.dword);
              
              if (!CheckIsValidMulticastIP(t_ReceiverIP))
                 return FALSE;
              if (IsMulticast)   
              {
                IGMPLeaveGroup();
	              IGMPJoinGroup(DELAY_JOIN_REPORT);
	              LeaveMulticastIP.Val = MulticastIP.Val;
	            }
              MulticastIP.Val = t_ReceiverIP. Val;
              
              XEEBeginWrite(RECEIVER_IP_ADDR + 4ul);
	            XEEWriteArray((BYTE*)&MulticastIP, sizeof(IP_ADDR));
	            MulticastSocket.IsBuildConnection = TRUE;
           }
           return TRUE;
     
       case MultiPort:
           if (!IsSynEvent2Output)
              return FALSE;
           if (val.word > 65535)
              return FALSE;
           if (val.word != MulticastPort)
           {
             MulticastPort = val.word;
             uitoa(MulticastPort, StringBuffer);
             XEEWriteStrWithLength(SOCKET_MPORT_ADDR, StringBuffer);
             XEEWrite1BYTE(SOCK_PORT_SUCCESS + 1, 0x01); // 01- success
             MulticastSocket.IsBuildConnection = TRUE;
           }
           return TRUE;   
           
      case ENABLE_LINKALARM:
          if (val.byte > 1 || !IsSynEvent2Output)
             return FALSE;
          if (val.byte == 1)
              IsEnableLinkAlarm  = 1;
          else 
              IsEnableLinkAlarm  =  0;
          XEEWrite1BYTE(ENABLE_LINKALARM_ADDR , IsEnableLinkAlarm);
          return TRUE;         
           
      case NTP_SERVER:
           if ( ref !=  SNMP_END_OF_VAR )
           {
                if (ref == SNMP_START_OF_VAR) 
                   wLen = 0;
                NTP_Server[ref] = val.byte;
                wLen++;
           }
           else 
           {
             NTP_Server[wLen] = 0x00;
             XEEWriteStrWithLength(NTP_SERVER_ADDR, NTP_Server);
             XEEWrite1BYTE(NTP_IN_EPROM, 0x01); // 01- success
             bNTPInEPROM[0] = TRUE;
           }
           return TRUE;
           
       case NTP_PORT:
       	   if (val.word > 65535)
       	   	   return FALSE;
           NTP_Port = val.word;
           uitoa(NTP_Port, StringBuffer);
           XEEWriteStrWithLength(NTP_PORT_ADDR, StringBuffer);
           XEEWrite1BYTE(NTP_IN_EPROM +1, 0x01); // 01- success
           bNTPInEPROM[1] = TRUE;
          return TRUE;            
       
       case SYNC:
          if (val.byte > 1) 
             return FALSE;
          if (val.byte == 1)
          {
             IsSync = 1;
             IsSubmitbyUser = TRUE;
          }
          else 
             IsSync = 0;
          XEEWrite1BYTE(TIMESYNC_ADDR, IsSync);
          return TRUE;
       
       case DAYLIGHT:
          if (val.byte > 1 || !IsSync) 
             return FALSE;
          if (val.byte == 1) 
             IsDSTAdjust = 1;
          else 
             IsDSTAdjust = 0;
          IsSubmitbyUser = TRUE;
          XEEWrite1BYTE(DSTADJUST_ADDR, IsDSTAdjust);
          return TRUE; 
          
       case TIMEZONE:
           if (val.byte > 30)
               return FALSE;
           TimeZone = val.byte;
           XEEWrite1BYTE(TIMEZONE_ADDR, TimeZone);
           IsSubmitbyUser = TRUE;
           return TRUE;
       
       case SYSRESET:
           Reset();
          return TRUE;
          
      case MODBUS:
          if (val.byte > 1) 
              return FALSE;
          if (val.byte == 1) 
          {
             EnableModBus = TRUE;
             XEEWrite1BYTE(MODBUS_ENABLE_ADDR, 0x01);  //enable Modbus
          }
          else if(val.byte == 0)
          {
             EnableModBus = FALSE;
             XEEWrite1BYTE(MODBUS_ENABLE_ADDR, 0x00);  //disable Modbus
          }
          return TRUE;
          
      case MBPORT:
      	  if (val.word > 65535)
       	   	   return FALSE;
          if (val.word != MODBUS_Port)
          {
            MODBUS_Port = val.word;
            uitoa(MODBUS_Port, StringBuffer);
            XEEWriteStrWithLength(MODBUS_PORT_ADDR, StringBuffer);
            XEEWrite1BYTE(MODBUS_IN_EPROM, 0x01); // 01- success
            bMODBUSInEPROM = TRUE;
            IsChangedModbusPort = TRUE;
          }
          return TRUE; 
          
       case MBLEN:
       	  if (val.byte > 8) 
              return FALSE;
          if (val.byte != MODBUS_len)
          {
          	  XEEWrite1BYTE(MODBUS_LEN_ADDR, val.byte);  
          	  MODBUS_len = 	val.byte;
          }
          return TRUE;
          
       case MBADDR:
          if (val.word != MODBUS_Base)
          {
            MODBUS_Base = val.word;
            uitoa(MODBUS_Base, StringBuffer);
            XEEWriteStrWithLength(MODBUS_BASE_ADDR, StringBuffer);
            XEEWrite1BYTE(MODBUS_BASE_IN, 0x01); // 01- success
            bMODBUSBaseInEPROM = TRUE;
          }
          return TRUE;
    } //end switch

    return FALSE;
}


/*********************************************************************
  Function:        
  	BOOL SNMPGetExactIndex(SNMP_ID var,SNMP_INDEX index)

  Summary:
  	To search for exact index node in case of a Sequence variable.
	
  Description:    
  	This is a callback function called by SNMP module.
    SNMP user must implement this function in user application and 
    provide appropriate data when called.  This function will only
    be called for OID variable of type sequence.
    
  PreCondition: 
  	None
 
  Parameters:
  	var		-	Variable id as per mib.h (input)
  	index      -	 Index of variable (input)
 
  Return Values:
  	TRUE	-	 If the exact index value exists for given variable at given
                 index.
    FALSE	-	 Otherwise.
 
  Remarks:
	  Only sequence index needs to be handled in this function.
 ********************************************************************/
BOOL SNMPGetExactIndex(SNMP_ID var, SNMP_INDEX index)
{
    return FALSE;
}



/*********************************************************************
  Function:        
  	BOOL SNMPGetNextIndex(SNMP_ID var,SNMP_INDEX* index)

  Summary:
  	To search for next index node in case of a Sequence variable.
	
  Description:    
  	This is a callback function called by SNMP module.
    SNMP user must implement this function in user application and 
    provide appropriate data when called.  This function will only
    be called for OID variable of type sequence.
    
  PreCondition: 
  	None
 
  Parameters:
  	var		-	Variable id whose value is to be returned
  	index   -	Next Index of variable that should be transferred
 
  Return Values:
  	TRUE	-	 If a next index value exists for given variable at given
                 index and index parameter contains next valid index.
    FALSE	-	 Otherwise.
 
  Remarks:
	  Only sequence index needs to be handled in this function.
 ********************************************************************/
BOOL SNMPGetNextIndex(SNMP_ID var, SNMP_INDEX* index)
{
    return FALSE;
}

/*********************************************************************
  Function:
  	BOOL SNMPIdRecrdValidation(PDU_INFO * pduPtr,OID_INFO *var,BYTE * oidValuePtr,BYTE oidLen)
                                   
  Summary:
  	Used to Restrict the access dynamic and non dynamic OID string for A particular SNMP Version.

  Description:
 	This is a callback function called by SNMP module. SNMP user must 
 	implement this function as per SNMP version. One need to add the new SNMP
 	MIB IDs hereas per SNMP version.
 	e.g - SYS_UP_TIME (250) is common for V1/V2/V3
 	ENGINE_ID - is the part of V3, So put the all the SNMPv3 var ids within 
 	Macro STACK_USE_SNMPV3_SERVER.   
 	
  PreCondition:
  	None
 
  parameters:
  	var		-	Variable rec whose record id need to be validated
  	oidValuePtr - OID Value
  	oidLen - oidValuePtr length
    
  Return Values:
  	TRUE	-	If a Var ID exists .
    	FALSE 	-	Otherwise.
 
  Remarks:
 	None.
 ********************************************************************/
BOOL SNMPIdRecrdValidation(PDU_INFO * pduPtr,OID_INFO *var,BYTE * oidValuePtr,BYTE oidLen)
{
	
	int i=0,j=0;
	int len=0;
	BOOL flag=FALSE;
	BYTE size=0;

	if(var == NULL)
		return FALSE;
	
	if(!var->nodeInfo.Flags.bIsIDPresent)
	{
		if(oidValuePtr == NULL)
			return FALSE;
		
		for(i=0; i< SNMP_MAX_NON_REC_ID_OID; i++)
		{
			if((pduPtr->snmpVersion != SNMP_V3) && 
				(gSnmpNonMibRecInfo[i].version == SNMP_V3))
				continue;
			
			size = strlen((char*)gSnmpNonMibRecInfo[i].oidstr);
			if(size == 0)
				continue;
			if( size <= oidLen)
				len = size;
			else
				continue;

			// find the first unmatching byte
			while(len--)
			{
				if(gSnmpNonMibRecInfo[i].oidstr[j] != oidValuePtr[j])
				{
					flag = FALSE;
					j=0;
					break;
				}
				else
				{
					flag = TRUE;
					j++;
				}
			}
			if(flag == TRUE)
			{
				return TRUE;
			}
		}			
		return FALSE;
	}
	
	#ifdef STACK_USE_SNMPV3_SERVER
	if(pduPtr->snmpVersion == SNMP_V3)
	{
		if(!var->nodeInfo.Flags.bIsIDPresent)
			return TRUE;
		
		switch(var->id)
		{
      case SNMPV3ENABLE:
    	case ENGINE_ID:
      case ENGINE_BOOT:
      case ENGINE_TIME:
      case ENGINE_MAX_MSG:
    	case USMUSER:
   	  case SNMPV3AUTH:
    	case AUTHKEY:
    	case SNMPV3PRIV:
    	case PRIVKEY:
			return TRUE;
		}
	}
  #endif // STACK_USE_SNMPV3_SERVER 

	
	
	switch(var->id)
	{
		case RLH:
		case SYS_UP_TIME:
		case SYS_DESCR:
    case SYS_CONTACT:
    case SYS_NAME:
    case SYS_LOCATION:

		case Contact1S:
		case Contact2S:
		case Contact3S:
		case Contact4S:
		case Contact5S:
		case Contact6S:
		case Contact7S:
		case Contact8S:
	        
	  case NO1ISEMAIL:
	  case NO2ISEMAIL:
	  case NO3ISEMAIL:
	  case NO4ISEMAIL:
	  case NO5ISEMAIL:
	  case NO6ISEMAIL:
	  case NO7ISEMAIL:
	  case NO8ISEMAIL:
	  
	  case NO1SUB:
	  case NO2SUB:
	  case NO3SUB:
	  case NO4SUB:
	  case NO5SUB:
	  case NO6SUB:
	  case NO7SUB:
	  case NO8SUB:
	  
	  case NO1REV:
	  case NO2REV:
	  case NO3REV:
	  case NO4REV:
	  case NO5REV:
	  case NO6REV:
	  case NO7REV:
	  case NO8REV: 
	  
	  case NO1Comment:
	  case NO2Comment:
	  case NO3Comment:
	  case NO4Comment:
	  case NO5Comment:
	  case NO6Comment:
	  case NO7Comment:
	  case NO8Comment:
    
	  case MAC:
	  case My_HostName:
	  case EnableDHCP:
	  case My_IP_Address:
	  case My_Gateway:
	  case Subnet_Mask:  
	  case Primary_DNS: 
	  case Secondary_DNS:
	  
	  
	  case EMAIL_SERVER:
    case EMAIL_SMTP_PORT:
    case EMAIL_ENABLESSL:
    case EMAIL_USENAME:
    //case EMAIL_PASSWORD:
    case EMAIL_FROM:
    case EMAIL_TO:
    case EMAIL_CC:
    case EMAIL_EnableTEST:

    case SYNEVENT:
    case MULTICAST:
    case UniPort1:
    case Uni_IP1:
    case Multi_IP:
    case MultiPort:
    case UniState1:
    case ENABLE_ALL:
    case ENABLE_IN1:
    case ENABLE_IN2:
    case ENABLE_IN3:
    case ENABLE_IN4:
    case ENABLE_LINKALARM:
    case ENABLE_IN5:
    case ENABLE_IN6:
    case ENABLE_IN7:
    case ENABLE_IN8:
    
    case SNMPPORT:
    case SNMPV2ENABLE:
    case READCOMM1:
    case READCOMM2:
    case WRITECOMM1:
    case WRITECOMM2:
    case SNMPV3ENABLE:
    case ENGINE_ID:
    case ENGINE_BOOT:
    case ENGINE_TIME:
    case ENGINE_MAX_MSG:
    case USMUSER:
   	case SNMPV3AUTH:
    case AUTHKEY:
    case SNMPV3PRIV:
    case PRIVKEY:
    #if !defined(SNMP_TRAP_DISABLED)
    case TRAPPORT:
    case TRAP_RECEIVER_ENABLED:
    case TRAP_RECEIVER_IP:
    case TRAP_COMMUNITY:
    case TRAPPORT2:
    case TRAP_RECEIVER2_IP:
    case TRAP_COMMUNITY2:	
    // case SNMP_TARGET_MP_MODEL:
    #endif 
               
    #if defined(STACK_USE_DNPV3) 
    case DNP_ENABLE:
    case DNP_UNSOL:
//    case DNP_DO:
    case DNP_SYN:
    case DNP_CLA:
    case DNP_SADR:
    case DNP_DADR:
    case DNP_PORT:
    case DNP_TO:
    //case DNP_IP:
    #endif                
    
    case NTP_SERVER:
    case NTP_PORT:
    //case CALENDAR:
    case SYNC:
    case TIMEZONE:
    case DAYLIGHT:

    case SYSRESET:
    
    case MODBUS:
    
    case MBPORT:
    	
    case MBLEN:
    	
    case MBADDR: 	
    
    case PRODUCT_NAME:
    
    case PRODUCT_VERSION:
    
    //case VERSION_DATE:
    

		return TRUE;
	}
	
    return FALSE;
}

/*********************************************************************
  Function:
  	BOOL SNMPGetVar(SNMP_ID var, SNMP_INDEX index,BYTE* ref, SNMP_VAL* val)
                                   
  Summary:
  	Used to Get/collect OID variable information.

  Description:
 	This is a callback function called by SNMP module. SNMP user must 
 	implement this function in user application and provide appropriate
 	data when called.
   	
  PreCondition:
  	None
 
  parameters:
  	var		-	Variable id whose value is to be returned
    index   -	Index of variable that should be transferred
    ref     -   Variable reference used to transfer
              	multi-byte data
                It is always SNMP_START_OF_VAR when very
                first byte is requested.
                Otherwise, use this as a reference to
                keep track of multi-byte transfers.
    val     -	Pointer to up to 4 byte buffer.
                If var data type is BYTE, transfer data
                  in val->byte
                If var data type is WORD, transfer data in
                  val->word
                If var data type is DWORD, transfer data in
                  val->dword
                If var data type is IP_ADDRESS, transfer data
                  in val->v[] or val->dword
                If var data type is COUNTER32, TIME_TICKS or
                  GAUGE32, transfer data in val->dword
                If var data type is ASCII_STRING or OCTET_STRING
                  transfer data in val->byte using multi-byte
                  transfer mechanism.
 
  Return Values:
  	TRUE	-	If a value exists for given variable at given index.
    FALSE 	-	Otherwise.
 
  Remarks:
 	None.
 ********************************************************************/
BOOL SNMPGetVar(SNMP_ID var, SNMP_INDEX index, BYTE* ref, SNMP_VAL* val)
{
    BYTE myRef;
    BYTE temp;
    DWORD_VAL dwvHigh, dwvLow;
    DWORD dw;
    DWORD dw10msTicks;
    BYTE wLen;
    
    static rtccTime     localTime;
    static rtccDate     localDate;
    
    static BYTE SystemName[] = "RLH Input Sensor";
    static BYTE SystemDes[] = "RLH Input Sensor Device";
    static BYTE SystemContact[] = "www.fiberopticlink.com";
    static BYTE SystemLocation[] = "936 N. Main Street, Orange, CA 92867, USA";
    static BYTE product_name[] = "RLH Smart Series Input-8Ch";
    static BYTE product_version[] = "v2.1.1";
    static BYTE version_date[] = "Jan 1, 2017";

    myRef = *ref;

    switch(var)
    {
         case SYS_UP_TIME:
	          // Get all 48 bits of the internal Tick timer
	          do
	        	 {
		         	dwvHigh.Val = TickGetDiv64K();
		         	dwvLow.Val = TickGet();
		        } while(dwvHigh.w[0] != dwvLow.w[1]);
	          dwvHigh.Val = dwvHigh.w[1];
	         
		        // Find total contribution from lower DWORD
	          dw = dwvLow.Val/(DWORD)TICK_SECOND;
	          dw10msTicks = dw*100ul;
	          dw = (dwvLow.Val - dw*(DWORD)TICK_SECOND)*100ul;		// Find fractional seconds and convert to 10ms ticks
	          dw10msTicks += (dw+((DWORD)TICK_SECOND/2ul))/(DWORD)TICK_SECOND;
            
		        // Itteratively add in the contribution from upper WORD
		        while(dwvHigh.Val >= 0x1000ul)
		        {
		        	dw10msTicks += (0x100000000000ull*100ull+(TICK_SECOND/2ull))/TICK_SECOND;
		        	dwvHigh.Val -= 0x1000;
		        }	
		        while(dwvHigh.Val >= 0x100ul)
		        {
		        	dw10msTicks += (0x010000000000ull*100ull+(TICK_SECOND/2ull))/TICK_SECOND;
		        	dwvHigh.Val -= 0x100;
		        }	
		        while(dwvHigh.Val >= 0x10ul)
		        {
		        	dw10msTicks += (0x001000000000ull*100ull+(TICK_SECOND/2ull))/TICK_SECOND;
		        	dwvHigh.Val -= 0x10;
		        }	
		        while(dwvHigh.Val)
		        {
		        	dw10msTicks += (0x000100000000ull*100ull+(TICK_SECOND/2ull))/TICK_SECOND;
		        	dwvHigh.Val--;
		        }
	            
            val->dword = dw10msTicks;
            return TRUE;
            
         case SYS_DESCR:
             val->byte = SystemDes[myRef++];
             if ( SystemDes[myRef] == 0u )
                   myRef = SNMP_END_OF_VAR;
             *ref = myRef; 
             return TRUE;
             
         case SYS_CONTACT:
             val->byte = SystemContact[myRef++];
             if ( SystemContact[myRef] == 0u )
                   myRef = SNMP_END_OF_VAR;
             *ref = myRef; 
             return TRUE;
             
         case SYS_NAME:
             val->byte = SystemName[myRef++];
             if ( SystemName[myRef] == 0u )
                   myRef = SNMP_END_OF_VAR;
             *ref = myRef;
             return TRUE;
             
         case SYS_LOCATION:
             val->byte = SystemLocation[myRef++];
             if ( SystemLocation[myRef] == 0u )
                   myRef = SNMP_END_OF_VAR;
             *ref = myRef;   
             return TRUE;
             
          case PRODUCT_NAME:
             val->byte = product_name[myRef++];
             if ( product_name[myRef] == 0u )
                   myRef = SNMP_END_OF_VAR;
             *ref = myRef;
             return TRUE;
                     
          case PRODUCT_VERSION:
             val->byte = product_version[myRef++];
             if ( product_version[myRef] == 0u )
                   myRef = SNMP_END_OF_VAR;
             *ref = myRef;
             return TRUE;                
          
          
         // case VERSION_DATE:
         //    val->byte = version_date[myRef++];
         //    if ( version_date[myRef] == 0u )
         //          myRef = SNMP_END_OF_VAR;
         //    *ref = myRef;
         //    return TRUE;     
         
         
         case Contact1S:
            val->byte = Contact_CurrState[0];
            return TRUE;
            
         case Contact2S:
            val->byte = Contact_CurrState[1];
            return TRUE;         
         
         case Contact3S:
            val->byte = Contact_CurrState[2];
            return TRUE;
            
         case Contact4S:
            val->byte = Contact_CurrState[3];
            return TRUE; 
         
          
         case Contact5S:
            val->byte = Contact_CurrState[4];
            return TRUE;
            
         case Contact6S:
            val->byte = Contact_CurrState[5];
            return TRUE; 
            
         case Contact7S:
            val->byte = Contact_CurrState[6];
            return TRUE;
            
         case Contact8S:
            val->byte = Contact_CurrState[7];
            return TRUE;               
         
         case NO1ISEMAIL:
             val->byte = ContactCtr_IsEmail.bits.vContact1;
             return TRUE;
             
         case NO2ISEMAIL:
             val->byte = ContactCtr_IsEmail.bits.vContact2;
             return TRUE;
             
         case NO3ISEMAIL:
             val->byte = ContactCtr_IsEmail.bits.vContact3;
             return TRUE;
             
         case NO4ISEMAIL:
             val->byte = ContactCtr_IsEmail.bits.vContact4;
             return TRUE;
         
         case NO5ISEMAIL:
             val->byte = ContactCtr_IsEmail.bits.vContact5;
             return TRUE;
             
         case NO6ISEMAIL:
             val->byte = ContactCtr_IsEmail.bits.vContact6;
             return TRUE;
             
         case NO7ISEMAIL:
             val->byte = ContactCtr_IsEmail.bits.vContact7;
             return TRUE;
             
         case NO8ISEMAIL:
             val->byte = ContactCtr_IsEmail.bits.vContact8;
             return TRUE;
         
         case NO1SUB:
               if (!IsSet(SubjectInEEPROM.Val,0))
               {
                   myRef = SNMP_END_OF_VAR; 
               }   
               else 
               {
               	     if (myRef == 0)
                     {
                        XEEReadStr2Buffer(NO1_SUBJECT_MSG, StringBuffer, &wLen);
                     }
                     val->byte = StringBuffer[myRef++];
                     if ( StringBuffer[myRef] == 0u )
                          myRef = SNMP_END_OF_VAR;
               }
               *ref = myRef;
               return TRUE;
         case NO2SUB:
              if (!IsSet(SubjectInEEPROM.Val,1))
               {
                   myRef = SNMP_END_OF_VAR; 
               }   
               else 
               {
               	     if (myRef == 0)
                     {
                        XEEReadStr2Buffer(NO2_SUBJECT_MSG, StringBuffer, &wLen);
                     }
                     val->byte = StringBuffer[myRef++];
                     if ( StringBuffer[myRef] == 0u )
                          myRef = SNMP_END_OF_VAR;
               }
               *ref = myRef;
               return TRUE;
         case NO3SUB:
               if (!IsSet(SubjectInEEPROM.Val,2))
               {
                   myRef = SNMP_END_OF_VAR; 
               }   
               else 
               {
               	if (myRef == 0)
                     {
                        XEEReadStr2Buffer(NO3_SUBJECT_MSG, StringBuffer, &wLen);
                     }
                     val->byte = StringBuffer[myRef++];
                     if ( StringBuffer[myRef] == 0u )
                          myRef = SNMP_END_OF_VAR;
               }
               *ref = myRef;
               return TRUE;
         case NO4SUB:
               if (!IsSet(SubjectInEEPROM.Val,3))
               {
                   myRef = SNMP_END_OF_VAR; 
               }   
               else 
               {
               	     if (myRef == 0)
                     {
                        XEEReadStr2Buffer(NO4_SUBJECT_MSG, StringBuffer, &wLen);
                     }
                     val->byte = StringBuffer[myRef++];
                     if ( StringBuffer[myRef] == 0u )
                          myRef = SNMP_END_OF_VAR;
               }
               *ref = myRef;
               return TRUE;
         
         case NO5SUB:
               if (!IsSet(SubjectInEEPROM.Val,4))
               {
                   myRef = SNMP_END_OF_VAR; 
               }   
               else 
               {
               	     if (myRef == 0)
                     {
                        XEEReadStr2Buffer(NO5_SUBJECT_MSG, StringBuffer, &wLen);
                     }
                     val->byte = StringBuffer[myRef++];
                     if ( StringBuffer[myRef] == 0u )
                          myRef = SNMP_END_OF_VAR;
               }
               *ref = myRef;
               return TRUE;
         case NO6SUB:
               if (!IsSet(SubjectInEEPROM.Val,5))
               {
                   myRef = SNMP_END_OF_VAR; 
               }   
               else 
               {
               	     if (myRef == 0)
                     {
                        XEEReadStr2Buffer(NO6_SUBJECT_MSG, StringBuffer, &wLen);
                     }
                     val->byte = StringBuffer[myRef++];
                     if ( StringBuffer[myRef] == 0u )
                          myRef = SNMP_END_OF_VAR;
               }
               *ref = myRef;
               return TRUE;
         case NO7SUB:
               if (!IsSet(SubjectInEEPROM.Val,6))
               {
                   myRef = SNMP_END_OF_VAR; 
               }   
               else 
               {
               	     if (myRef == 0)
                     {
                        XEEReadStr2Buffer(NO7_SUBJECT_MSG, StringBuffer, &wLen);
                     }
                     val->byte = StringBuffer[myRef++];
                     if ( StringBuffer[myRef] == 0u )
                          myRef = SNMP_END_OF_VAR;
               }
               *ref = myRef;
               return TRUE;
         case NO8SUB:
              if (!IsSet(SubjectInEEPROM.Val,7))
               {
                   myRef = SNMP_END_OF_VAR; 
               }   
               else 
               {
               	     if (myRef == 0)
                     {
                        XEEReadStr2Buffer(NO8_SUBJECT_MSG, StringBuffer, &wLen);
                     }
                     val->byte = StringBuffer[myRef++];
                     if ( StringBuffer[myRef] == 0u )
                          myRef = SNMP_END_OF_VAR;
               }
               *ref = myRef;
               return TRUE;
                
         case NO1REV:
              val->byte = ReverseInEEPROM.bits.vRev1; 
              return TRUE;
         
         case NO2REV:
              val->byte = ReverseInEEPROM.bits.vRev2; 
              return TRUE;
         case NO3REV:
              val->byte = ReverseInEEPROM.bits.vRev3; 
              return TRUE;
         case NO4REV:
              val->byte = ReverseInEEPROM.bits.vRev4; 
              return TRUE;
         
         case NO5REV:
              val->byte = ReverseInEEPROM.bits.vRev5; 
              return TRUE;
         case NO6REV:
              val->byte = ReverseInEEPROM.bits.vRev6; 
              return TRUE;
         case NO7REV:
              val->byte = ReverseInEEPROM.bits.vRev7; 
              return TRUE;
         case NO8REV:
              val->byte = ReverseInEEPROM.bits.vRev8; 
              return TRUE;
         
          case NO1Comment:
               if (!IsSet(ContactMsgInEEPROM.Val,0))
                {
                    myRef = SNMP_END_OF_VAR; 
                }   
                else 
                {
                	    if (myRef == 0)
                      {
                         XEEReadStr2Buffer(NO1_CONTACT_CFG_MSG, StringBuffer, &wLen);
                      }
                      val->byte = StringBuffer[myRef++];
                      if ( StringBuffer[myRef] == 0u )
                           myRef = SNMP_END_OF_VAR;
                }
               *ref = myRef;
               return TRUE;
              
                     
         case NO2Comment:
              if (!IsSet(ContactMsgInEEPROM.Val,1))
              {
                  myRef = SNMP_END_OF_VAR; 
              }   
              else 
              {
              	    if (myRef == 0)
                    {
                       XEEReadStr2Buffer(NO2_CONTACT_CFG_MSG, StringBuffer, &wLen);
                    }
                    val->byte = StringBuffer[myRef++];
                    if ( StringBuffer[myRef] == 0u )
                         myRef = SNMP_END_OF_VAR;
              }
                
             *ref = myRef;
              return TRUE;
         
          case NO3Comment:
              if (!IsSet(ContactMsgInEEPROM.Val,2))
              {
                  myRef = SNMP_END_OF_VAR; 
              }   
              else 
              {
              	    if (myRef == 0)
                    {
                       XEEReadStr2Buffer(NO3_CONTACT_CFG_MSG, StringBuffer, &wLen);
                    }
                    val->byte = StringBuffer[myRef++];
                    if ( StringBuffer[myRef] == 0u )
                         myRef = SNMP_END_OF_VAR;
              }
             *ref = myRef;
              return TRUE;       
         
          case NO4Comment:
              if (!IsSet(ContactMsgInEEPROM.Val,3))
              {
                  myRef = SNMP_END_OF_VAR; 
              }   
              else 
              {
              	if (myRef == 0)
                    {
                       XEEReadStr2Buffer(NO4_CONTACT_CFG_MSG, StringBuffer, &wLen);
                    }
                    val->byte = StringBuffer[myRef++];
                    if ( StringBuffer[myRef] == 0u )
                         myRef = SNMP_END_OF_VAR;
              }
                
             *ref = myRef;
              return TRUE;
         
          case NO5Comment:
              if (!IsSet(ContactMsgInEEPROM.Val,4))
              {
                  myRef = SNMP_END_OF_VAR; 
              }   
              else 
              {
              	if (myRef == 0)
                    {
                       XEEReadStr2Buffer(NO5_CONTACT_CFG_MSG, StringBuffer, &wLen);
                    }
                    val->byte = StringBuffer[myRef++];
                    if ( StringBuffer[myRef] == 0u )
                         myRef = SNMP_END_OF_VAR;
              }
                
             *ref = myRef;
              return TRUE;
         
          case NO6Comment:
              if (!IsSet(ContactMsgInEEPROM.Val,5))
              {
                  myRef = SNMP_END_OF_VAR; 
              }   
              else 
              {
              	if (myRef == 0)
                    {
                       XEEReadStr2Buffer(NO6_CONTACT_CFG_MSG, StringBuffer, &wLen);
                    }
                    val->byte = StringBuffer[myRef++];
                    if ( StringBuffer[myRef] == 0u )
                         myRef = SNMP_END_OF_VAR;
              }
                
             *ref = myRef;
              return TRUE;
         
          case NO7Comment:
              if (!IsSet(ContactMsgInEEPROM.Val,6))
              {
                  myRef = SNMP_END_OF_VAR; 
              }   
              else 
              {
              	if (myRef == 0)
                    {
                       XEEReadStr2Buffer(NO7_CONTACT_CFG_MSG, StringBuffer, &wLen);
                    }
                    val->byte = StringBuffer[myRef++];
                    if ( StringBuffer[myRef] == 0u )
                         myRef = SNMP_END_OF_VAR;
              }
                
             *ref = myRef;
              return TRUE;     
         
          case NO8Comment:
              if (!IsSet(ContactMsgInEEPROM.Val,7))
              {
                  myRef = SNMP_END_OF_VAR; 
              }   
              else 
              {
              	if (myRef == 0)
                    {
                       XEEReadStr2Buffer(NO8_CONTACT_CFG_MSG, StringBuffer, &wLen);
                    }
                    val->byte = StringBuffer[myRef++];
                    if ( StringBuffer[myRef] == 0u )
                         myRef = SNMP_END_OF_VAR;
              }
                
             *ref = myRef;
              return TRUE;
         
         case MAC:
              switch(myRef) 
              {
                 case 0:
                      temp = (AppConfig.MyMACAddr.v[0] >> 4) & 0x0f;
                      if (temp >= 0x0a)
                           val->byte = 0x41 + temp - 0x0a;
                      else 
                           val->byte = 0x30 + temp;
                      myRef++;
                    	break;
                 case 1:
                      temp = AppConfig.MyMACAddr.v[0] & 0x0f;
                      if (temp >= 0x0a)
                           val->byte = 0x41 + temp - 0x0a;
                      else 
                           val->byte = 0x30 + temp;
                      myRef++;
                    	break;
                 case 2: 
                 case 5:  
                 case 8:
                 case 11: 
                 case 14:               
                      val->byte = '-';
                      myRef++; 
                      break;
                
                case 3:
                      temp = (AppConfig.MyMACAddr.v[1] >>4) & 0x0f;
                      if (temp >= 0x0a)
                           val->byte = 0x41 + temp - 0x0a;
                      else 
                           val->byte = 0x30 + temp;
                      myRef++;
                    	break;
                case 4:
                     temp = AppConfig.MyMACAddr.v[1] & 0x0f;
                      if (temp >= 0x0a)
                           val->byte = 0x41 + temp - 0x0a;
                      else 
                           val->byte = 0x30 + temp;
                      myRef++;
                    	break;
         
                case 6:
                      temp = (AppConfig.MyMACAddr.v[2] >>4) & 0x0f;
                      if (temp >= 0x0a)
                           val->byte = 0x41 + temp - 0x0a;
                      else 
                           val->byte = 0x30 + temp;
                      myRef++;
                    	break;
                case 7:
                     temp = AppConfig.MyMACAddr.v[2] & 0x0f;
                      if (temp >= 0x0a)
                           val->byte = 0x41 + temp - 0x0a;
                      else 
                           val->byte = 0x30 + temp;
                      myRef++;
                    	break;
         
                      
                case 9:
                      temp = (AppConfig.MyMACAddr.v[3] >>4) & 0x0f;
                      if (temp >= 0x0a)
                           val->byte = 0x41 + temp - 0x0a;
                      else 
                           val->byte = 0x30 + temp;
                      myRef++;
                    	break;
                case 10:
                      temp = AppConfig.MyMACAddr.v[3] & 0x0f;
                      if (temp >= 0x0a)
                           val->byte = 0x41 + temp - 0x0a;
                      else 
                           val->byte = 0x30 + temp;
                      myRef++;
                    	break;
                                     
         
                case 12:
                      temp = (AppConfig.MyMACAddr.v[4] >>4) & 0x0f;
                      if (temp >= 0x0a)
                           val->byte =0x41 + temp - 0x0a;
                      else 
                           val->byte = 0x30 + temp;
                      myRef++;
                    	break;
                case 13:
                      temp = (AppConfig.MyMACAddr.v[4]) & 0x0f;
                      if (temp >= 0x0a)
                           val->byte = 0x41 + temp - 0x0a;
                      else 
                           val->byte = 0x30 + temp;
                      myRef++;
                    	break;
               
         
                case 15:
                      temp = (AppConfig.MyMACAddr.v[5] >>4) & 0x0f;
                      if (temp >= 0x0a)
                           val->byte = 0x41 + temp - 0x0a;
                      else 
                           val->byte = 0x30 + temp;
                      myRef++;
                    	break;
                case 16:
                      temp = (AppConfig.MyMACAddr.v[5]) & 0x0f;
                      if (temp >= 0x0a)
                           val->byte = 0x41 + temp - 0x0a;
                      else 
                           val->byte = 0x30 + temp;
                      myRef = SNMP_END_OF_VAR;
                    	break;
         
                 default:
                     myRef = SNMP_END_OF_VAR;
                     break;
         
              }
              *ref = myRef;                  
              return TRUE;        
              
          case My_HostName:
              val->byte = AppConfig.NetBIOSName[myRef++];
              if (myRef == 16u )
                  myRef = SNMP_END_OF_VAR;
              *ref = myRef;
              return TRUE; 
               
          case EnableDHCP:
              val->byte = AppConfig.Flags.bIsDHCPEnabled;
              return TRUE;
          
          case My_IP_Address:
              val->dword = swapl(AppConfig.MyIPAddr.Val);
              return TRUE;
         
          case My_Gateway:
              val->dword = swapl(AppConfig.MyGateway.Val);
              return TRUE;  
              
          case Subnet_Mask:
              val->dword = swapl(AppConfig.MyMask.Val);
              return TRUE;  
              
          case Primary_DNS:
              val->dword = swapl(AppConfig.PrimaryDNSServer.Val);
              return TRUE; 
              
          case Secondary_DNS:
              val->dword = swapl(AppConfig.SecondaryDNSServer.Val);
              return TRUE; 
              
          case SNMPPORT:
              val->word = snmp_agent_port;
              return TRUE;  
              
          case SNMPV2ENABLE:
             val->byte = AppConfig.Flags.bEnableSNMPv2;
             return TRUE;
          
          case READCOMM1:
              if (AppConfig.readCommunity[0][myRef] == 0u)
                       myRef = SNMP_END_OF_VAR;
              else 
                 {
                     val->byte = AppConfig.readCommunity[0][myRef++];
                     if ( AppConfig.readCommunity[0][myRef] == 0u )
                          myRef = SNMP_END_OF_VAR;
                 }
              *ref = myRef;
              return TRUE;
                 
          case READCOMM2:
               if (AppConfig.readCommunity[1][myRef] == 0u)
                        myRef = SNMP_END_OF_VAR;
               else 
                  {
                      val->byte = AppConfig.readCommunity[1][myRef++];
                      if ( AppConfig.readCommunity[1][myRef] == 0u )
                           myRef = SNMP_END_OF_VAR;
                  }
               *ref = myRef;
               return TRUE;
          
          case WRITECOMM1:
                if (AppConfig.writeCommunity[0][myRef] == 0u)
                         myRef = SNMP_END_OF_VAR;
                else 
                   {
                       val->byte = AppConfig.writeCommunity[0][myRef++];
                       if ( AppConfig.writeCommunity[0][myRef] == 0u )
                            myRef = SNMP_END_OF_VAR;
                   }
                *ref = myRef;
                return TRUE;
          
          case WRITECOMM2:
               if (AppConfig.writeCommunity[1][myRef] == 0u)
                         myRef = SNMP_END_OF_VAR;
                else 
                   {
                       val->byte = AppConfig.writeCommunity[1][myRef++];
                       if ( AppConfig.writeCommunity[1][myRef] == 0u )
                            myRef = SNMP_END_OF_VAR;
                   }
                *ref = myRef;
                return TRUE;
          
          case SNMPV3ENABLE:
                  val->byte = AppConfig.Flags.bEnableSNMPv3;
                  return TRUE;
                  
          case ENGINE_ID:
                  if(snmpEngnIDLength == 0u)
                  	*ref = SNMP_END_OF_VAR;
                  else
                  {
                  	val->byte = snmpEngineID[myRef];
                  	
                  	myRef++;
                  	
                  	if ( myRef == snmpEngnIDLength )
                  		*ref = SNMP_END_OF_VAR;
                  	else
                  		*ref = myRef;
                  }
                  return TRUE;
          case ENGINE_BOOT:
                  val->dword = (DWORD)snmpEngineBoots;
                  return TRUE;
		      
          case ENGINE_TIME:
                  val->dword = (DWORD)snmpEngineTime.Val;
                  return TRUE;
		      
          case ENGINE_MAX_MSG:
                  val->word = (WORD)snmpEngineMaxMessageSize.w[0];
                  return TRUE;            
          
          case USMUSER:
                  if ( snmpV3UserDataBase[0].userNameLength == 0u )
                      *ref = SNMP_END_OF_VAR;
                  else
                  {
                      val->byte = snmpV3UserDataBase[0].userName[myRef];
         
                      myRef++;
         
                      if ( myRef == snmpV3UserDataBase[0].userNameLength )
                          *ref = SNMP_END_OF_VAR;
                      else
                          *ref = myRef;
                  }
                  return TRUE;
          
          
          case SNMPV3AUTH:
                  val->byte = snmpV3UserDataBase[0].userHashType;
                  return TRUE;
          
          case AUTHKEY:
                  *ref = SNMP_END_OF_VAR;
                  return TRUE;
                  
          case SNMPV3PRIV:
                  val->byte = snmpV3UserDataBase[0].userPrivType;
                  return TRUE;
                  
          case PRIVKEY:  
                  *ref = SNMP_END_OF_VAR;
                 return TRUE;
                 
          case TRAPPORT:
              val->word = snmp_nms_port;
              return TRUE; 
          case TRAPPORT2:
              val->word = snmp_nms_port2;
              return TRUE;
          case TRAP_RECEIVER_IP:
              val->dword = swapl(trapInfo.table[0].IPAddress.Val);
             return TRUE;
          case TRAP_RECEIVER2_IP:
              val->dword = swapl(trapInfo.table[1].IPAddress.Val);
             return TRUE;
         
          case TRAP_RECEIVER_ENABLED:
              // Make sure that index is within our range.
              val->byte = trapInfo.table[0].Flags.bEnabled;
              return TRUE;
         
          case TRAP_COMMUNITY:
               if ( trapInfo.table[0].communityLen == 0u )
                   *ref = SNMP_END_OF_VAR;
               else
               {
                   val->byte = trapInfo.table[0].community[myRef];
                   myRef++;
                   if ( myRef == trapInfo.table[0].communityLen )
                       *ref = SNMP_END_OF_VAR;
                   else
                       *ref = myRef;
               }
               return TRUE;
          case TRAP_COMMUNITY2:
               if ( trapInfo.table[1].communityLen == 0u )
                   *ref = SNMP_END_OF_VAR;
               else
               {
                   val->byte = trapInfo.table[1].community[myRef];
                   myRef++;
                   if ( myRef == trapInfo.table[1].communityLen )
                       *ref = SNMP_END_OF_VAR;
                   else
                       *ref = myRef;
               }
               return TRUE;

         #if defined(STACK_USE_DNPV3)    
         case DNP_ENABLE:
              val->byte = dnpCtr.enable;
              return TRUE;
              
         case DNP_UNSOL:
              val->byte = dnpCtr.en_unsol;
              return TRUE;
              
         //case DNP_AUTH:
         //     val->byte = dnpCtr.en_secure;
         //     return TRUE;
              
         case DNP_SYN:
              val->byte = dnpCtr.en_syntime;
              return TRUE;
              
         case DNP_CLA:
              val->byte = dnpCtr.en_class60;
              return TRUE;
              
//         case DNP_DO:  //digital output model
//              val->byte = dnpCtr.domodel;    
//              return TRUE;
              
         case DNP_SADR:
              val->word = dnpCtr.sadr;
              return TRUE;
              
         case DNP_DADR:
              val->word = dnpCtr.dadr;
              return TRUE;
              
         case DNP_PORT:
              val->word = dnpCtr.port;
              return TRUE;
         
         case DNP_TO:
              val->word = dnpCtr.timeout;
              return TRUE;
                   
         //case DNP_IP:
         //     val->dword = swapl(dnpCtr.host_ip.Val);
         //     return TRUE;
         #endif 
         
         case EMAIL_SERVER:
             if (EmailServer[0] < 0x20 ||  EmailServer[0] > 0x7f)
                         myRef = SNMP_END_OF_VAR;
             else
             {
                 val->byte = EmailServer[myRef++];
                 if ( EmailServer[myRef] == 0u )
                     myRef = SNMP_END_OF_VAR;
             }
            *ref = myRef;
            return TRUE;
         
         case EMAIL_SMTP_PORT:
            val->word = SMTPClient.ServerPort;
            return TRUE;
            
         case EMAIL_ENABLESSL:
            val->byte = SMTPClient.UseSecurity;
            return TRUE;
         
         case EMAIL_USENAME:
            if (EmailUsername[0] < 0x20 ||  EmailUsername[0] > 0x7f)
                 myRef = SNMP_END_OF_VAR;
             else
             {
                 val->byte = EmailUsername[myRef++];
                 if ( EmailUsername[myRef] == 0u )
                     myRef = SNMP_END_OF_VAR;
             }
            *ref = myRef;    
            return TRUE;
            
         //case EMAIL_PASSWORD:
         //   *ref = SNMP_END_OF_VAR;
         //   return TRUE;
            
         case EMAIL_FROM:
              if (EmailFrom[0] < 0x20 ||  EmailFrom[0] > 0x7f)
                  myRef = SNMP_END_OF_VAR;
             else
             {
                 val->byte = EmailFrom[myRef++];
                 if ( EmailFrom[myRef] == 0u )
                     myRef = SNMP_END_OF_VAR;
             }
            *ref = myRef;  
            return TRUE;
            
         case EMAIL_TO:
             if (EmailSendTo[0] < 0x20 ||  EmailSendTo[0] > 0x7f)
                  myRef = SNMP_END_OF_VAR;
             else
             {
                 val->byte = EmailSendTo[myRef++];
                 if ( EmailSendTo[myRef] == 0u )
                     myRef = SNMP_END_OF_VAR;
             }
            *ref = myRef;      
            return TRUE;
            
         case EMAIL_CC:
             if (EmailSendCc[0] < 0x20 ||  EmailSendCc[0] > 0x7f)
                  myRef = SNMP_END_OF_VAR;
             else
             {
                 val->byte = EmailSendCc[myRef++];
                 if ( EmailSendCc[myRef] == 0u )
                     myRef = SNMP_END_OF_VAR;
             }
            *ref = myRef;     
            return TRUE;
            
         case EMAIL_EnableTEST:
            val->byte = XEERead1BYTE(EMAIL_TEST_ADDR) & 0x01;
            return TRUE;
            
         
         case SYNEVENT:
             val->byte = IsSynEvent2Output;
             return TRUE;
             
         case MULTICAST:
             val->byte = IsMulticast;
             return TRUE;
              
         case UniPort1:
             val->word = SocketPort;
             return TRUE;
             
         case Uni_IP1:
             val->dword = swapl(ReceiverIP.Val);
             return TRUE;
             
         case ENABLE_ALL:
             if (EnableInput.Val == 0xff)
                 val->byte = 1;
             else 
                 val->byte = 0;
             return TRUE;  
              
         case ENABLE_IN1:
             if (IsSet(EnableInput.Val,0))
                 val->byte = 1;
             else 
                 val->byte = 0;
             return TRUE;
         
         case ENABLE_IN2:
             if (IsSet(EnableInput.Val,1))
                 val->byte = 1;
             else 
                 val->byte = 0;
             return TRUE;    
         
         case ENABLE_IN3:
            if (IsSet(EnableInput.Val,2))
                 val->byte = 1;
             else 
                 val->byte = 0;
             return TRUE;  
         
         case ENABLE_IN4:
             if (IsSet(EnableInput.Val,3))
                 val->byte = 1;
             else 
                 val->byte = 0;
             return TRUE;  
         
         case ENABLE_IN5:
             if (IsSet(EnableInput.Val,4))
                 val->byte = 1;
             else 
                 val->byte = 0;
             return TRUE;
         
         case ENABLE_IN6:
             if (IsSet(EnableInput.Val,5))
                 val->byte = 1;
             else 
                 val->byte = 0;
             return TRUE;  
         
         case ENABLE_IN7:
             if (IsSet(EnableInput.Val,6))
                 val->byte = 1;
             else 
                 val->byte = 0;
             return TRUE;
         
         case ENABLE_IN8: 
             if (IsSet(EnableInput.Val,7))
                 val->byte = 1;
             else 
                 val->byte = 0;
             return TRUE;          
         
         case Multi_IP:
             val->dword = swapl(MulticastIP.Val);
             return TRUE;
         
         case MultiPort:
             val->word = MulticastPort;
             return TRUE;
             
         case ENABLE_LINKALARM:
             val->byte = IsEnableLinkAlarm;
             return TRUE;
             
         case UniState1:
             val->byte = MasterSocket.ValidConnection;
             return TRUE;
     
         case SYNC:
             val->byte = IsSync;
             return TRUE;
             
         case TIMEZONE:
             val->word = TimeZone;
             return TRUE;
             
         case NTP_SERVER:
             if (NTP_Server[0] < 0x20 ||  NTP_Server[0] > 0x7f)
                         myRef = SNMP_END_OF_VAR;
             else
             {
                 val->byte = NTP_Server[myRef++];
                 if ( NTP_Server[myRef] == 0u )
                     myRef = SNMP_END_OF_VAR;
             }
            *ref = myRef;
            return TRUE;
         
         case NTP_PORT:
            val->word = NTP_Port;
            return TRUE;          
             
         case DAYLIGHT:
             val->byte = IsDSTAdjust;
             return TRUE;    
             
         case SYSRESET:
             val->byte = 0;
             return TRUE;
             
         case MODBUS:
             val->byte =  EnableModBus;
             return TRUE;
             
         case MBPORT:
             val->word = MODBUS_Port;
             return TRUE;
             
         case MBLEN:
         	   val->byte = MODBUS_len;
         	   return TRUE;
         	   
         case MBADDR:
         	   val->word = MODBUS_Base;
         	   return TRUE;
    }
    return FALSE;
}

#if !defined(SNMP_TRAP_DISABLED)
/*********************************************************************
  Function:
  	static DWORD SNMPGetTimeStamp(void)
                                   
  Summary:
	Obtains the current Tick value for the SNMP time stamp.

  Description:
	This function retrieves the absolute time measurements for 
	SNMP time stamp.Use TickGet and TickGetDiv64K to collect all 48bits
	of the internal Tick Timer.

  PreCondition:
  	None
 
  parameters:
  	None
 
  Return Values:
  	timeStamp - DWORD timevalue
 
  Remarks:
 	None.
 ********************************************************************/
static DWORD SNMPGetTimeStamp(void)
{

	DWORD_VAL dwvHigh, dwvLow;
    DWORD dw;
    DWORD timeStamp;
	
	//TimeStamp
	// Get all 48 bits of the internal Tick timer
    do
   	{
	   	dwvHigh.Val = TickGetDiv64K();
	   	dwvLow.Val = TickGet();
	  } while(dwvHigh.w[0] != dwvLow.w[1]);
      dwvHigh.Val = dwvHigh.w[1];
    
	  // Find total contribution from lower DWORD
    dw = dwvLow.Val/(DWORD)TICK_SECOND;
    timeStamp = dw*100ul;
    dw = (dwvLow.Val - dw*(DWORD)TICK_SECOND)*100ul;		// Find fractional seconds and convert to 10ms ticks
    timeStamp += (dw+((DWORD)TICK_SECOND/2ul))/(DWORD)TICK_SECOND;

	  // Itteratively add in the contribution from upper WORD
	  while(dwvHigh.Val >= 0x1000ul)
	  {
	  	timeStamp += (0x100000000000ull*100ull+(TICK_SECOND/2ull))/TICK_SECOND;
	  	dwvHigh.Val -= 0x1000;
	  }	
	  while(dwvHigh.Val >= 0x100ul)
	  {
	  	timeStamp += (0x010000000000ull*100ull+(TICK_SECOND/2ull))/TICK_SECOND;
	  	dwvHigh.Val -= 0x100;
	  }	
	  while(dwvHigh.Val >= 0x10ul)
	  {
	  	timeStamp += (0x001000000000ull*100ull+(TICK_SECOND/2ull))/TICK_SECOND;
	  	dwvHigh.Val -= 0x10;
	  }	
	  while(dwvHigh.Val)
	  {
	  	timeStamp += (0x000100000000ull*100ull+(TICK_SECOND/2ull))/TICK_SECOND;
	  	dwvHigh.Val--;
	  }
    
    return timeStamp;
}
#endif /* !defined(SNMP_TRAP_DISABLED)*/









