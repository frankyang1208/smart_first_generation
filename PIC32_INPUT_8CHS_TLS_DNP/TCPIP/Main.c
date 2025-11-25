/*********************************************************************
 *
 *  Main Application Entry Point
 *   RLH INPUT DEVICE
 *********************************************************************
 * FileName:        main.c
 * Dependencies:    TCPIP.h
 * Processor:       PIC32MX795F512L
 * Compiler:        Microchip C32 v2.00 or higher
 * Company:         RLH Indursties, Inc.
 *
 *
 * Author               Date    Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Frank K. Yang	6/15/15	 For Smart Input Sensor
 ********************************************************************/
 
 
 
#define THIS_IS_STACK_APPLICATION

// Include all headers for any enabled TCPIP Stack functions
#include "TCPIP_Stack/TCPIP.h"

#if defined(STACK_USE_ZEROCONF_LINK_LOCAL)
#include "TCPIP_Stack/ZeroconfLinkLocal.h"
#endif
#if defined(STACK_USE_ZEROCONF_MDNS_SD)
#include "TCPIP_Stack/ZeroconfMulticastDNS.h"
#endif

// Include functions specific to this stack application
#include "main.h"
#include "application.h"
#include "smtpapp.h"
#include "TCPIP_Stack/SNMPv3.h"


// Declare AppConfig structure and some other supporting stack variables
APP_CONFIG               AppConfig;
static unsigned short    wOriginalAppConfigChecksum;    // Checksum of the ROM defaults for AppConfig
t_bSMTPWriteEPROMSuccess bSMTPWriteEPROMSuccess;
BYTE                     bPasswordInEPROM = FALSE;
BYTE                     bNTPInEPROM[2] = {FALSE};
BYTE                     bMODBUSInEPROM = FALSE;
BYTE                     bMODBUSBaseInEPROM = FALSE;
t_ContactCtr_IsEmail     ContactCtr_IsEmail;
t_bContactMsgInEEPROM    ContactMsgInEEPROM;
t_bSubjectInEEPROM       SubjectInEEPROM;
t_bReverseInEEPROM       ReverseInEEPROM;
t_bEnableInput           EnableInput;
BYTE                     ContactCtr_Method[MAX_CONTACT_NUM] = {CONTACT_CTR_AUTO}; 
BYTE                     Contact_CurrState[MAX_CONTACT_NUM] = {CONTACT_STATE_OFF};
BYTE                     Contact_EventTime[20];
WORD                     ContactAlarmTimes[MAX_CONTACT_NUM] = {0};
t_emailqueue             EmailQueue;
t_connect                Connection;
t_socket                 MasterSocket, MulticastSocket;
t_server_socket          DNPv3ServerSocket;
DWORD                    CLOCK = 0;
BYTE                     ContactControl_Email = FALSE;   // Send email when change the contact state manually.
BYTE                     StringBuffer[185]; 
BYTE                     LocalBuffer[60];
BYTE                     PreviousContactState = 0xff;
BYTE                     gCurrentContactState = 0xff;
BYTE                     SocketBuffer[17] = {0x00};
IP_ADDR                  ReceiverIP, MulticastIP;
IP_ADDR                  LeaveMulticastIP;
WORD                     SocketPort, MulticastPort;
BYTE                     PreNetworking;
BYTE                     IsMulticast = FALSE;
BYTE                     IsSynEvent2Output = TRUE;
BYTE                     IsEnableLinkAlarm = FALSE;
BYTE                     FirstTimeConnection = TRUE;  
#if defined(STACK_USE_MODBUS_TCP_SERVER)
BYTE                     EnableModBus;
#endif
#if !defined(SNMP_TRAP_DISABLED)
t_TrapQueue              TrapQueue;
BOOL                     gbResetCheckTrap = TRUE;
BYTE                     TrapBuffer_First[MAX_CONTACT_NUM][SUBJECT_LEN];
BYTE                     TrapBuffer_Second[MAX_CONTACT_NUM][SUBJECT_LEN];
#endif

BYTE                     IsEmailServerChanged=TRUE;
BYTE                     IsResetDNPSocket=FALSE;
//BYTE                     IsSaveEvent=FALSE;
/****
BYTE                    mLOG_NO1CONTACT_RECORD[300]={0x30};  
BYTE                    mLOG_NO2CONTACT_RECORD[300]={0x30};
BYTE                    mLOG_NO3CONTACT_RECORD[300]={0x30};
BYTE                    mLOG_NO4CONTACT_RECORD[300]={0x30};
BYTE                    mLOG_NO5CONTACT_RECORD[300]={0x30};
BYTE                    mLOG_NO6CONTACT_RECORD[300]={0x30};
BYTE                    mLOG_NO7CONTACT_RECORD[300]={0x30};
BYTE                    mLOG_NO8CONTACT_RECORD[300]={0x30};
****/

void _general_exception_handler(unsigned cause, unsigned status)
{
    Nop();
    Nop();
}

// Configuration Bit settings
// SYSCLK = 80 MHz (8MHz Crystal/ FPLLIDIV * FPLLMUL / FPLLODIV)
// PBCLK = 80 MHz
// Primary Osc w/PLL (XT+,HS+,EC+PLL)
// WDT OFF
// Other options are don't care

//
// Main application entry point.
//
int main(void)
{
    static DWORD WorkLEDTimer = 0;
    #if defined (CONFIG_RESET_BUTTON)
       static DWORD RESETTimer = 0;
    #endif    

   // Initialize application specific hardware
    InitializeBoard();
    // Initialize stack-related hardware components
    TickInit();
    MPFSInit();
    // Initialize Stack and application related NV variables into AppConfig.
    InitAppConfig();
    ReadSysDataFromEPROM();
    // Initialize core stack layers (MAC, ARP, TCP, UDP) and
    // application modules (HTTP, SNMP, etc.)
    StackInit(FALSE);
    RtccInit();
    RtccWrEnable(TRUE);
    RtccEnable();
    InitReceiverData();
    InitBerkeleySocket();
     
    while(1)
    {
         CheckPowerLinkAlarm();
         CLOCK = TickGet();
         if(CLOCK - WorkLEDTimer >= TICK_SECOND/2ul)
         {
               WorkLEDTimer = TickGet();
               WORKLED ^= 1;
         }
         //LED9_IO  Link LED
         if (!IsMulticast && IsSynEvent2Output)
         {
             if (MasterSocket.ValidConnection) 
             {
                  LINK_IO = 1;
                  RELAY_IO = 0x01;
             }
             else
             {
                  LINK_IO = 0;
                  if (IsEnableLinkAlarm)
                  {
                  	RELAY_IO = 0x00;
                  }
             }
         }
         else 
         {
             LINK_IO = 0; 
             if (IsEnableLinkAlarm)
             	{
                   	RELAY_IO = 0x00;
             } 
         }
             
        #if defined (CONFIG_RESET_BUTTON)
         if (RESETSW_IO == 0u)
         {
             RESETTimer = TickGet();
             while (RESETSW_IO == 0u)
             {
                  if (TickGet() - RESETTimer >= 3 * TICK_SECOND)
                  {
                      ConfigFactoryDefault();
                      while(RESETSW_IO == 0u);
                      Reset();	
                  }
             }
         }
        #endif
        
        // This task performs normal stack task including checking
        // for incoming packet, type of packet and calling
        // appropriate stack entity to process it.
        StackTask();
        // This tasks invokes each of the core stack application tasks
        StackApplications();
        DetectContact();
        #if !defined(SNMP_TRAP_DISABLED)
        DoAddTrap2Queue();
        SNMPV2TrapApp();
        #endif
        DoData2EPPROM();  
        DoAddEmail2Queue();  
        PackMsg2SocketBuffer();
        if (IsMulticast)
        {
             GenericUDPMulticastClient();
        }
        else 
        {
             BerkeleyTCPClient(); // 3/13/2014 9:09AM
        }
        SMTP();
        #if defined(STACK_USE_MODBUS_TCP_SERVER)
        if (EnableModBus)
		       MODBUSTCPServer();
        #endif
	
        #if defined(STACK_USE_DNPV3)	
        DNPv3ReportIOStatus();
        #endif		
	
	      if (IsSynEvent2Output) 
	          RecordConnection();
    }
}


/****************************************************************************
  Function:
    static void InitializeBoard(void)

  Description:
    This routine initializes the hardware.  It is a generic initialization
    routine for many of the Microchip development boards, using definitions
    in HardwareProfile.h to determine specific initialization.

  Precondition:
    None

  Parameters:
    None - None

  Returns:
    None

  Remarks:
    None
  ***************************************************************************/
void InitializeBoard(void)
{    
   
    //LED9_TRIS = 0;
    WORKLED_TRIS = 0;
    //LED_PUT(0x00);
    DC1_TRIS = 1;   
    DC2_TRIS = 1;
    RELAY_TRIS = 0;  //POWER CONTACT
    LINK_TRIS = 0;
    AD1PCFG = 0xffff;

    // Enable multi-vectored interrupts
    INTEnableSystemMultiVectoredInt();
    
    // Enable optimal performance
    //Configure the device for maximum performance.
    //This macro sets flash wait states, PBCLK divider and DRM wait states
    //based on the specified clock frequency. It also turns on the cache
    //mode if avaialble.
    //Based on the current frequency, the PBCLK divider will be set at 1:1.
    //This knowledge is required to correctly set UART baud rate, timer
    //reload value and other time sensitive setting.
    //
    SYSTEMConfigPerformance(GetSystemClock());
    mOSCSetPBDIV(OSC_PB_DIV_1);                // Use 1:1 CPU Core:Peripheral clocks
    
    // Disable JTAG port so we get our I/O pins back, but first
    // wait 50ms so if you want to reprogram the part with 
    // JTAG, you'll still have a tiny window before JTAG goes away.
    // The PIC32 Starter Kit debuggers use JTAG and therefore must not 
    // disable JTAG.
    DelayMs(50);
    #if !defined(__MPLAB_DEBUGGER_PIC32MXSK) && !defined(__MPLAB_DEBUGGER_FS2)
    DDPCONbits.JTAGEN = 0;
    #endif
    CNPUESET = 0x00098000;        // Turn on weak pull ups on CN15, CN16, CN19 (RD5, RD7, RD13), which is connected to buttons on PIC32 Starter Kit boards
    ENC100_CS_IO = (ENC100_INTERFACE_MODE == 0);
    ENC100_CS_TRIS = 0;
    EEPROM_CS_IO = 1;
    EEPROM_CS_TRIS = 0;
    XEEInit();
}

/*********************************************************************
 * Function:        void InitAppConfig(void)
 *
 * PreCondition:    MPFSInit() is already called.
 *
 * Input:           None
 *
 * Output:          Write/Read non-volatile config variables.
 *
 * Side Effects:    None
 *
 * Overview:        None
 *
 * Note:            None
 ********************************************************************/
// MAC Address Serialization using a MPLAB PM3 Programmer and 
// Serialized Quick Turn Programming (SQTP). 
// The advantage of using SQTP for programming the MAC Address is it
// allows you to auto-increment the MAC address without recompiling 
// the code for each unit.  To use SQTP, the MAC address must be fixed
// at a specific location in program memory.  Uncomment these two pragmas
// that locate the MAC address at 0x1FFF0.  Syntax below is for MPLAB C 
// Compiler for PIC18 MCUs. Syntax will vary for other compilers.
//#pragma romdata MACROM=0x1FFF0
static ROM BYTE SerializedMACAddress[6] = {MY_DEFAULT_MAC_BYTE1, MY_DEFAULT_MAC_BYTE2, MY_DEFAULT_MAC_BYTE3, MY_DEFAULT_MAC_BYTE4, MY_DEFAULT_MAC_BYTE5, MY_DEFAULT_MAC_BYTE6};
//#pragma romdata

void InitAppConfig(void)
{
    unsigned char vNeedToSaveDefaults = 0;
    
    while(1)
    {
        // Start out zeroing all AppConfig bytes to ensure all fields are 
        // deterministic for checksum generation
        memset((void*)&AppConfig, 0x00, sizeof(AppConfig));
        
        AppConfig.Flags.bIsDHCPEnabled = TRUE;
        AppConfig.Flags.bInConfigMode = TRUE;
        #ifdef STACK_USE_SNMPV3_SERVER
            AppConfig.bSNMPv3Auth = SNMPV3_HAMC_MD5;
            AppConfig.bSNMPv3Priv = SNMPV3_AES_PRIV;
        #endif
        memcpypgm2ram((void*)&AppConfig.MyMACAddr, (ROM void*)SerializedMACAddress, sizeof(AppConfig.MyMACAddr));

        AppConfig.MyIPAddr.Val = MY_DEFAULT_IP_ADDR_BYTE1 | MY_DEFAULT_IP_ADDR_BYTE2<<8ul | MY_DEFAULT_IP_ADDR_BYTE3<<16ul | MY_DEFAULT_IP_ADDR_BYTE4<<24ul;
        AppConfig.DefaultIPAddr.Val = AppConfig.MyIPAddr.Val;
        AppConfig.MyMask.Val = MY_DEFAULT_MASK_BYTE1 | MY_DEFAULT_MASK_BYTE2<<8ul | MY_DEFAULT_MASK_BYTE3<<16ul | MY_DEFAULT_MASK_BYTE4<<24ul;
        AppConfig.DefaultMask.Val = AppConfig.MyMask.Val;
        AppConfig.MyGateway.Val = MY_DEFAULT_GATE_BYTE1 | MY_DEFAULT_GATE_BYTE2<<8ul | MY_DEFAULT_GATE_BYTE3<<16ul | MY_DEFAULT_GATE_BYTE4<<24ul;
        AppConfig.PrimaryDNSServer.Val = MY_DEFAULT_PRIMARY_DNS_BYTE1 | MY_DEFAULT_PRIMARY_DNS_BYTE2<<8ul  | MY_DEFAULT_PRIMARY_DNS_BYTE3<<16ul  | MY_DEFAULT_PRIMARY_DNS_BYTE4<<24ul;
        AppConfig.SecondaryDNSServer.Val = MY_DEFAULT_SECONDARY_DNS_BYTE1 | MY_DEFAULT_SECONDARY_DNS_BYTE2<<8ul  | MY_DEFAULT_SECONDARY_DNS_BYTE3<<16ul  | MY_DEFAULT_SECONDARY_DNS_BYTE4<<24ul;
        
        // SNMP Community String configuration
        #if defined(STACK_USE_SNMP_SERVER)
        {
            BYTE i;
            static ROM char * ROM cReadCommunities[] = SNMP_READ_COMMUNITIES;
            static ROM char * ROM cWriteCommunities[] = SNMP_WRITE_COMMUNITIES;
            ROM char * strCommunity;
            
            for(i = 0; i < SNMP_MAX_COMMUNITY_SUPPORT; i++)
            {
                // Get a pointer to the next community string
                strCommunity = cReadCommunities[i];
                if(i >= sizeof(cReadCommunities)/sizeof(cReadCommunities[0]))
                    strCommunity = "";
    
                // Ensure we don't buffer overflow.  If your code gets stuck here, 
                // it means your SNMP_COMMUNITY_MAX_LEN definition in TCPIPConfig.h 
                // is either too small or one of your community string lengths 
                // (SNMP_READ_COMMUNITIES) are too large.  Fix either.
                if(strlenpgm(strCommunity) >= sizeof(AppConfig.readCommunity[0]))
                    while(1);
                
                // Copy string into AppConfig
                strcpypgm2ram((char*)AppConfig.readCommunity[i], strCommunity);
    
                // Get a pointer to the next community string
                strCommunity = cWriteCommunities[i];
                if(i >= sizeof(cWriteCommunities)/sizeof(cWriteCommunities[0]))
                    strCommunity = "";
    
                // Ensure we don't buffer overflow.  If your code gets stuck here, 
                // it means your SNMP_COMMUNITY_MAX_LEN definition in TCPIPConfig.h 
                // is either too small or one of your community string lengths 
                // (SNMP_WRITE_COMMUNITIES) are too large.  Fix either.
                if(strlenpgm(strCommunity) >= sizeof(AppConfig.writeCommunity[0]))
                    while(1);
    
                // Copy string into AppConfig
                strcpypgm2ram((char*)AppConfig.writeCommunity[i], strCommunity);
            }
            
            #ifdef STACK_USE_SNMPV3_SERVER 
               static char * cSnmpv3UsmUser = SNMPV3_USM_USER;
               static char * cSnmpv3AuthKey = SNMPV3_AUTH_KEY;
               static char * cSnmpv3PrivKey = SNMPV3_PRIV_KEY;
               
               strcpypgm2ram((char*)AppConfig.usmUser, cSnmpv3UsmUser);
               strcpypgm2ram((char*)AppConfig.authKey, SNMPV3_AUTH_KEY);
               strcpypgm2ram((char*)AppConfig.privKey, SNMPV3_PRIV_KEY);
            #endif
        }
        #endif
    
        // Load the default NetBIOS Host Name
        memcpypgm2ram(AppConfig.NetBIOSName, (ROM void*)MY_DEFAULT_HOST_NAME, 16);
        FormatNetBIOSName(AppConfig.NetBIOSName);
    

        // Compute the checksum of the AppConfig defaults as loaded from ROM
        wOriginalAppConfigChecksum = CalcIPChecksum((BYTE*)&AppConfig, sizeof(AppConfig));

        #if defined(EEPROM_CS_TRIS) || defined(SPIFLASH_CS_TRIS)
        {
            NVM_VALIDATION_STRUCT NVMValidationStruct;

            // Check to see if we have a flag set indicating that we need to 
            // save the ROM default AppConfig values.
            if(vNeedToSaveDefaults)
                SaveAppConfig(&AppConfig);
        
            // Read the NVMValidation record and AppConfig struct out of EEPROM/Flash
            XEEReadArray(0x0000, (BYTE*)&NVMValidationStruct, sizeof(NVMValidationStruct));
            XEEReadArray(sizeof(NVMValidationStruct), (BYTE*)&AppConfig, sizeof(AppConfig));
    
            // Check EEPROM/Flash validitity.  If it isn't valid, set a flag so 
            // that we will save the ROM default values on the next loop 
            // iteration.
            if((NVMValidationStruct.wConfigurationLength != sizeof(AppConfig)) ||
               (NVMValidationStruct.wOriginalChecksum != wOriginalAppConfigChecksum) ||
               (NVMValidationStruct.wCurrentChecksum != CalcIPChecksum((BYTE*)&AppConfig, sizeof(AppConfig))))
            {
                // Check to ensure that the vNeedToSaveDefaults flag is zero, 
                // indicating that this is the first iteration through the do 
                // loop.  If we have already saved the defaults once and the 
                // EEPROM/Flash still doesn't pass the validity check, then it 
                // means we aren't successfully reading or writing to the 
                // EEPROM/Flash.  This means you have a hardware error and/or 
                // SPI configuration error.
                if(vNeedToSaveDefaults)
                {
                    while(1);
                }
                
                // Set flag and restart loop to load ROM defaults and save them
                vNeedToSaveDefaults = 1;
                continue;
            }
            
            // If we get down here, it means the EEPROM/Flash has valid contents 
            // and either matches the ROM defaults or previously matched and 
            // was run-time reconfigured by the user.  In this case, we shall 
            // use the contents loaded from EEPROM/Flash.
            break;
        }
        #endif
        break;
    }
}

void SaveAppConfig(const APP_CONFIG *ptrAppConfig)
{
    NVM_VALIDATION_STRUCT NVMValidationStruct;

    // Ensure adequate space has been reserved in non-volatile storage to 
    // store the entire AppConfig structure.  If you get stuck in this while(1) 
    // trap, it means you have a design time misconfiguration in TCPIPConfig.h.
    // You must increase MPFS_RESERVE_BLOCK to allocate more space.
        if(sizeof(NVMValidationStruct) + sizeof(AppConfig) > MPFS_RESERVE_BLOCK)
            while(1);

    // Get proper values for the validation structure indicating that we can use 
    // these EEPROM/Flash contents on future boot ups
    NVMValidationStruct.wOriginalChecksum = wOriginalAppConfigChecksum;
    NVMValidationStruct.wCurrentChecksum = CalcIPChecksum((BYTE*)ptrAppConfig, sizeof(APP_CONFIG));
    NVMValidationStruct.wConfigurationLength = sizeof(APP_CONFIG);

    // Write the validation struct and current AppConfig contents to EEPROM/Flash
    XEEBeginWrite(0x0000);
    XEEWriteArray((BYTE*)&NVMValidationStruct, sizeof(NVMValidationStruct));
    XEEWriteArray((BYTE*)ptrAppConfig, sizeof(APP_CONFIG));
}


/****************************************************************************
  Function:
    void ReadSysDataFromEPROM(void)

  Description:
    This routine fetch data from FLASH, and set the corresponding data structure.  

  Precondition:
    None

  Parameters:
    None - None

  Returns:
    None

  Remarks:
    None
  ***************************************************************************/
void ReadSysDataFromEPROM(void)
{
      BYTE code;
      
      code = XEERead1BYTE(PASSWORD_IN_EPROM);  // If Password in the EPROM, we don't use the default password anymore, and use the password in the EPROM
      if (code != 0x01) 
            bPasswordInEPROM = FALSE;
      else 
            bPasswordInEPROM = TRUE;
      InitModBus();
      InitSMTPData();
      InitSNTPData();  
      //InitReceiverData();  
      InitContactData();
#if !defined(SNMP_TRAP_DISABLED)
      InitTrapData();
#endif
      
#if defined(STACK_USE_DNPV3)      
      InitDNPv3Data();
#endif       
}

/****************************************************************************
  Function:
    void void InitContactData(void)

  Description:
    This routine fetch Contact data from FLASH, and set the corresponding data structure.  

  Precondition:
    None

  Parameters:
    None - None

  Returns:
    None

  Remarks:
    None
  ***************************************************************************/
void InitContactData(void)
{
      BYTE k, wLen;
      BYTE SuccEmailFlag[8], SuccConFlag[8], SuccSubFlag[8],SuccRevFlag[8];
      static DWORD MSG[MAX_CONTACT_NUM] = {NO1_SUBJECT_MSG, NO2_SUBJECT_MSG, NO3_SUBJECT_MSG, NO4_SUBJECT_MSG,
                                           NO5_SUBJECT_MSG, NO6_SUBJECT_MSG, NO7_SUBJECT_MSG, NO8_SUBJECT_MSG};

       ContactMsgInEEPROM.Val = 0x00;
       ContactCtr_IsEmail.Val = 0x00;
       SubjectInEEPROM.Val = 0x00;
       ReverseInEEPROM.Val = 0x00;
       
       XEEReadArray(CONTACT_CFG_ISEMAIL,     SuccEmailFlag, 8); 
       XEEReadArray(SUBJECT_SUCCESS,         SuccSubFlag, 8);
       XEEReadArray(CONTACT_CFG_REV,         SuccRevFlag, 8);
       XEEReadArray(CONTACT_CFG_MSG_SUCCESS, SuccConFlag, 8);

      for (k=0 ; k<MAX_CONTACT_NUM; k++)
      {
	          if (SuccEmailFlag[k])
            {
	            SetBit(&ContactCtr_IsEmail.Val, k);
            }
            if (SuccSubFlag[k])
            {
            	SetBit(&SubjectInEEPROM.Val, k);
            	XEEReadStr2Buffer(MSG[k], TrapBuffer_First[k], &wLen);
              strcpy(TrapBuffer_Second[k],TrapBuffer_First[k]);
            } 
            else
            {
                TrapBuffer_First[k][0] = '\0'; 
                TrapBuffer_Second[k][0] = '\0';
            }
            if (SuccRevFlag[k])
            {
            	SetBit(&ReverseInEEPROM.Val, k);
            }           
            if (SuccConFlag[k])
            {
            	SetBit(&ContactMsgInEEPROM.Val, k);
            }
	          ContactAlarmTimes[k] = 0;
      }	
}

/****************************************************************************
  Function:
    void InitReceiverData(void)

  Description:
    This routine fetch Receiver data from FLASH, and set the corresponding data structure.  

  Precondition:
    None

  Parameters:
    None - None

  Returns:
    None

  Remarks:
    None
  ***************************************************************************/
void InitReceiverData(void)
{
       BYTE wLen;
       BYTE SuccFlag[2];
      
       XEEReadArray(RECEIVER_IP_SUCCESS, SuccFlag, 2); 
       if (SuccFlag[0])
       {
       	   XEEReadArray(RECEIVER_IP_ADDR, (BYTE*)&ReceiverIP, sizeof(IP_ADDR));
       }
       else 
       {
            //memset((BYTE*)&ReceiverIP, 0xC0A80210, sizeof(IP_ADDR));	  //default IP: 192.168.2.17
            ReceiverIP.Val = 0x1102a8c0;   //192.168.1.17
       }
       if (SuccFlag[1])
       {
       	   XEEReadArray(RECEIVER_IP_ADDR + 4ul, (BYTE*)&MulticastIP, sizeof(IP_ADDR));
       }
       else 
       {
           MulticastIP.Val = 0x020101e4;   //228.1.1.2
       }
       
      XEEReadArray(SOCK_PORT_SUCCESS, SuccFlag, 2); 
      if (SuccFlag[0])
      {
      	XEEReadStr2Buffer(SOCKET_PORT_ADDR, StringBuffer, &wLen);
           SocketPort = (WORD)atol((char*)StringBuffer); 
      }
      else 	
      {
           SocketPort = 6402;
      }
      if (SuccFlag[1])
      {
      	XEEReadStr2Buffer(SOCKET_MPORT_ADDR, StringBuffer, &wLen);
           MulticastPort = (WORD)atol((char*)StringBuffer); 
      }
      else 	
      {
           MulticastPort = 6402;
      } 
      
      IsMulticast =  XEERead1BYTE(MULTICAST_ADDR);
      if (IsMulticast)
      {
          LeaveMulticastIP.Val = MulticastIP.Val;
      }
      PreNetworking = IsMulticast;
      
      if (IsMulticast)
      {
        IGMPV2Init();
        IGMPJoinGroup(INIT_JOIN_REPORT);
      }
      
      IsSynEvent2Output =  XEERead1BYTE(SYN_EVENT_ADDR);
      IsEnableLinkAlarm =  XEERead1BYTE(ENABLE_LINKALARM_ADDR);
      EnableInput.Val = XEERead1BYTE(ENABLE_INPUT_CHECK_ADDR);
}



/****************************************************************************
  Function:
    void InitModBus(void)

  Description:
    This routine fetch ModBus data from FLASH, and set the corresponding data structure.  

  Precondition:
    None

  Parameters:
    None - None

  Returns:
    None

  Remarks:
    None
  ***************************************************************************/
void InitModBus(void)
{
      BYTE i;	
      BYTE wLen;
      
      i = XEERead1BYTE(MODBUS_ENABLE_ADDR);
      
      if (i == 0x01) 
           EnableModBus = TRUE;
      else 
           EnableModBus = FALSE;
           
      i = XEERead1BYTE(MODBUS_IN_EPROM);
      if (i){
      	  XEEReadStr2Buffer(MODBUS_PORT_ADDR, StringBuffer, &wLen);
          MODBUS_Port = (WORD)atol((char*)StringBuffer);
          bMODBUSInEPROM = TRUE;
      }
      else 
         MODBUS_Port = 502;	
         
      i = XEERead1BYTE(MODBUS_BASE_IN);
      if (i){
      	  XEEReadStr2Buffer(MODBUS_BASE_ADDR, StringBuffer, &wLen);
          MODBUS_Base = (WORD)atol((char*)StringBuffer);
          bMODBUSBaseInEPROM = TRUE;
      }
      else 
         MODBUS_Base = 0;	 
      
      wLen = XEERead1BYTE(MODBUS_LEN_ADDR); 
      if (wLen > 8 || wLen < 1)
      {
      	  MODBUS_len = 8;
      	  XEEWrite1BYTE(MODBUS_LEN_ADDR, 0x8); 
      }
      else 
      	 MODBUS_len = wLen; 
	
}

/****************************************************************************
  Function:
    void InitSMTPData(void)

  Description:
    This routine fetch SMTP and EMAIL data from FLASH, and set the corresponding data structure.  

  Precondition:
    None

  Parameters:
    None - None

  Returns:
    None

  Remarks:
    None
  ***************************************************************************/
void InitSMTPData(void)
{
     BYTE wLen;
     BYTE i;
     
     //read SMTP server from EEPROM
      bSMTPWriteEPROMSuccess.Val = 0x00;
      XEEReadArray(EMAIL_EPROM_SUCCESS, StringBuffer, 7); 
      for (i=0; i<7; i++)
      {
      	 if (StringBuffer[i] == 0x01)
      	     SetBit(&bSMTPWriteEPROMSuccess.Val,i);
      } 
   
     if (bSMTPWriteEPROMSuccess.bits.vServer) 
           XEEReadStr2Buffer((DWORD)EMAIL_SERVER_ADDR, EmailServer, &wLen);
     else 
          *EmailServer = 0x00;
  
    if (bSMTPWriteEPROMSuccess.bits.vPort) 
     {
         XEEReadStr2Buffer(EMAIL_PORT_ADDR, StringBuffer, &wLen);
         SMTPClient.ServerPort = (WORD)atol((char*)StringBuffer);     
     }
     else 
         SMTPClient.ServerPort = 25;
         
     if (bSMTPWriteEPROMSuccess.bits.vUsername)
     {    
        XEEReadStr2Buffer((DWORD)EMAIL_USERNAME_ADDR, EmailUsername, &wLen);
     }
     else 
        *EmailUsername = 0x00;
              
     if (bSMTPWriteEPROMSuccess.bits.vPassword)
     {   
         XEEReadStr2Buffer((DWORD)EMAIL_PASSWORD_ADDR, EmailPassword, &wLen);
     }
     else 
        *EmailPassword = 0x00;
        
    if (bSMTPWriteEPROMSuccess.bits.vFrom)
         XEEReadStr2Buffer((DWORD)EMAIL_FROM_ADDR, EmailFrom, &wLen);
     else 
         *EmailFrom = 0x00;
         
     if (bSMTPWriteEPROMSuccess.bits.vTo)
         XEEReadStr2Buffer((DWORD)EMAIL_TO_ADDR, EmailSendTo, &wLen);
     else 
         *EmailSendTo = 0x00;
     
     if (bSMTPWriteEPROMSuccess.bits.vCC)       
         XEEReadStr2Buffer((DWORD)EMAIL_CC_ADDR, EmailSendCc, &wLen);
     else 
         *EmailSendCc = 0x00;
     //Debug EEPROM    
     // XEEWriteStrWithLength(EMAIL_SERVER_ADDR, "www.server.com");
    //  XEEReadStr2Buffer((DWORD)EMAIL_SERVER_ADDR, EmailServer, &wLen);
      
     
     //SMTPClient.UseSecurity = XEERead1BYTE(EMAIL_SSL_ADDR);
     SMTPClient.UseSecurity = XEERead1BYTE(EMAIL_SSL_ADDR);
     if (SMTPClient.UseSecurity > 0x03) 
             SMTPClient.UseSecurity = 0x00;
             
     EmailQueue.rear = 0;
     EmailQueue.front = 0;
     EmailQueue.size = 0;
    
}

/****************************************************************************
  Function:
    void InitSNTPData(void)

  Description:
    This routine fetch SNTP data from FLASH, and set the corresponding data structure.  

  Precondition:
    None

  Parameters:
    None - None

  Returns:
    None

  Remarks:
    None
  ***************************************************************************/
void InitSNTPData(void)
{
    BYTE i;
    BYTE wLen;
    
    XEEReadArray(NTP_IN_EPROM, StringBuffer, 2); 
    for (i=0; i<2; i++)
    {
    	 if (StringBuffer[i] == 0x01)
    	     bNTPInEPROM[i] = TRUE;
    }
    
    IsSync = XEERead1BYTE(TIMESYNC_ADDR);
    TimeZone = XEERead1BYTE(TIMEZONE_ADDR);
    IsDSTAdjust = XEERead1BYTE(DSTADJUST_ADDR);
     
    if (bNTPInEPROM[0])
           XEEReadStr2Buffer((DWORD)NTP_SERVER_ADDR, NTP_Server, &wLen);
    else  
          strcpypgm2ram((char*)NTP_Server, "pool.ntp.org");
    if (bNTPInEPROM[1])
     {
          XEEReadStr2Buffer(NTP_PORT_ADDR, StringBuffer, &wLen);
          NTP_Port = (WORD)atol((char*)StringBuffer);
     }
     else 
         NTP_Port = 123;
     IsSubmitbyUser = TRUE; //sync internet time when power on;      
}

#if !defined(SNMP_TRAP_DISABLED)
void InitTrapData(void)
{
    BYTE wlen, i;
    BYTE SuccFlag[7];
    
    XEEReadArray(SNMP_PORT_SUCCESS, SuccFlag, 7); 

    if (SuccFlag[0])
    {
        XEEReadStr2Buffer(SNMP_PORT_ADDR, StringBuffer, &wlen);
        snmp_agent_port = (WORD)atol((char*)StringBuffer);
    }
    else 
        snmp_agent_port = 161; 
        
    if (SuccFlag[1])
    {
        XEEReadStr2Buffer(TRAP_PORT_ADDR, StringBuffer, &wlen);
        snmp_nms_port = (WORD)atol((char*)StringBuffer);
    }
    else 
        snmp_nms_port = 162;
        
    if (SuccFlag[2])
    {
        XEEReadStr2Buffer(TRAP_PORT2_ADDR, StringBuffer, &wlen);
        snmp_nms_port2 = (WORD)atol((char*)StringBuffer);
    }
    else 
        snmp_nms_port2 = 162;
        
    if (SuccFlag[3])
    {
         XEEReadArray(TRAP_RECVIP_ADDR, (BYTE*)&trapInfo.table[0].IPAddress, sizeof(IP_ADDR));
    }
    else 
    {
       	 trapInfo.table[0].IPAddress.Val = 0x1002a8c0;   
    }
    if (SuccFlag[4])
    {
         XEEReadArray(TRAP_RECVIP2_ADDR, (BYTE*)&trapInfo.table[1].IPAddress, sizeof(IP_ADDR));
    }
    else 
    {
       	 trapInfo.table[1].IPAddress.Val = 0x1102a8c0;   
    }
    
        
    if (SuccFlag[5])
    {
        XEEReadStr2Buffer((DWORD)TRAP_COMMUNITY_ADDR, trapInfo.table[0].community, &wlen);
        trapInfo.table[0].communityLen = wlen;
    }
    else 
    {
        strcpy((char*)trapInfo.table[0].community, "public");
        trapInfo.table[0].communityLen = 6;
    }
    if (SuccFlag[6])
    {
        XEEReadStr2Buffer((DWORD)TRAP_COMMUNITY2_ADDR, trapInfo.table[1].community, &wlen);
        trapInfo.table[1].communityLen = wlen;
    }
    else 
    {
        strcpy((char*)trapInfo.table[1].community, "public");
        trapInfo.table[1].communityLen = 6;
    }
          
    
    trapInfo.table[0].Flags.bEnabled = XEERead1BYTE(TRAP_ENABLE_ADDR); 
    
    SetTrapCtrDataStructure();
    /***
    wlen = XEERead1BYTE(TRAP_MESSAGE_MODEL_ADDR);
    if (wlen == 0)
        gSnmpv3TrapConfigData[0].messageProcessingModelType = SNMPV2C_MSG_PROCESSING_MODEL;
    else if (wlen == 1)
        gSnmpv3TrapConfigData[0].messageProcessingModelType = SNMPV3_MSG_PROCESSING_MODEL;
    else 
      {
          XEEWrite1BYTE(TRAP_MESSAGE_MODEL_ADDR,0);
          gSnmpv3TrapConfigData[0].messageProcessingModelType = SNMPV1_MSG_PROCESSING_MODEL;	
      }
     ***/   
   // for(i=0;i<2; i++)
    {
     TrapQueue.rear = 0;
     TrapQueue.front = 0;
     TrapQueue.size = 0;
    } 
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
}



void SetTrapCtrDataStructure(void)
{
    BYTE i;
    /***
    if (AppConfig.Flags.bEnableSNMPv3)
    {
       strcpy(gSnmpv3TrapConfigData[0].userSecurityName, (char*)AppConfig.usmUser);
       gSnmpv3TrapConfigData[0].securityModelType = (STD_BASED_SNMP_SECURITY_MODEL)3;
       if (AppConfig.bSNMPv3Auth == 2 && AppConfig.bSNMPv3Priv == 1)
            gSnmpv3TrapConfigData[0].securityLevelType = NO_AUTH_NO_PRIV;
       else if (AppConfig.bSNMPv3Auth != 2 && AppConfig.bSNMPv3Priv != 1)
            gSnmpv3TrapConfigData[0].securityLevelType = AUTH_PRIV;
       else if (AppConfig.bSNMPv3Auth != 2 && AppConfig.bSNMPv3Priv == 1)
            gSnmpv3TrapConfigData[0].securityLevelType = AUTH_NO_PRIV;
      gSnmpv3TrapConfigData[0].messageProcessingModelType = SNMPV3_MSG_PROCESSING_MODEL;
    }
    ***/
    //if (AppConfig.Flags.bEnableSNMPv2 && !AppConfig.Flags.bEnableSNMPv3)
    //{
    	gSnmpv3TrapConfigData[0].securityModelType = (STD_BASED_SNMP_SECURITY_MODEL)2;
    	gSnmpv3TrapConfigData[0].messageProcessingModelType = SNMPV2C_MSG_PROCESSING_MODEL;
    //}	
    //for(i=0;i<2; i++)
    {
     TrapQueue.rear = 0;
     TrapQueue.front = 0;
     TrapQueue.size = 0;
    } 
	
}
#endif

void InitBerkeleySocket(void)
{
     MasterSocket.IsSendEvent2Slave = TRUE;
     MasterSocket.LasttimeConnection = TRUE;
     MasterSocket.ValidConnection = FALSE;
     MasterSocket.IsBuildConnection = FALSE;
     MasterSocket.Socket = INVALID_SOCKET;
     MasterSocket.SM = BSD_START;

     MulticastSocket.IsSendEvent2Slave = TRUE;
     MulticastSocket.IsBuildConnection = FALSE;
}




void ResetBerkeleySocket(void)
{

     if (MasterSocket.Socket != INVALID_SOCKET)
     {
        closesocket(MasterSocket.Socket);
     }
     MasterSocket.IsSendEvent2Slave = FALSE;
     MasterSocket.LasttimeConnection = TRUE;
     MasterSocket.ValidConnection = FALSE;
     MasterSocket.IsBuildConnection = FALSE;
     MasterSocket.Socket = INVALID_SOCKET;
     MasterSocket.SM = BSD_START;
}

/****************************************************************************
  Function:
    void InitDNPv3Data(void)

  Description:
    
  Precondition:
    None

  Parameters:
    None - None

  Returns:
    None

  Remarks:
    None
***************************************************************************/
#if defined(STACK_USE_DNPV3)
void InitDNPv3Data(void)
{
    BYTE wLen;
    BYTE SuccFlag[4], flag[5];
    
    XEEReadArray(DNPV3_PORT_SUCCESS, SuccFlag, 4); 
    
    if (SuccFlag[0])
    {
       XEEReadStr2Buffer(DNPV3_PORT_ADDR, StringBuffer, &wLen);
       dnpCtr.port = (WORD)atol((char*)StringBuffer);
    }
    else 
       dnpCtr.port = 20000; //default port
    
    if (SuccFlag[1])
    {
    	XEEReadStr2Buffer(DNPV3_SADR_ADDR, StringBuffer, &wLen);
      dnpCtr.sadr = (WORD)atol((char*)StringBuffer);
    }
    else 
       	dnpCtr.sadr = 3;
    if (SuccFlag[2])
    {
        XEEReadStr2Buffer(DNPV3_DADR_ADDR, StringBuffer, &wLen);
        dnpCtr.dadr = (WORD)atol((char*)StringBuffer);
    }
    else 
       	dnpCtr.dadr = 4;
       	
    if (SuccFlag[3])
    {
        XEEReadStr2Buffer(DNPV3_TIMEOUT_ADDR, StringBuffer, &wLen);
        dnpCtr.timeout = (WORD)atol((char*)StringBuffer);
    }
    else 
       	dnpCtr.timeout = 5000;
       	
   XEEReadArray(DNPV3_ENABLE_ADDR, flag, 5);
    
   dnpCtr.enable     = flag[0];
   dnpCtr.en_class60 = flag[1];
   dnpCtr.en_unsol   = flag[2];
   dnpCtr.en_syntime = flag[3];
   dnpCtr.domodel    = flag[4];
   
   if (dnpCtr.enable)
   {
      if (!DNPv3_Init())
	    {
	         dnpCtr.enable = FALSE;
	    }
   }
}
#endif



/****************************************************************************
  Function:
    void AddEmail2Queue(BYTE EmailType, BYTE NumberContact, BYTE state)

  Description:
    This routine adds a new email to the queue. the max length of the queue is QUEUE_LENGTH  

  Precondition:
    None

  Parameters:
     BYTE EmailType, BYTE NumberContact, BYTE state

  Returns:
    None

  Remarks:
    None
  ***************************************************************************/

void AddEmail2Queue(BYTE EmailType, BYTE NumberContact, BYTE state)
{
      EmailQueue.size++;
      if (EmailQueue.size > QUEUE_LENGTH)
      {
            EmailQueue.size--;
            return;
      }
      RecordEventTime(EmailQueue.eventtime[EmailQueue.rear]);
      if (EmailType == EMAIL_CONTACT)
      {   
         EmailQueue.list[EmailQueue.rear] = NumberContact; 
         
         EmailQueue.type[EmailQueue.rear] = EMAIL_CONTACT;
         
         EmailQueue.state[EmailQueue.rear] = state;
         
         //RecordEventTime(EmailQueue.eventtime[EmailQueue.rear]);
      }
      else if (EmailType == EMAIL_TEST||EmailType == EMAIL_LINK_DOWN||EmailType == EMAIL_LINK_UP)
      {
      	  EmailQueue.type[EmailQueue.rear] = EmailType; 
      }
      EmailQueue.rear++;
      if (EmailQueue.rear > QUEUE_LENGTH -1)
            EmailQueue.rear = 0;	
	
}

#if !defined(SNMP_TRAP_DISABLED)
void AddTrap2Queue(BYTE NumContact, BYTE state) //, BYTE traptype)
{
    BYTE wLen, i;
    
    //SNMP_ID suboid[8] = {NO1INPUTNotify, NO2INPUTNotify, NO3INPUTNotify,NO4INPUTNotify,NO5INPUTNotify,NO6INPUTNotify,NO7INPUTNotify,NO8INPUTNotify};
    //SNMP_ID stateoid[8] = {NO1StateNotify,NO2StateNotify,NO3StateNotify,NO4StateNotify,NO5StateNotify,NO6StateNotify,NO7StateNotify,NO8StateNotify};

    SNMP_ID suboid[8] = {NO1SUB, NO2SUB, NO3SUB, NO4SUB, NO5SUB, NO6SUB, NO7SUB, NO8SUB};
    SNMP_ID stateoid[8] = {Contact1S, Contact2S, Contact3S, Contact4S, Contact5S, Contact6S, Contact7S, Contact8S};
            
   // for (i=0; i<2; i++) 
    {       
        TrapQueue.size++;
        if (TrapQueue.size > TRAP_QUEUE_LENGTH)
        {
              TrapQueue.size--;
              //continue;
        }
        
       // if (traptype == TRAP_SUBJECT)
       // {
            TrapQueue.value[TrapQueue.rear][0].dword = (PTR_BASE)TrapBuffer_First[NumContact];
            TrapQueue.oid[TrapQueue.rear][0] = suboid[NumContact];
            TrapQueue.trapid[TrapQueue.rear] = NumContact;
       // }
       // else if (traptype == TRAP_STATE)
       // {
            TrapQueue.value[TrapQueue.rear][1].byte = state;
            TrapQueue.oid[TrapQueue.rear][1] = stateoid[NumContact];
       // }
        
        TrapQueue.rear++;
        
        if (TrapQueue.rear > TRAP_QUEUE_LENGTH -1)
            TrapQueue.rear = 0;	
    }
}
#endif



/****************************************************************************
  Function:
    void RecordEventTime(BYTE *ptr)

  Description:
    This routine record the time of event and store the time in ptr  

  Precondition:
    None

  Parameters:
     BYTE *ptr, a pointer to a array

  Returns:
    None

  Remarks:
    None
  ***************************************************************************/
void RecordEventTime(BYTE *ptr)
{
   BYTE code;
   static char Month[12][4] = {"Jan", "Feb", "Mar", "Apr", "May", "Jun", "Jul", "Aug", "Sep", "Oct", "Nov", "Dec"};
   rtccTime     localTime;
   rtccDate     localDate;
   
   RtccGetTimeDate(&localTime, &localDate);  
   code = BCDTOBYTE(localDate.mon) - 1;
   strcpy((char *)ptr, Month[code]); 
   *(ptr+3) = 0x2e;
   
   *(ptr+4) = ((localDate.mday)>>4 & 0x0f) | 0x30;
   *(ptr+5) = ((localDate.mday) & 0x0f) | 0x30;
   *(ptr+6) = 0x2e; 
  if (!IsWrongTimeFormat(localDate.year, localDate.mday, localTime.hour, localTime.min, localTime.sec))
  {
     *ptr     = 0x20;
     *(ptr+1) = 0x20;
     *(ptr+2) = 0x20;
     *(ptr+3) = 0x20;
   
     *(ptr+4) = 0x20;
     *(ptr+5) = 0x20;
     *(ptr+6) = 0x20; 
   
   	 *(ptr+7) =  0x4e;
     *(ptr+8) =  0x2f;
   	 *(ptr+9) =  0x41;
   	 *(ptr+10) =  0x20;
     *(ptr+11) =  0x20;
     *(ptr+12) =  0x20; 
   	 *(ptr+13) =  0x20;
     *(ptr+14) =  0x20;
   	 *(ptr+15) =  0x20;
   	 *(ptr+16) =  0x20;
     *(ptr+17) =  0x20;
  }
  else {
  	 *(ptr+7) =  ((localDate.year)>>4 & 0x0f) | 0x30;
     *(ptr+8) =  ((localDate.year) & 0x0f) | 0x30;
     *(ptr+9) = 0x2c;
  	 *(ptr+10) =  ((localTime.hour)>>4 & 0x0f) | 0x30;
     *(ptr+11) =  ((localTime.hour) & 0x0f) | 0x30;
     *(ptr+12) =  0x3a; 
  	 *(ptr+13) =  ((localTime.min)>>4 & 0x0f) | 0x30;
     *(ptr+14) =  ((localTime.min) & 0x0f) | 0x30;
     *(ptr+15) =  0x3a;
     *(ptr+16) =  ((localTime.sec)>>4 & 0x0f) | 0x30;
     *(ptr+17) =  ((localTime.sec) & 0x0f) | 0x30; 
  }

   *(ptr+18) = 0x00;

}

BYTE IsWrongTimeFormat(BYTE year, BYTE day, BYTE hour, BYTE min, BYTE sec)
{
	   BYTE templ, temph;
	   temph = year>>4;
	   templ = year & 0x0f;
	   if (!(templ >= 0 && templ <=9) || !(temph >= 0 && temph <=9))
	   	  return FALSE;
     
     temph = day>>4;
	   templ = day & 0x0f;
	   if (temph>3 || templ>9 || (temph==3 && templ>=2) || day==0x00)
	   	  return FALSE;

     temph = hour>>4;
	   templ = hour & 0x0f;
	   if (temph>3 || (temph >= 2 && templ >3) || (temph<=1 && templ>9)) 
	   	  return FALSE;	
	   	  
	   temph = min>>4;
	   templ = min & 0x0f;
	   if (temph>5 || templ>9)
	   	  return FALSE;	
	   	  
	   temph = sec>>4;
	   templ = sec & 0x0f;
	   if (temph>5 || templ>9)
	   	  return FALSE;	  
}


/****************************************************************************
  Function:
    void SaveAlarmData2EEPROM(BYTE mContact)

  Description:
    This routine save event to FLASH  

  Precondition:
    None

  Parameters:
     BYTE mContact: Contact

  Returns:
    None

  Remarks:
    None
  ***************************************************************************/

void SaveAlarmData2EEPROM(BYTE mContact)
{
    DWORD LOGCONTACTADDR[MAX_CONTACT_NUM] = {LOG_NO1CONTACT_RECORD, LOG_NO2CONTACT_RECORD, LOG_NO3CONTACT_RECORD, LOG_NO4CONTACT_RECORD,
                                             LOG_NO5CONTACT_RECORD, LOG_NO6CONTACT_RECORD, LOG_NO7CONTACT_RECORD, LOG_NO8CONTACT_RECORD};
    
    
    DWORD InitADDR, ADDR, place;
  
    BYTE len = 0;
    
    //if (!IsSaveEvent)
   // 	 return;
    //calculate the place to store
     place = ContactAlarmTimes[mContact] % 10ul;
     if (place == 0ul) 
            place = 10ul;
            
     InitADDR = LOGCONTACTADDR[mContact] + (place - 1ul)* LOG_ITEM_LEN; 
     
     ADDR = InitADDR;
     
     len = strlen((char*)Contact_EventTime);

     XEEBeginWrite(ADDR);   
     XEEWriteArray(Contact_EventTime, len);
     XEEWrite1BYTE(ADDR+len, 0x00);
     
     ADDR = ADDR + LEN_DATETIME;
     
     
     XEEWrite1BYTE(ADDR, Contact_CurrState[mContact]);
     
     //XEEBeginWrite(EVENT_TIMES_ADDR + (DWORD)mContact * 2ul);
     
     //XEEWriteArray((BYTE*)&ContactAlarmTimes[mContact], sizeof(WORD));

}
/****
void SaveAlarmData2EEPROM(BYTE mContact)
{
    BYTE* LOGCONTACTADDR[MAX_CONTACT_NUM] = {mLOG_NO1CONTACT_RECORD, mLOG_NO2CONTACT_RECORD, mLOG_NO3CONTACT_RECORD, mLOG_NO4CONTACT_RECORD,
                                             mLOG_NO5CONTACT_RECORD, mLOG_NO6CONTACT_RECORD, mLOG_NO7CONTACT_RECORD, mLOG_NO8CONTACT_RECORD};
    
    
    BYTE *InitADDR, *ADDR;
    WORD  place;
  
    BYTE len = 0;
    
    
    //calculate the place to store
     place = ContactAlarmTimes[mContact] % 10ul;
     if (place == 0ul) 
            place = 10ul;
            
     InitADDR = LOGCONTACTADDR[mContact] + (place - 1ul)* LOG_ITEM_LEN; 
     
     ADDR = InitADDR;
     
     len = strlen((char*)Contact_EventTime);

     memcpy(ADDR, Contact_EventTime, len);
     //XEEBeginWrite(ADDR);   
     //XEEWriteArray(Contact_EventTime, len);
     //XEEWrite1BYTE(ADDR+len, 0x00);
     
     ADDR = ADDR + LEN_DATETIME;
     *ADDR = Contact_CurrState[mContact];
     //XEEWrite1BYTE(ADDR, Contact_CurrState[mContact]);
     
     //XEEBeginWrite(EVENT_TIMES_ADDR + (DWORD)mContact * 2ul);
     
     //XEEWriteArray((BYTE*)&ContactAlarmTimes[mContact], sizeof(WORD));

}
****/

//Set Bit
void SetBit(BYTE *a,BYTE i)
{
    *a |= (1<<i);
}

//Clear Bit
void ClearBit(BYTE *a, BYTE i)
{   
   *a &= (~(1<<i));    
}

//Judge whether a bit was set
BOOL IsSet(const BYTE a, BYTE i)
{
   if (a & (1<<i)) 
     return TRUE;
   else 
     return FALSE;
}


void CheckPowerLinkAlarm(void)
{
    if (MACIsLinked())
       RELAY_IO = 0x01; 
    else  
      {
        //if (IsEnableLinkAlarm)
             RELAY_IO = 0x00;	
      }
}



void DetectContact(void)  
{
        BYTE code;
        BYTE i;
        BOOL state, realstate;
       
        gCurrentContactState = PORTA;
        
        for (i=0; i<MAX_CONTACT_NUM; i++)
        {
        	   if (IsSet(ReverseInEEPROM.Val, i))
        	   {
        	   	    if (IsSet(gCurrentContactState,i))
        	   	    	 ClearBit(&gCurrentContactState,i);
        	   	    else 
        	   	    	 SetBit(&gCurrentContactState,i);
        	   }  
        }   
        
        code =  gCurrentContactState ^ PreviousContactState;
        
        if (!code)
            return;
        
        DelayMs(2);   
        PreviousContactState = gCurrentContactState;   

        if (IsMulticast)
        {
          MulticastSocket.IsSendEvent2Slave = TRUE; 
        }
        else 
        {
           MasterSocket.IsSendEvent2Slave = TRUE;
        }
}

void DoAddTrap2Queue(void)
{
        BYTE code;
        BYTE i;
        BOOL state, realstate;
        static DWORD INPUTTimer = 0;	
        static BYTE TrapPreviousContactState = 0xff;       
#if !defined(SNMP_TRAP_DISABLED)
        //SNMP TRAP
        if(trapInfo.table[0].Flags.bEnabled)
        {
           if (!gbResetCheckTrap  && (CLOCK - INPUTTimer < TICK_MILSECOND * 100ul))
                   return;
                   
            gbResetCheckTrap = FALSE;        
            INPUTTimer = TickGet();
            
            code = TrapPreviousContactState ^ gCurrentContactState;
            
            if (!code)
                  return;
            TrapPreviousContactState = gCurrentContactState;
            for (i=0; i<MAX_CONTACT_NUM; i++)
             {
                 if (IsSet(code, i)) 
                 {
                     state = IsSet(gCurrentContactState,i);
                     if (state)
                        realstate = 0;
                     else 
                        realstate = 1;
                     //AddTrap2Queue(i, realstate, TRAP_SUBJECT);
                     AddTrap2Queue(i, realstate); //, TRAP_STATE); 
                 }
             }
        }
        #endif		
}



void DoAddEmail2Queue(void)
{
   static DWORD INPUTTimer = 0;	
   static BYTE EmailPreviousContactState = 0xff;
   BYTE i, code, state, realstate;
   
   if(CLOCK - INPUTTimer < TICK_SECOND * 2ul)
   {
           return;
   }
   INPUTTimer = TickGet();
   
   code = EmailPreviousContactState ^ gCurrentContactState;
   
   if (!code)
           return;
           
   EmailPreviousContactState = gCurrentContactState;
   
   for (i=0; i<MAX_CONTACT_NUM; i++)
   {
       if (IsSet(ContactCtr_IsEmail.Val,i))
       {
           if (IsSet(code, i)) 
           {
               state = IsSet(gCurrentContactState,i);
               if (state)
                   realstate = 0;
               else 
                  realstate = 1;
               strcpy((char*)EmailQueue.eventtime[EmailQueue.rear],(char*)Contact_EventTime);
               AddEmail2Queue(EMAIL_CONTACT, i, realstate);
           }
       }
   }	
	
}


void DoData2EPPROM(void)
{
   static DWORD Timer = 0;	
   static BYTE EPPROMPreviousContactState = 0xff;
   BYTE i, code, state, realstate;
   
   if(CLOCK - Timer < TICK_SECOND * 2ul)
   {
           return;
   }
   Timer = CLOCK;
   
   code = EPPROMPreviousContactState ^ gCurrentContactState;
   
   if (!code)
           return;
           
   EPPROMPreviousContactState = gCurrentContactState;
   
   for (i=0; i<MAX_CONTACT_NUM; i++)
   {
       if (IsSet(code, i)) 
       {
       	  state = IsSet(gCurrentContactState,i);
       	  if (state)
       	     realstate = 0;
       	  else 
       	     realstate = 1;
       	  Contact_CurrState[i] = realstate; 
       	  RecordEventTime(Contact_EventTime);
       	  ContactAlarmTimes[i]++;
    	      SaveAlarmData2EEPROM(i);
       }
   }	
	
}


/****************************************************************************
  Function:
    void PackMsg2SocketBuffer(void)

  Description:
    Pack message to Tx buffer 

  Precondition:
    None

  Parameters:
     None

  Returns:
    None

  Remarks:
    Message Format:
    Group Number(1 BYTE)   +  Sender IP(4 Bytes) + EnableInput(1 Byte) + Contact State(1Byte) + NULL
   
***************************************************************************/
void PackMsg2SocketBuffer(void)
{
    static BYTE GroupNumber = 0x30;    //GroupNumber 30..3f;
    BYTE i, t_EnableInput;
    
    if (!(MulticastSocket.IsSendEvent2Slave || MasterSocket.IsSendEvent2Slave))
       return;
    
    SocketBuffer[0] = GroupNumber;
    
    if (!IsMulticast)
    {
    	 if (MasterSocket.IsSendEvent2Slave) 
         {
             GroupNumber++;
         }
    }
    else 
    {
       if (MulticastSocket.IsSendEvent2Slave)
           GroupNumber++;
    }
    
     
     if (GroupNumber > 0x3f)
            GroupNumber = 0x30;
     
     for (i=0; i<4; i++)
     {
    	    SocketBuffer[1+i] = AppConfig.MyIPAddr.v[i];
     }
     
     if (IsMulticast)
     {
         t_EnableInput = 0xff;  //Every Input is ENABLE if Multicast 
         
     }
     else 
     {
     	 t_EnableInput = EnableInput.Val;  
     }
    
    SocketBuffer[5] = t_EnableInput;
    /****
    for (i=0; i<8; i++)
    {
         state = IsSet(gCurrentContactState,i);
         if (state == 1)
                 state = 0;
         else if (state == 0)
                 state = 1;
         	              
         SocketBuffer[6+i] = (i+1)<<4 | state;
    }
    ****/
    
    SocketBuffer[6] = ~gCurrentContactState & 0xff;
    SocketBuffer[7] = '\0';  // Null terminate data
}


/*********************************************************************
 * Function:        void RecordConnection(void) 
 *
 * PreCondition:    None
 *
 * Input:           None
 *
 * Output:          None
 *
 * Side Effects:    None
 *
 * Overview:        Record Link status 
 *
 * Note:            None
 ********************************************************************/
void RecordConnection(void)
{
   BYTE code;
   
   code = MasterSocket.LasttimeConnection ^ MasterSocket.ValidConnection;
   MasterSocket.LasttimeConnection = MasterSocket.ValidConnection;
   if (code)
   {
   	  Connection.IP[POSITION] = 0;
   	  Connection.state[POSITION] = MasterSocket.ValidConnection;
   	  RecordEventTime(Connection.eventtime[POSITION]);
   	  Connection.recordtimes++;
   	  if (IsEnableLinkAlarm){
   	  	  if (MasterSocket.ValidConnection)
   	         AddEmail2Queue(EMAIL_LINK_UP,0,0) ;
   	      else 
   	      	 AddEmail2Queue(EMAIL_LINK_DOWN,0,0) ; 
   	  }
   }
}



/*********************************************************************
 * Function:        void DNPv3ReportIOStatus((void) 
 *
 * PreCondition:    None
 *
 * Input:           None
 *
 * Output:          None
 *
 * Side Effects:    None
 *
 * Overview:        Check Input event, and save the event along with time.
 *
 * Note:            None
 ********************************************************************/
#if defined(STACK_USE_DNPV3)
void DNPv3ReportIOStatus(void)
{
	BYTE         code0, code1, state, i;
	static DWORD INPUT_DNP_TIMER = 0;
        static BYTE  DNPv3PreviousInputState = 0xff;
        static BYTE  DNPv3PreviousRelayState = 0x00;
        
        
        rtccTime     localTime;
        rtccDate     localDate;	

        if(dnpCtr.enable)
        {
                 
                 if (CLOCK - INPUT_DNP_TIMER < TICK_MILSECOND * 1000ul)
                      return;                 
                 INPUT_DNP_TIMER = CLOCK;
                 
                 code0 = DNPv3PreviousInputState ^ CurrentInputState;
                 if (!code0)
                       return;
                       
                 RtccGetTimeDate(&localTime, &localDate);
                 
                 DNPv3PreviousInputState = CurrentInputState;
                 
                 if (dnpCtr.en_class60)
                 	  dnpCtr.class60_ready = TRUE;
                 else 
                 	  dnpCtr.class60_ready = FALSE;
                 
                 for (i=0; i<MAX_INPUT_NUM; i++)
                 {
                      if (IsSet(code0, i)) 
                      {
                          state = IsSet(CurrentInputState,i);
                          if (state)
                              dnpioStatus[i].status = 0;
                          else 
                              dnpioStatus[i].status = 1;
                              
                          dnpioStatus[i].isChange = TRUE;
                          dnpioStatus[i].index    = i;
                          
                          dnpioStatus[i].eventTime.hour = localTime.hour;
                          dnpioStatus[i].eventTime.min  = localTime.min;
                          dnpioStatus[i].eventTime.sec  = localTime.sec;
                          
                          dnpioStatus[i].eventDate.year = localDate.year;
                          dnpioStatus[i].eventDate.mon  = localDate.mon;
                          dnpioStatus[i].eventDate.mday = localDate.mday;
                      }
                 }
        } // if(dnpCtr.enable)
}
#endif


