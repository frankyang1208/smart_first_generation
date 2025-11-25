/*********************************************************************
 *
 *  Main Application Entry Point and TCP/IP Stack
 *    RLH OUTPUT DEVICE APP

 *********************************************************************
 * FileName:        main.c
 * Dependencies:    TCPIP.h
 * Processor:       PIC32
 * Compiler:        Microchip C32 v2.0 or higher
 * Company:         RLH Indursties, Inc.
 *
 * V5.36 ---- STACK_USE_MPFS support has been removed 
 *
 * Author               Date    Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Frank K. Yang	7/26/15	 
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

APP_CONFIG    AppConfig;
static unsigned short    wOriginalAppConfigChecksum;    // Checksum of the ROM defaults for AppConfig
t_bSMTPWriteEPROMSuccess bSMTPWriteEPROMSuccess;
// Declare AppConfig structure and some other supporting stack variables
BYTE          bPasswordInEPROM = FALSE;
BYTE          bNTPInEPROM[2] = {FALSE, FALSE};
BYTE          bMODBUSInEPROM = FALSE;
BYTE          bMODBUSBaseInEPROM = FALSE;
BYTE          bMODBUSBase1InEPROM = FALSE;
BYTE          IsSynEvent2Input = TRUE;
t_Relay       Relay_IsEmail;
t_Relay       RelayNameInEEPROM; 
t_Relay       RelayDesInEEPROM;
BYTE          bContactMethod[MAX_CONTACT_NUM] = {0};
BYTE          Contact_CurrState[MAX_CONTACT_NUM] = {CONTACT_STATE_OFF};
BYTE          Contact_EventTime[20];
WORD          ContactAlarmTimes[MAX_CONTACT_NUM] = {0};
t_emailqueue  EmailQueue;
t_connect     Connection;
DWORD         CLOCK = 0;
BYTE          ContactControl_Email = FALSE;   // Send email when change the contact state manually.
BYTE          StringBuffer[140]; 
BYTE          LocalBuffer[60];
BYTE          PreviousContactState = 0x00;
BYTE          CurrentContactState = 0x00;
BYTE          ManualControl[MAX_CONTACT_NUM] = {TRUE};
BYTE          SocketBuffer[15];
IP_ADDR       Listening_IP;
IP_ADDR       LeaveMulticastIP, MulticastIP;
WORD          SocketPort, MulticastPort;
BYTE          IsMulticast = FALSE;
BYTE          PreNetworking;
BYTE          IsMulticastLinked = FALSE;
BYTE          IsEnableLinkAlarm = FALSE;
BYTE          IsRetainRelayState = FALSE;
BYTE          MaxServerConnection;
BYTE          IsRxNewPacket = FALSE;
BYTE          bSocketPortSuccess = FALSE;
IP_ADDR       remoteInputIP;
t_socket      ServerSocket[MAX_CONTACT_NUM], DNPv3ServerSocket;

#if defined(STACK_USE_MODBUS_TCP_SERVER)
BYTE          EnableModBus;
#endif

#if !defined(SNMP_TRAP_DISABLED)
t_TrapQueue   TrapQueue;
BYTE          TrapBuffer[MAX_CONTACT_NUM][RELAY_NAME_LEN];
#endif

BYTE          IsEmailServerChanged=TRUE;
BYTE          IsResetAppSocket= FALSE;
BYTE          IsResetDNPSocket=FALSE;

#define TRAP_RAW_OID    0
#define TRAP_RAW_VALUE  1


void _general_exception_handler(unsigned cause, unsigned status)
{
    Nop();
    Nop();
}
    
//
// Main application entry point.
//
int main(void)
{
    static DWORD WorkLEDTimer = 0;
    IP_ADDR      mIP; 
    BYTE         cnt;
    #if defined (CONFIG_RESET_BUTTON)
    static DWORD RESETTimer = 0;
    #endif
    
    // Initialize application specific hardware
    InitializeBoard();
    // Initialize stack-related hardware components that may be 
    // required by the UART configuration routines
    TickInit();
    MPFSInit();
    // Initialize Stack and application related NV variables into AppConfig.
    InitAppConfig();
    ReadSysDataFromEPROM(); //must be front to stackInit(); because we need take the Multicast state  first
   // Initialize core stack layers (MAC, ARP, TCP, UDP) and
    // application modules (HTTP, SNMP, etc.)
    StackInit(FALSE);
    RtccInit();
    RtccWrEnable(TRUE);
    RtccEnable();
    InitListeningData(); 
    InitAppSocket();
     
    while(1)
    {
         CheckPowerLink();
        // Blink LED0 (right most one) every second.
         CLOCK = TickGet();
         if(CLOCK - WorkLEDTimer >= TICK_SECOND/2ul)
         {
               WorkLEDTimer = TickGet();
               WORKLED ^= 1;
         }
         if (!IsMulticast &&  IsSynEvent2Input)
         {
               if (IsBuiltConnection())
               {
                   LINKLED_IO = 1;            
                   RELAY_IO = 1; 
               }
               else 
               {
                   LINKLED_IO = 0;
                   if (IsEnableLinkAlarm)
                   {
                      RELAY_IO = 0;
                   }
                   if (!IsRetainRelayState)
                   {
                     for(cnt= 0; cnt<MAX_CONTACT_NUM; cnt++)
                     {
                          if (bContactMethod[cnt] == CONTACT_AUTO)
                               ClearBit(&CurrentContactState,cnt);
                     }
                   }
               }
        }
        else if (IsMulticast &&  IsSynEvent2Input) 
        {
               if (IsMulticastLinked)
               {
                   LINKLED_IO = 1;            
                   RELAY_IO = 1; 
               }
               else 
               {
                   LINKLED_IO = 0;
                   if (IsEnableLinkAlarm) 
                   {
                      RELAY_IO = 0;
                   }
                   if (!IsRetainRelayState)
                   {
                       for(cnt= 0; cnt<MAX_CONTACT_NUM; cnt++)
                       {
                           if (bContactMethod[cnt] == CONTACT_AUTO) //  && !EnableModBus && !dnpCtr.enable)
                                 ClearBit(&CurrentContactState,cnt);
                       }
                   }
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
                     //LED_PUT(0xff);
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
      
        if (IsSynEvent2Input)
        {                         
             if (IsMulticast)
             {
                #if defined(STACK_USE_IGMPV2)
                   GenericUDPMulticastServer();
                #endif
             }
             else
             { 
                GenericTCPServer();
             }
        }
        ProcessContact();  
        #if !defined(SNMP_TRAP_DISABLED)
        SNMPV2TrapApp();
        #endif
        DoAddEmail2Queue();
        DoData2EPPROM();
        SMTP();
        #if defined(STACK_USE_MODBUS_TCP_SERVER)
          if (EnableModBus)
		          MODBUSTCPServer();
	      #endif
	      RecordConnection();
	     //#if defined(STACK_USE_DNPV3)	
	     //DNPv3ReportIOStatus();
       //#endif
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
    // LEDs
    #if defined(USE_LATCH_RELAY) 
    CH0_SET_TRIS        = 0;	
    CH0_RST_TRIS	= 0;
    CH0_LED_TRIS	= 0;
    CH1_SET_TRIS	= 0;
    CH1_RST_TRIS	= 0;
    CH1_LED_TRIS	= 0;
    CH2_SET_TRIS	= 0;
    CH2_RST_TRIS	= 0;
    CH2_LED_TRIS	= 0;
    CH3_SET_TRIS	= 0;
    CH3_RST_TRIS	= 0;
    CH3_LED_TRIS	= 0;
    #else
    CH0_TRIS = 0;
    CH1_TRIS = 0;
    CH2_TRIS = 0;
    CH3_TRIS = 0;
    CH0_LED_TRIS = 0;
    CH1_LED_TRIS = 0;
    CH2_LED_TRIS = 0;
    CH3_LED_TRIS = 0;
    #endif

    WORKLED_TRIS = 0;
    DC1_TRIS = 1;   
    DC2_TRIS = 1;
    RELAY_TRIS = 0;  //POWER CONTACT
    LINKLED_TRIS = 0;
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
    CH0_LED_IO = 0;
    CH1_LED_IO = 0;
    CH2_LED_IO = 0;
    CH3_LED_IO = 0;
    #ifndef USE_LATCH_RELAY     
    LED_PUT(0x00);
    #endif    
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
                if(vNeedToSaveDefaults)
                {
                    while(1);
                }
                // Set flag and restart loop to load ROM defaults and save them
                vNeedToSaveDefaults = 1;
                continue;
            }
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
      #if !defined(SNMP_TRAP_DISABLED) 
      InitTrapData(); 
      #endif
      #if defined(STACK_USE_DNPV3) 
      InitDNPv3Data();
      #endif 
      //InitListeningData(); 
      InitContactData();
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
      BYTE SuccEmailFlag[MAX_OUTPUT_NUM], SuccConFlag[MAX_OUTPUT_NUM], SuccName[MAX_OUTPUT_NUM];
      static DWORD MSG[MAX_OUTPUT_NUM] = {NO1_RELAY_NAME, NO2_RELAY_NAME, NO3_RELAY_NAME, NO4_RELAY_NAME};
       
      RelayDesInEEPROM.Val = 0x00;
      Relay_IsEmail.Val = 0x00;
      RelayNameInEEPROM.Val = 0x00;
      
      XEEReadArray(RELAY_ISEMAIL, SuccEmailFlag, MAX_OUTPUT_NUM); 
      XEEReadArray(RELAY_DES_SUCCESS, SuccConFlag, MAX_OUTPUT_NUM);
      XEEReadArray(RELAY_NAME_SUCCESS, SuccName, MAX_OUTPUT_NUM);
      XEEReadArray(CONTACT_METHOD_ADDR, bContactMethod, MAX_OUTPUT_NUM);

      for (k=0 ; k<MAX_CONTACT_NUM; k++)
      {
	         if (SuccEmailFlag[k])
           {
	           SetBit(&Relay_IsEmail.Val, k);
           }
           if (SuccConFlag[k])
           {
           	 SetBit(&RelayDesInEEPROM.Val, k);
           }
           
           if (SuccName[k])
           {
           	  SetBit(&RelayNameInEEPROM.Val, k);
           	  XEEReadStr2Buffer(MSG[k], TrapBuffer[k], &wLen);
           }
	         
	         if (bContactMethod[k] == CONTACT_CTR_ON)
	         {
	              SetBit(&CurrentContactState, k);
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
void InitListeningData(void)
{
    BYTE wLen;
    BYTE SuccFlag[2];
    
    XEEReadArray(LISTENING_IP_SUCCESS, SuccFlag, 2); 
    if (SuccFlag[0])
    {
        	XEEReadArray(LISTENING_IP_ADDR, (BYTE*)&Listening_IP, sizeof(IP_ADDR));
        	if (Listening_IP.Val == 0x0000ul)
        	    MaxServerConnection = MAX_CONTACT_NUM;
        	else 
        	    MaxServerConnection = 1;
    }
    else 
    {
    	   Listening_IP.Val = 0x1002a8c0;  // 192.168.2.16
    	   MaxServerConnection = 1;
    }
    if (SuccFlag[1])
    {
         XEEReadArray(LISTENING_IP_ADDR + 4ul, (BYTE*)&MulticastIP, sizeof(IP_ADDR));
    }
    else 
    {
    	   MulticastIP.Val = 0x020101e4;  // 228.1.1.2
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
    
    IsSynEvent2Input =  XEERead1BYTE(SYN_EVENT_ADDR);
    if (IsSynEvent2Input!=0 && IsSynEvent2Input!=1)
    	{
    		  XEEWrite1BYTE(SYN_EVENT_ADDR, 0x01);
    		  IsSynEvent2Input = 1;
    	}
    IsEnableLinkAlarm = XEERead1BYTE(ENABLE_LINKALARM_ADDR);
    IsRetainRelayState = XEERead1BYTE(ENABLE_RETAINRELAY_ADDR);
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
         
      i = XEERead1BYTE(MODBUS_BASE1_IN);
      if (i){
      	  XEEReadStr2Buffer(MODBUS_BASE1_ADDR, StringBuffer, &wLen);
          MODBUS_Base1 = (WORD)atol((char*)StringBuffer);
          bMODBUSBase1InEPROM = TRUE;
      }
      else 
         MODBUS_Base1 = 0;	     
      
      wLen = XEERead1BYTE(MODBUS_LEN_ADDR); 
      if (wLen > 4 || wLen < 1)
      {
      	  MODBUS_len = 4;
      	  XEEWrite1BYTE(MODBUS_LEN_ADDR, 0x4); 
      }
      else 
      	 MODBUS_len = wLen;
      	  
      wLen = XEERead1BYTE(MODBUS_LEN1_ADDR); 
      if (wLen > 4 || wLen < 1)
      {
      	  MODBUS_len1 = 4;
      	  XEEWrite1BYTE(MODBUS_LEN1_ADDR, 0x4); 
      }
      else 
      	 MODBUS_len1 = wLen;	 
	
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
    
    //for(i=0;i<2; i++)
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
    gSnmpv3TrapConfigData[0].securityModelType = (STD_BASED_SNMP_SECURITY_MODEL)2;
    gSnmpv3TrapConfigData[0].messageProcessingModelType = SNMPV2C_MSG_PROCESSING_MODEL;
    //for(i=0; i<2; i++)
    {
      TrapQueue.rear = 0;
      TrapQueue.front = 0;
      TrapQueue.size = 0;		
    }
}
#endif



void InitAppSocket(void)
{
	BYTE i;
  for (i=0; i<MaxServerConnection; i++)
  {
      //ServerSocket[i].IsSendEvent2Slave = TRUE;
      ServerSocket[i].TCPServerState = SM_HOME;
      ServerSocket[i].LasttimeConnection = TRUE;
      ServerSocket[i].ValidConnection = FALSE;
      ServerSocket[i].Socket = INVALID_SOCKET;
      ServerSocket[i].IsBuildConnection = FALSE;
  }
  ServerSocket[8].IsBuildConnection = FALSE;
}


void ResetAppSocket(void)
{
	  BYTE i;
    for (i=0; i<8; i++)
    {
        if (ServerSocket[i].Socket != INVALID_SOCKET)
        {
            TCPClose(ServerSocket[i].Socket);
        }
        ServerSocket[i].TCPServerState = SM_HOME;
        ServerSocket[i].LasttimeConnection = TRUE;
        ServerSocket[i].ValidConnection = FALSE;
        ServerSocket[i].Socket = INVALID_SOCKET;
        ServerSocket[i].IsBuildConnection = FALSE;
    }	
}

void AddEmail2Queue(BYTE EmailType, BYTE NumberContact, BYTE state, IP_ADDR mIP)
{
      EmailQueue.size++;
      if (EmailQueue.size > QUEUE_LENGTH)
      {
            EmailQueue.size--;
            return;
      }
      RecordEventTime(EmailQueue.eventtime[EmailQueue.rear]);
      
      if (EmailType == EMAIL_RELAY)
      {   
         EmailQueue.list[EmailQueue.rear] = NumberContact; 
         EmailQueue.type[EmailQueue.rear] = EmailType;
         EmailQueue.state[EmailQueue.rear] = state;
         EmailQueue.method[EmailQueue.rear] = bContactMethod[NumberContact];
         EmailQueue.IP[EmailQueue.rear] = mIP;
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
      SNMP_ID nameoid[MAX_OUTPUT_NUM] = {R1NAME, R2NAME, R3NAME, R4NAME};
      SNMP_ID stateoid[MAX_OUTPUT_NUM] = {R1S, R2S, R3S, R4S};
      BYTE i;
      
     // for (i=0; i<2; i++) 
      {  
        TrapQueue.size++;
        if (TrapQueue.size > TRAP_QUEUE_LENGTH)
        {
              TrapQueue.size--;
              //continue;
        }
        //if (traptype == TRAP_SUBJECT)
        //{
            //if (i==0) 
            //{
                TrapQueue.value[TrapQueue.rear][0].dword = (PTR_BASE)TrapBuffer[NumContact];
            //}
            /***
            else 
            {
                TrapQueue[i].value[TrapQueue[i].rear].dword = (PTR_BASE)TrapBuffer_Second[NumContact];
            }
            **/
            TrapQueue.oid[TrapQueue.rear][0] = nameoid[NumContact];
        //}
        //else if (traptype == TRAP_STATE)
        //{
            TrapQueue.value[TrapQueue.rear][1].byte = state;
            TrapQueue.oid[TrapQueue.rear][1] = stateoid[NumContact];
            TrapQueue.trapid[TrapQueue.rear] = NumContact;
        //}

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
	   templ = year>>4;
	   temph = year & 0x0f;
	   if (!(templ >= 0 && templ <=9) || !(temph >= 0 && temph <=9))
	   	  return FALSE;
     
     temph = day>>4;
	   templ = day & 0x0f;
	   if (temph>3 || templ>9 || (temph==3 && templ>=2) || day==0x00)
	   	  return FALSE;

     temph = hour>>4;
	   templ = hour & 0x0f;
	   if ((temph >= 2 && templ >3) || (temph<=1 && templ>9)) 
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



void SaveAlarmData2EEPROM(BYTE mContact, IP_ADDR mIP)
{
    DWORD LOGCONTACTADDR[MAX_CONTACT_NUM] = {LOG_NO1CONTACT_RECORD, LOG_NO2CONTACT_RECORD, LOG_NO3CONTACT_RECORD, LOG_NO4CONTACT_RECORD};
                                             //LOG_NO5CONTACT_RECORD, LOG_NO6CONTACT_RECORD, LOG_NO7CONTACT_RECORD, LOG_NO8CONTACT_RECORD};
    
    //BYTE FlashBuffer[7];
    DWORD InitADDR, ADDR, place;
    BYTE len = 0;
    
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
     
     if (!ManualControl[mContact])  //Auto
     {
          XEEWrite1BYTE(ADDR + 1, 1);  
          XEEWrite1BYTE(ADDR + 2, mIP.v[0]);
          XEEWrite1BYTE(ADDR + 3, mIP.v[1]);
          XEEWrite1BYTE(ADDR + 4, mIP.v[2]);
          XEEWrite1BYTE(ADDR + 5, mIP.v[3]);
          XEEWrite1BYTE(ADDR + 6, 0);
     }
     else if (ManualControl[mContact])
     { 
          XEEWrite1BYTE(ADDR + 1, 0);  //manual 
     }
}

/***
void SaveAlarmData2EEPROM(BYTE mContact, IP_ADDR mIP)
{
    BYTE *LOGCONTACTADDR[MAX_CONTACT_NUM] = {mLOG_NO1CONTACT_RECORD, mLOG_NO2CONTACT_RECORD, mLOG_NO3CONTACT_RECORD, mLOG_NO4CONTACT_RECORD};
                                             //mLOG_NO5CONTACT_RECORD, mLOG_NO6CONTACT_RECORD, mLOG_NO7CONTACT_RECORD, mLOG_NO8CONTACT_RECORD};
    
    //BYTE FlashBuffer[7];
    BYTE *InitADDR, *ADDR;
    DWORD  place;
  
    BYTE len = 0;
    
    
    //calculate the place to store
     place = ContactAlarmTimes[mContact] % 10ul;
     if (place == 0ul) 
            place = 10ul;
            
     InitADDR = LOGCONTACTADDR[mContact] + (place - 1ul)* LOG_ITEM_LEN; 
     
     ADDR = InitADDR;
     
     len = strlen((char*)Contact_EventTime);

     memcpy(ADDR,Contact_EventTime,len);
     //XEEBeginWrite(ADDR);   
     //XEEWriteArray(Contact_EventTime, len);
     
     *(ADDR+len) = 0x00;
     //XEEWrite1BYTE(ADDR+len, 0x00);
     
     ADDR = ADDR + LEN_DATETIME;
     
     *ADDR = Contact_CurrState[mContact];
     //XEEWrite1BYTE(ADDR, Contact_CurrState[mContact]);
     
     if (!ManualControl[mContact])  //Auto
     {
          *(ADDR + 1) = 1;
          *(ADDR + 2) = mIP.v[0];
          *(ADDR + 3) = mIP.v[1];
          *(ADDR + 4) = mIP.v[2];
          *(ADDR + 5) = mIP.v[3];
          *(ADDR + 6) = 0;
     }
     else if (ManualControl[mContact])
     { 
          *(ADDR + 1) = 0;  //manual 
     }
}
****/
void SetBit(BYTE *a,BYTE i)
{
    *a |= (1<<i);
}

void ClearBit(BYTE *a, BYTE i)
{   
   *a &= (~(1<<i));    
}

BYTE IsSet(const BYTE a, BYTE i)
{
   if (a & (1<<i)) 
     return TRUE;
   else 
     return FALSE;
}


void CheckPowerLink(void)
{
    BYTE i;
    if (MACIsLinked())
       RELAY_IO = 1; 
    else 
    { 
       //if (IsEnableLinkAlarm)
          RELAY_IO = 0;
       //AddEmail2Queue(EMAIL_LINK_DOWN, 0, 0, 0);
       if (!IsRetainRelayState)
       {
          for(i=0; i<MAX_CONTACT_NUM; i++)
   	      {
   	      	  if (bContactMethod[i] == CONTACT_CTR_AUTO) 
   	      	  {
   	      	  	ClearBit(&CurrentContactState,i);
   	      	  }//  CurrentContactState = 0;  // return the default output state
   	      }  
       }  
    }
}


/*********************************************************************
 * Function:        void ProcessContact(void)
 *
 * PreCondition:    None
 *
 * Input:           None
 *
 * Output:          None
 *
 * Side Effects:    None
 *
 * Overview:        Processes imcoming data, then control the relay outputs, 
 *                  save the event to Trap queue which is controlled by trap fuction
 *
 * Note:            None
 ********************************************************************/
void ProcessContact(void)
{
   BYTE code;
   BYTE i;
   BOOL state;
   #if !defined(SNMP_TRAP_DISABLED)   
   static DWORD INPUTTimer = 0;	
   static BYTE TrapPreviousContactState = 0x00;
   #endif   

   if (IsRxNewPacket)
   {
         IsRxNewPacket = FALSE;
         PostRxMessage(&remoteInputIP);
   }

   code = CurrentContactState ^ PreviousContactState;
   if (code == 0) 
      return;
   #if defined(STACK_USE_DNPV3) 
   if (dnpCtr.en_class60)
    	  dnpCtr.class60_ready = TRUE;
   else 
    	  dnpCtr.class60_ready = FALSE;
   //dnpCtr.class60_ready = TRUE; 
   #endif  
   ContactControl(CurrentContactState);
   RecordEventTime(Contact_EventTime);
   PreviousContactState = CurrentContactState;
   #if !defined(SNMP_TRAP_DISABLED)   
   //SNMP TRAP
   if(trapInfo.table[0].Flags.bEnabled)
   {
       code = TrapPreviousContactState ^ CurrentContactState;
       if (!code)
           return;
       TrapPreviousContactState = CurrentContactState;
       for (i=0; i<MAX_CONTACT_NUM; i++)
        {
            if (IsSet(code, i)) 
            {
                state = IsSet(CurrentContactState,i);
                AddTrap2Queue(i, state); //, TRAP_SUBJECT);
                //AddTrap2Queue(i, state, TRAP_STATE); 
            }
        }
   }	
   #endif   
   
}

/*********************************************************************
 * Function:        void DoAddEmail2Queue(void) 
 *
 * PreCondition:    None
 *
 * Input:           None
 *
 * Output:          None
 *
 * Side Effects:    None
 *
 * Overview:        Every 2 seconds, Check Input event, and send out an email.
 *
 * Note:            None
 ********************************************************************/
#if defined(STACK_USE_SMTP_CLIENT)
void DoAddEmail2Queue(void)
{
   static DWORD Timer = 0;	
   static BYTE EmailPreviousRelayState = 0x00;
   BYTE i, isrelaychanged, state;
   static IP_ADDR RemoteIP;
   
   if(TickGet() - Timer < TICK_SECOND * 3ul)
   {
       return;
   }
   Timer = TickGet();
   isrelaychanged = EmailPreviousRelayState ^ CurrentContactState;
   RemoteIP.Val = remoteInputIP.Val;
   if (isrelaychanged)
   {
   	  EmailPreviousRelayState = CurrentContactState;
      for (i=0; i<MAX_CONTACT_NUM; i++)
      {
          if (IsSet(Relay_IsEmail.Val,i))
          {
              if (IsSet(isrelaychanged, i)) 
              {
                  state = IsSet(CurrentContactState,i);
                  //strcpy((char*)EmailQueue.eventtime[EmailQueue.rear],(char*)Contact_EventTime);
                  AddEmail2Queue(EMAIL_RELAY, i, state,RemoteIP);
              }
          }
      }	
   }
}
#endif

/*********************************************************************
 * Function:        void DoData2EPPROM(void)
 *
 * PreCondition:    None
 *
 * Input:           None
 *
 * Output:          None
 *
 * Side Effects:    None
 *
 * Overview:        save the event to EEPROM.
 *
 * Note:            None
 ********************************************************************/
void DoData2EPPROM(void)
{
   static DWORD Timer = 0;	
   static BYTE EPPROMPreviousContactState = 0x00;
   BYTE i, code, state;
   static IP_ADDR PreRemoteIP;
   
   if((CLOCK - Timer < TICK_SECOND * 2ul) && (PreRemoteIP.Val == remoteInputIP.Val))
           return;
   Timer = CLOCK;
   code = EPPROMPreviousContactState ^ CurrentContactState;
   
   if (!code)
           return;
   EPPROMPreviousContactState = CurrentContactState;
   PreRemoteIP.Val = remoteInputIP.Val;
   for (i=0; i<MAX_CONTACT_NUM; i++)
   {
         if (IsSet(code,i))
         {
               state = IsSet(CurrentContactState,i);
               Contact_CurrState[i] = state;
              // if ((bContactMethod[i] != CONTACT_CTR_AUTO) && (ManualControl[i]) && IsSet(Relay_IsEmail.Val,i))
              // {
              //         AddEmail2Queue(EMAIL_CONTROL, i, state, remoteInputIP);
              // } 
               ContactAlarmTimes[i]++;
               SaveAlarmData2EEPROM(i, remoteInputIP);
               ManualControl[i] = FALSE;
         }
   }
}

/*********************************************************************
 * Function:        void PostRxMessage(IP_ADDR *SourceIP)
 *
 * PreCondition:    None
 *
 * Input:           None
 *
 * Output:          None
 *
 * Side Effects:    None
 *
 * Overview:        This function starts to analyze the message after receive it 
 *
 * Note:            None
 ********************************************************************/
void PostRxMessage(IP_ADDR *SourceIP)  
{
      BYTE i, state;
      BYTE t_CurrentContactState;

      BYTE remoteEnableInput, remoteInputState;
      
     t_CurrentContactState = CurrentContactState;
     
     for (i=0; i<4; i++)
     {
        SourceIP->v[i] = SocketBuffer[1+i];
     }
     remoteInputState = SocketBuffer[6];
     remoteEnableInput = SocketBuffer[5];	
     for (i=0; i<MAX_CONTACT_NUM; i++)
     {
      	if (bContactMethod[i] == CONTACT_CTR_AUTO)
     	  {
             if (IsSet(remoteEnableInput,i))
      	     {
      	         state = IsSet(remoteInputState, i);
                 if (state)
                     SetBit(&t_CurrentContactState,i);
                 else 
      	             ClearBit(&t_CurrentContactState,i);
      	     }
      	}
     }
     CurrentContactState = t_CurrentContactState;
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
 * Overview:        Record the connection status along with time.
 *
 * Note:            None
 ********************************************************************/
void RecordConnection(void)
{
   BYTE code;
   IP_ADDR mIP;
   static BYTE currentConnection = 0;
   static BYTE preConnection = 0;
   //if (MaxServerConnection != 1)
   //    return;
   if (IsBuiltConnection())
   	  currentConnection = TRUE;
   else 
   	  currentConnection = FALSE;
   code = currentConnection ^ preConnection;
   
   if (code)
   {
   	  Connection.IP[POSITION] = 0;
   	  Connection.state[POSITION] = currentConnection;
   	  RecordEventTime(Connection.eventtime[POSITION]);
   	  Connection.recordtimes++;
   	  if (IsEnableLinkAlarm){
          if (currentConnection)
             AddEmail2Queue(EMAIL_LINK_UP,0,0,mIP) ;
          else 
          	 AddEmail2Queue(EMAIL_LINK_DOWN,0,0,mIP) ; 
      }
   }
   preConnection = currentConnection;
   if (!currentConnection || !IsSynEvent2Input)
   {
   		 LINKLED_IO = 0;            
       RELAY_IO = 0; 
   }	
}


/*********************************************************************
 * Function:        void ContactControl(BYTE state)
 *
 * PreCondition:    None
 *
 * Input:           state: On or Off
 *
 * Output:          None
 *
 * Side Effects:    None
 *
 * Overview:        This function starts to perform the actual relay control
 *
 * Note:            None
 ********************************************************************/
void ContactControl(BYTE state)
{
    BYTE temp;

    #if defined(USE_LATCH_RELAY)    
    temp = state & BIT_0;
    if (temp)
    {
      	   CH0_SET_IO = 1;
      	   CH0_RST_IO = 0;
      	   CH0_LED_IO = 1;
    }
    else 
    { 
    	    CH0_SET_IO = 0;
      	  CH0_RST_IO = 1;
      	  CH0_LED_IO = 0;
    }

    temp = state & BIT_1;
    if (temp)
    {
      	   CH1_SET_IO = 1;
      	   CH1_RST_IO = 0;
      	   CH1_LED_IO = 1;
    }
    else 
    { 
    	    CH1_SET_IO = 0;
      	  CH1_RST_IO = 1;
      	  CH1_LED_IO = 0;
    }
    
    temp = state & BIT_2;
    if (temp)
    {
      	   CH2_SET_IO = 1;
      	   CH2_RST_IO = 0;
      	   CH2_LED_IO = 1;
    }
    else 
    { 
    	    CH2_SET_IO = 0;
      	  CH2_RST_IO = 1;
      	  CH2_LED_IO = 0;
    }

    temp = state & BIT_3;
    if (temp)
    {
      	   CH3_SET_IO = 1;
      	   CH3_RST_IO = 0;
      	   CH3_LED_IO = 1;
    }
    else 
    { 
    	    CH3_SET_IO = 0;
      	  CH3_RST_IO = 1;
      	  CH3_LED_IO = 0;
    }
    #else

    temp = state & BIT_0;
    if (temp)
      	  CH0_LED_IO = 1;
    else 
      	  CH0_LED_IO = 0;
      	  
    temp = state & BIT_1;
    if (temp)
      	  CH1_LED_IO = 1;
    else 
      	  CH1_LED_IO = 0;

    temp = state & BIT_2;
    if (temp)
      	  CH2_LED_IO = 1;
    else 
      	  CH2_LED_IO = 0;
      	  
    temp = state & BIT_3;
    if (temp)
      	  CH3_LED_IO = 1;
    else 
      	  CH3_LED_IO = 0;      	  

    LED_PUT(state); 
    #endif       

}

/*********************************************************************
 * Function:        BYTE IsBuiltConnection(void)
 *
 * PreCondition:    None
 *
 * Input:           None
 *
 * Output:          TRUE/FALSE
 *
 * Side Effects:    None
 *
 * Overview:        Call this function to determine if the connection(s) built between 
 *                  inputs and outputs.
 * Note:            None
 ********************************************************************/
BYTE IsBuiltConnection(void)
{
	if ((MaxServerConnection == 1 && ServerSocket[0].ValidConnection) ||
     (MaxServerConnection == MAX_CONTACT_NUM && (ServerSocket[0].ValidConnection || 
                                             ServerSocket[1].ValidConnection ||
                                             ServerSocket[2].ValidConnection ||
                                             ServerSocket[3].ValidConnection)))
     return TRUE;
   else 
   	 return FALSE;
	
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
 /****
//void DNPv3ReportIOStatus(void)
{
	BYTE        code0, code1, state, i;
        static BYTE DNPv3PreviousInputState = 0x0f;
        static BYTE DNPv3PreviousRelayState = 0x00;
        
        
        rtccTime     localTime;
        rtccDate     localDate;	

        if(dnpCtr.enable)
        {
                 code0 = DNPv3PreviousInputState ^ CurrentInputState;
                 if (!code0)
                       return;
                       
                 RtccGetTimeDate(&localTime, &localDate);
                 
                 DNPv3PreviousInputState = CurrentInputState;
                 
                 dnpCtr.class60_ready = TRUE;
                 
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
****/


void test()
{
	 BYTE tempout[200];
	 BYTE printbuff[200];
	 BOOL k;
	 BYTE tempOID[] = {"1.3.148.25.16.*.148999"};
	 BYTE tempin[]={9,1,3,0x30,0x19,0x10,0x2a,0x8c,0xa6,0x5e};
	 
	 while(1)
	 {
	   k = ParseTrapRawData(TRAP_RAW_OID, tempOID, tempout);
	   PrintOID(TRAP_RAW_OID, tempout, printbuff);
	 }
	 
	
	
}

BOOL ParseTrapRawData(BYTE t_data, const BYTE ibuff[], BYTE *obuff) 
{	
	 WORD index = 0;
	 BYTE indexi= 0;
	 DWORD tempdata;
	 BYTE len = 0, oidlen=1;
	 char tempBuff[10];
	 
	 //obuff++;
	 
	 if (t_data==TRAP_RAW_OID)  //it is a OID string
	 {
	    	  do
	    	  {
             if (ibuff[indexi] != '.') //only accept digital(0x30 ~ 0x39)
             {
                 if (isdigit(ibuff[indexi]))
                 {
                     if (ibuff[indexi+1] == '*')
                     	  return FALSE;
                     else if (ibuff[indexi+1] == '.' || ibuff[indexi+1] == '\0')	
                     {
                     	  tempBuff[index++] = ibuff[indexi];
                     	  tempBuff[index] = '\0';
	    	                tempdata = atol(tempBuff);
	    	                if (tempdata>127)
	    	                {	
	    	                   BasicEncodingRule_Single_Data(tempdata, obuff+oidlen, &len);
	    	                   oidlen = oidlen + len;
	    	                }
	    	                else 
	    	                {
	    	                	 *(obuff+oidlen) = tempdata;
	    	                	 oidlen++;
	    	                }
	    	                index = 0;
	    	                if (ibuff[indexi+1] == '\0')
	    	                	   *obuff = --oidlen;
                     }
                     else if (isdigit(ibuff[indexi+1]))
                     	  tempBuff[index++] = ibuff[indexi];
                     else 
                     	  return FALSE;
                     	    
                 }
                 else if (ibuff[indexi] == '*')
                 {
                 	   if (ibuff[indexi+1] != '.' && ibuff[indexi+1] != '\0')
                 	   	   return FALSE;    //Only one '*' is ok, otherwise it is a bad OID 
                 	   	   
                 	   obuff[oidlen++] = '*'; 
                 	   if (ibuff[indexi+1] == '\0')
                 	   	  *obuff = --oidlen;
                 }
                 else
                 	   return FALSE;   //bad OID
             }
             else if (ibuff[indexi] == '.')
             {         
             		 if (indexi == 0 ||   //The 1st can not be a '.'
                     (!isdigit(ibuff[indexi+1]) && ibuff[indexi+1] != '*'))   //next character is not a digit or a '*', then it is a bad OID
             		   return FALSE;    //bad OID          
             }
             indexi++;
	    	  } while (ibuff[indexi] != '\0');
	    	  
	 }	
	 else if (t_data==TRAP_RAW_VALUE) //it is a value (normally it is an integer data)
	 {
	 		   do
	 		   {
	 		   	  if (!isdigit(ibuff[indexi++]))
	 		   	  	 return FALSE;
	 		   }  while(ibuff[indexi++]!= '\0' );
	 		   tempdata = atol(ibuff);
	 		   if (tempdata>127)
	    	     BasicEncodingRule_Single_Data(tempdata, obuff+1, &len);
	    	 else 
	    	 	   *(obuff+1) = tempdata;
	    	 *obuff = len;
	 }
	 
	 return TRUE;
}

//BER的数据都由三个域构成:标识域(tag)+长度域(length)+值域(value)。简称TLV格式。
//在ASN.1中，也称为Identifier-length-content(ILC).
//(1) subidentifier::= {leadingbyte}* lastbyte     
//(2) leadingbyte::=1 7bitvalue       
//(3) lastbyte::=0 7bitvalue  
void BasicEncodingRule_Single_Data(DWORD idata, BYTE *oid, BYTE *datalen)
{
	BYTE tempOidlen = 0;
	BYTE adjustedOID[10];
	DWORD d;
	BYTE toidlen = 0;
	d = idata; 
	do
  {
      if ( d > 127 )
      {
          if ( tempOidlen == 0 )
              adjustedOID[tempOidlen] = (BYTE)(d % 128);
          else
              adjustedOID[tempOidlen] = (BYTE)((d % 128) + 0x80);
          tempOidlen++;
      }
      else
          adjustedOID[tempOidlen++] = (BYTE)(d + 0x80);

      d = d / 128;
  } while( d > 0 );
  
  *datalen = tempOidlen;
  while( tempOidlen > 0 )
     oid[toidlen++] = adjustedOID[--tempOidlen];
}


void PrintOID(BYTE type, const BYTE ibuff[], BYTE *obuff)
{
	int len;
	BYTE temp;
	BYTE strtemp[20];
	BYTE index=1;
	DWORD real;

	len = ibuff[0];
	*obuff = '\0';
	
	if (type==TRAP_RAW_OID)  //it is a OID string
	{
	    while(len>0)
	    {
	    	  temp = ibuff[index];
	    	  if (ibuff[index] != '*')
	    	  {
	    	      if (ibuff[index]<128)
	    	      {
	    	         uitoa(ibuff[index], strtemp);
	    	         strcat(obuff,strtemp);
	    	      	 len--;
	    	         if (len !=0)
	    	         {
	    	      	     strcat(obuff,".");
	    	      	     index++; 
	    	      	 }
	    	      }
	    	      else 
	    	      {
	    	      	  real = 0;
	    	      	  do
	    	      	  {
	    	      	  	 temp = ibuff[index];
	    	      	  	 real = (real + (ibuff[index] & 0x7f)) * 128; 
	    	      	  	 index++; 
	    	      	  	 len--;
	    	      	  } while(ibuff[index]>=128);
	    	      	  
	    	      	  real = real + ibuff[index];
	    	      	  
	    	      	  ultoa(real, strtemp);
	    	      	  strcat(obuff,strtemp);
	    	      	  len--;
	    	      	  if (len !=0)
	    	      	  {
	    	      	     strcat(obuff,".");
	    	      	     index++; 
	    	      	  }
	    	      }
	    	  }
	    	  else 
	    	  {
	    	  		 strcat(obuff,"*");
	    	       len--;
	    	  		 if (len !=0)
	    	       {
	    	      	   strcat(obuff,".");
	    	      	   index++; 
	    	       }
	    	  }
	    }
	}
	else if  (type==TRAP_RAW_VALUE) //it is a value (normally it is an integer data) 
	{
			 real = 0;
	     while(ibuff[index]>=128)
	     {
	     	 real = (real + ibuff[index] & 0x7f) * 128; 
	     	 index++; 
	     	 len--;
	     } 
	     real = real + ibuff[index];
	     uitoa(real, strtemp);
	     strcat(obuff,strtemp);
	} 
}




