/*********************************************************************
 *
 *  Main Application Entry Point and TCP/IP Stack
 *   RLH Smart Series Union(Input & Output) Device
 *
 *********************************************************************
 * FileName:        main.c
 * Dependencies:    TCPIP.h
 * Processor:       PIC24
 * Compiler:        Microchip C30 v3.36 or higher
 * Company:         RLH Indursties, Inc.
 *
 *
 * Author               Date                   Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Frank K. Yang	    4/18/2014 	 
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
//#include "TCPIP_Stack/dnpv3.h"

// Declare AppConfig structure and some other supporting stack variables
APP_CONFIG AppConfig;

static unsigned short wOriginalAppConfigChecksum;    // Checksum of the ROM defaults for AppConfig

#if defined(STACK_USE_SMTP_CLIENT)
t_bSMTPWriteEPROMSuccess bSMTPWriteEPROMSuccess;
t_emailqueue  EmailQueue;
t_Input       Input_IsEmail;
#endif
BYTE          bPasswordInEPROM = FALSE;
BYTE          bNTPInEPROM[2] = {FALSE, FALSE};


t_Input       InputMsgInEEPROM;
t_Input       SubjectInEEPROM;
t_Input       ReverseInEEPROM;

t_Relay       Relay_IsEmail;
t_Relay       RelayNameInEEPROM; 
t_Relay       RelayDesInEEPROM; 
BYTE          bContactMethod[4] = {0};
BYTE          ManualControl[4] = {TRUE};
BYTE          Contact_CurrState[MAX_CONTACT_NUM] = {CONTACT_STATE_OFF};
BYTE          Contact_EventTime[20];
WORD          ContactAlarmTimes[MAX_CONTACT_NUM] = {0};
t_connect     Connection;
DWORD         CLOCK = 0;
BYTE          PreviousInputState = 0x0f;
BYTE          CurrentInputState = 0x0f;
BYTE          PreviousOutputState = 0x00;
BYTE          CurrentOutputState = 0x00;
BYTE          TxBuffer[10];
BYTE          RxBuffer[10];
BYTE          StringBuffer[185]; 
BYTE          LocalBuffer[60];
//IP_ADDR Receiver_IP[2];
DWORD_VAL     Receiver_IP[2];
WORD          SocketPort[2];

#if defined(STACK_USE_IGMPV2)
IP_ADDR       LeaveMulticastIP;
BYTE          IsMulticast = FALSE;
BYTE          MulticastDevice;
BYTE          PreNetworking;
BYTE          IsMulticastLinked = FALSE;
BYTE          Multicast_IsBuildConnection = FALSE;
BYTE          Multicast_IsSendEvent2Slave = FALSE;
#endif
BYTE          IsEnableLinkAlarm = FALSE;
BYTE          IsRetainRelayState = FALSE;

t_server_socket ServerSocket, DNPv3ServerSocket;
t_client_socket ClientSocket;

BYTE          bSocketPortSuccess = FALSE;
BYTE          IsEmailServerChanged=TRUE;
BYTE          IsResetDNPSocket=FALSE;

#if defined(STACK_USE_MODBUS_TCP_SERVER)
BYTE          EnableModBus;
BYTE          bMODBUSInEPROM = FALSE;
BYTE          bMODBUSBaseInEPROM = FALSE;
BYTE          bMODBUSBase1InEPROM = FALSE;
BYTE          bMODBUSBase2InEPROM = FALSE;
#endif
static unsigned short wOriginalAppConfigChecksum;    // Checksum of the ROM defaults for AppConfig

#if !defined(SNMP_TRAP_DISABLED)
t_TrapQueue   TrapQueue;
BOOL          gbResetCheckTrap = TRUE;
BYTE          TrapBuffer[MAX_CONTACT_NUM][TRAP_SUBJECT_LEN];
#endif
/****
BYTE          mLOG_NO1INPUT_RECORD[300] = {0x30};
BYTE          mLOG_NO2INPUT_RECORD[300] = {0x30}; 
BYTE          mLOG_NO3INPUT_RECORD[300] = {0x30}; 
BYTE          mLOG_NO4INPUT_RECORD[300] = {0x30}; 
BYTE          mLOG_NO1OUTPUT_RECORD[300] = {0x30}; 
BYTE          mLOG_NO2OUTPUT_RECORD[300] = {0x30}; 
BYTE          mLOG_NO3OUTPUT_RECORD[300] = {0x30}; 
BYTE          mLOG_NO4OUTPUT_RECORD[300] = {0x30}; 
***/




void _general_exception_handler(unsigned cause, unsigned status)
{
    Nop();
    Nop();
    //Reset();
}
    

//
// Main application entry point.
//
int main(void)
{
    static DWORD LED10Timer = 0;
    static DWORD RESETTimer = 0;

    BYTE cnt;
    // Initialize application specific hardware
    InitializeBoard();

    // Initialize stack-related hardware components 
    TickInit();
    MPFSInit();
    // Initialize Stack and application related NV variables into AppConfig.
    InitAppConfig();
    ReadSysDataFromEPROM(); //must be front to stackInit(); because we need take the Multicast state  first
    // Initialize core stack layers (MAC, ARP, TCP, UDP) and
    // application modules (HTTP, SNMP, etc.)
    StackInit(FALSE);
    RtccInit();
    while(RtccGetClkStat()!=RTCC_CLK_ON);
    
    //RtccWrEnable(TRUE);
    //RtccEnable();
    
    InitReceiverData();
    InitAppSocket();
     
    while(1)
    {
         CheckPowerLink();
         // Blink LED0 (right most one) every second.
         CLOCK = TickGet();
         if(CLOCK - LED10Timer >= TICK_SECOND/2ul)
         {
               LED10Timer = TickGet();
               PORTA10_IO ^= 1;
         }
         #if defined(STACK_USE_IGMPV2)
         if (!IsMulticast)
         {
         #endif  
            if (ServerSocket.ValidConnection || 
                ClientSocket.ValidConnection)
            {
                PORTA9_IO = 1;
                RELAY_IO = 0x01; 
            }
            else 
            {
                PORTA9_IO = 0;
                if (IsEnableLinkAlarm){
                	RELAY_IO = 0x00;
                }
                if (!IsRetainRelayState)
                {
                  for(cnt= 0; cnt<MAX_OUTPUT_NUM; cnt++)
                  {
                      if (bContactMethod[cnt] == CONTACT_AUTO)
                            ClearBit(&CurrentOutputState,cnt+4);
                  }
                }
            }
        
        #if defined(STACK_USE_IGMPV2)         
        }
        else 
        {
           if (IsMulticastLinked)
           {
                PORTA9_IO = 1;
                RELAY_IO = 0x01; 
           }
           else 
           {
                PORTA9_IO = 0;
                if (IsEnableLinkAlarm){
                	RELAY_IO = 0x00;
                }
                if (!IsRetainRelayState)
                {
                  for(cnt= 0; cnt<MAX_OUTPUT_NUM; cnt++)
                  {
                      if (bContactMethod[cnt] == CONTACT_AUTO)
                            ClearBit(&CurrentOutputState,cnt+4);
                  }
                }
           }  
        }
        #endif
        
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

        // This task performs normal stack task including checking
        // for incoming packet, type of packet and calling
        // appropriate stack entity to process it.
        StackTask();
        // This tasks invokes each of the core stack application tasks
        StackApplications();
        DetectInputContact();
        DoInputData2EPPROM();
        #if defined(STACK_USE_SMTP_CLIENT)        
        DoAddEmail2Queue();
        #endif        
        #if defined(STACK_USE_IGMPV2)
        if (IsMulticast)
        {
               if (MulticastDevice == MULTI_MASTER)
               {
               	  GenericUDPMulticastClient();
               }
               else 
               {
                  GenericUDPMulticastServer();
               }
        }
        else
        #endif 
        { 
           GenericTCPServer();  // working for Output;
           BerkeleyTCPClient(); // Working for Input
        }
        ProcessOutputContact();
        DoAddTrap2Queue();     
        #if !defined(SNMP_TRAP_DISABLED)        
        SNMPV2TrapApp();
        #endif   
        DoOutputData2EPPROM();
        #if defined(STACK_USE_SMTP_CLIENT)                       
        SMTP();
        #endif
        #if defined(STACK_USE_MODBUS_TCP_SERVER)
        if (EnableModBus)
        {
	           MODBUSTCPServer();
	      }
        #endif
	      RecordConnection();
        #if defined(STACK_USE_DNPV3)	
        DNPv3ReportIOStatus();
        #endif	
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
    INPUT1_TRIS = 1;
    INPUT2_TRIS = 1;
    INPUT3_TRIS = 1;
    INPUT4_TRIS = 1;
    OUTPUT1_TRIS = 0;  //PortA.4
    OUTPUT2_TRIS = 0;  //PortA.5
    OUTPUT3_TRIS = 0;  //PortA.6
    OUTPUT4_TRIS = 0;  //PortA.7
    //AD1PCFG = 0xffff; 
    
    PORTA9_TRIS = 0;
    PORTA10_TRIS = 0;
    PORTA_PUT(0x00);
    DC1_TRIS = 1;   
    DC2_TRIS = 1;
    RELAY_TRIS = 0;  //POWER CONTACT
    LINK_TRIS = 0;
    AD1PCFG = 0xffff;  //define every Analog/Digital IO as digital IO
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
      
      #if defined(STACK_USE_MODBUS_TCP_SERVER)           
      InitModBus();
      #endif 

      #if defined(STACK_USE_SMTP_CLIENT)    
      InitSMTPData();
      #endif
      
      InitSNTPData(); 
      
      #if !defined(SNMP_TRAP_DISABLED)      
      InitTrapData();
      #endif      
       
      //InitReceiverData(); 
      
      InitContactData();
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
      BYTE k,wLen;
      BYTE SuccEmailFlag[MAX_INPUT_NUM], SuccConFlag[MAX_INPUT_NUM], SuccName[MAX_OUTPUT_NUM], SuccSubFlag[MAX_INPUT_NUM],SuccRevFlag[MAX_INPUT_NUM];
      static DWORD MSG[MAX_INPUT_NUM] = {NO1_INPUT_SUBJECT, NO2_INPUT_SUBJECT, NO3_INPUT_SUBJECT, NO4_INPUT_SUBJECT};
      static DWORD MSG_OUTPUT[MAX_OUTPUT_NUM] = {NO1_RELAY_NAME, NO2_RELAY_NAME, NO3_RELAY_NAME, NO4_RELAY_NAME};
       
       InputMsgInEEPROM.Val = 0x00;
       Input_IsEmail.Val = 0x00;
       SubjectInEEPROM.Val = 0x00;
       ReverseInEEPROM.Val = 0x00;
       
       XEEReadArray(INPUT_ISEMAIL,           SuccEmailFlag, MAX_INPUT_NUM); 
       XEEReadArray(INPUT_SUBJECT_SUCCESS,   SuccSubFlag,   MAX_INPUT_NUM);
       XEEReadArray(INPUT_REV,               SuccRevFlag,   MAX_INPUT_NUM);
       XEEReadArray(INPUT_MSG_SUCCESS,       SuccConFlag,   MAX_INPUT_NUM);

      for (k=0 ; k<MAX_INPUT_NUM; k++)
      {
	        if (SuccEmailFlag[k]){
	            SetBit(&Input_IsEmail.Val, k);
          }
          if (SuccSubFlag[k]) {
          	  SetBit(&SubjectInEEPROM.Val, k);
          	  XEEReadStr2Buffer(MSG[k], TrapBuffer[k], &wLen);
          } 
          else
              TrapBuffer[k][0] = '\0'; 
              
          if (SuccRevFlag[k]) {
          	  SetBit(&ReverseInEEPROM.Val, k);
          }           
          if (SuccConFlag[k]){
          	  SetBit(&InputMsgInEEPROM.Val, k);
          }
          
	       ContactAlarmTimes[k] = 0;
      }	
      
      RelayDesInEEPROM.Val = 0x00;
      Relay_IsEmail.Val = 0x00;
      RelayNameInEEPROM.Val = 0x00;
      
      XEEReadArray(RELAY_ISEMAIL, SuccEmailFlag, MAX_OUTPUT_NUM); 
      XEEReadArray(RELAY_DES_SUCCESS, SuccConFlag, MAX_OUTPUT_NUM);
      XEEReadArray(RELAY_NAME_SUCCESS, SuccName, MAX_OUTPUT_NUM);
      XEEReadArray(CONTACT_METHOD_ADDR, bContactMethod, MAX_OUTPUT_NUM); 
      for (k=0; k<MAX_OUTPUT_NUM; k++)
      {
	       //bContactMethod[k]  = XEERead1BYTE(CONTACT_METHOD_ADDR + k);
	       if (bContactMethod[k] == CONTACT_CTR_ON)
	       {
	           SetBit(&CurrentOutputState, k+4);
	       }
	       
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
         	  XEEReadStr2Buffer(MSG_OUTPUT[k], TrapBuffer[k+4], &wLen);
         }

 	       ContactAlarmTimes[4+k] = 0;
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
       BYTE  k;
       BYTE  wLen;
       BYTE  SuccFlag[2];
       DWORD PORT_ADDR[2] = {SOCKET_PORT1_ADDR, SOCKET_MPORT_ADDR};
       
       XEEReadArray(RECEIVER_IP_SUCCESS, SuccFlag, 2); 
       for (k=0; k<2; k++)
       {
           if (SuccFlag[k])
           {
           	   XEEReadArray(RECEIVER_IP_ADDR + (DWORD)k*4ul, (BYTE*)&Receiver_IP[k], sizeof(IP_ADDR));
           }  
           else 	
       	   {
       	        if (k == 1)
       	        {
       	           #if defined(STACK_USE_IGMPV2)
       	           MulticastIP.Val =  MULTICAST_DEFAULT_IP_ADDR_BYTE1 | MULTICAST_DEFAULT_IP_ADDR_BYTE2<<8ul | MULTICAST_DEFAULT_IP_ADDR_BYTE3<<16ul | MULTICAST_DEFAULT_IP_ADDR_BYTE4<<24ul;
       	           #endif
       	        }
       	        else 
       	        {
       	           memset((BYTE*)&Receiver_IP[k], 0x00, sizeof(IP_ADDR));
       	           Receiver_IP[k].Val = 0x1302a8c0;	
       	        }
       	   }
       }
       
       XEEReadArray(SOCK_PORT_SUCCESS, SuccFlag, 2); 
       for (k=0; k<2; k++)
       {
           if (SuccFlag[k])
           {
           	  XEEReadStr2Buffer(PORT_ADDR[k], StringBuffer, &wLen);
              SocketPort[k] = (WORD)atol((char*)StringBuffer); 
           }
           else 	
       	   {
       	      SocketPort[k] = 6406;
       	   }
       }
       
       #if defined(STACK_USE_IGMPV2)
       IsMulticast =  XEERead1BYTE(MULTICAST_ADDR);
       MulticastDevice = XEERead1BYTE(MULTICAST_DEVICE_ADDR);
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
       #endif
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
#if defined(STACK_USE_MODBUS_TCP_SERVER)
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
         
      i = XEERead1BYTE(MODBUS_BASE2_IN);
      if (i){
      	  XEEReadStr2Buffer(MODBUS_BASE2_ADDR, StringBuffer, &wLen);
          MODBUS_Base2 = (WORD)atol((char*)StringBuffer);
          bMODBUSBase2InEPROM = TRUE;
      }
      else 
         MODBUS_Base2 = 0;        
      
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
      	  
	    wLen = XEERead1BYTE(MODBUS_LEN2_ADDR); 
      if (wLen > 4 || wLen < 1)
      {
      	  MODBUS_len2 = 4;
      	  XEEWrite1BYTE(MODBUS_LEN2_ADDR, 0x4); 
      }
      else 
      	 MODBUS_len2 = wLen;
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
#if defined(STACK_USE_SMTP_CLIENT)  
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
    //Init Email Queue      
    EmailQueue.rear = 0;
    EmailQueue.front = 0;
    EmailQueue.size = 0;
}
#endif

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


#if !defined(SNMP_TRAP_DISABLED)
/****************************************************************************
  Function:
    void InitTrapData(void)

  Description:
    This routine fetch SNMP Trap data from FLASH, and set the corresponding data structure.  

  Precondition:
    None

  Parameters:
    None - None

  Returns:
    None

  Remarks:
    None
  ***************************************************************************/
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

/****************************************************************************
  Function:
    void SetTrapCtrDataStructure(void)

  Description:
    This routine set trap control data structure  

  Precondition:
    None

  Parameters:
    None - None

  Returns:
    None

  Remarks:
    None
  ***************************************************************************/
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
     //ServerSocket[i].IsSendEvent2Slave = TRUE;
     ServerSocket.TCPServerState = SM_HOME;
     ServerSocket.LasttimeConnection = TRUE;
     ServerSocket.ValidConnection = FALSE;
     ServerSocket.Socket = INVALID_SOCKET;
     ServerSocket.IsBuildConnection = FALSE;
     
     #if defined(STACK_USE_IGMPV2)
     Multicast_IsBuildConnection = FALSE;
     #endif
     
     if (ClientSocket.Socket != INVALID_SOCKET)
     {
        closesocket(ClientSocket.Socket);
     }
     ClientSocket.IsSendEvent2Slave = FALSE;
     ClientSocket.LasttimeConnection = TRUE;
     ClientSocket.ValidConnection = FALSE;
     ClientSocket.IsBuildConnection = FALSE;
     ClientSocket.Socket = INVALID_SOCKET;
     ClientSocket.SM = BSD_START;
     
     if (DNPv3ServerSocket.Socket != INVALID_SOCKET)
     {
        closesocket(DNPv3ServerSocket.Socket);
     }
     DNPv3ServerSocket.ValidConnection = FALSE;
     DNPv3ServerSocket.IsBuildConnection = FALSE;
     DNPv3ServerSocket.Socket = INVALID_SOCKET;
     DNPv3ServerSocket.TCPServerState = SM_HOME;
}


/*********************************************************************
 * Function:        void ResetAppSocket(void)
 *
 *
 * Input:           None
 *
 * Output:          None
 *
 * Side Effects:    None
 *
 * Overview:        Reset ServerSocket members
 *
 * Note:            None
 ********************************************************************/
void ResetAppSocket(void)
{
     if (ServerSocket.Socket != INVALID_SOCKET)
     {
         TCPClose(ServerSocket.Socket);
     }
     ServerSocket.TCPServerState = SM_HOME;
     ServerSocket.LasttimeConnection = TRUE;
     ServerSocket.ValidConnection = FALSE;
     ServerSocket.Socket = INVALID_SOCKET;
     ServerSocket.IsBuildConnection = FALSE;
     ServerSocket.IsRxNewPacket = FALSE;

}
/*********************************************************************
 * Function:        void AddEmail2Queue(BYTE EmailType, BYTE NumberContact, BYTE state)
 *
 * PreCondition:    Initialize the Queue
 *
 * Input:           BYTE EmailType, BYTE NumberContact, BYTE state
 *
 * Output:          None
 *
 * Side Effects:    None
 *
 * Overview:        Put a email to the email_queue
 *
 * Note:            None
 ********************************************************************/
#if defined(STACK_USE_SMTP_CLIENT)
void AddEmail2Queue(BYTE EmailType, BYTE NumberContact, BYTE state)
{
      EmailQueue.size++;
      if (EmailQueue.size > QUEUE_LENGTH)
      {
            EmailQueue.size--;
            return;
      }
      RecordEventTime(EmailQueue.eventtime[EmailQueue.rear]);
      
      if (EmailType == EMAIL_OUTPUT)
      {   
         EmailQueue.list[EmailQueue.rear] = NumberContact; 
         
         EmailQueue.type[EmailQueue.rear] = EmailType;
         
         EmailQueue.state[EmailQueue.rear] = state;
         
         EmailQueue.method[EmailQueue.rear] = bContactMethod[NumberContact];
      }
      else if (EmailType == EMAIL_INPUT)
      { 
      	 EmailQueue.list[EmailQueue.rear] = NumberContact; 
         
         EmailQueue.type[EmailQueue.rear] = EmailType;
         
         EmailQueue.state[EmailQueue.rear] = state;
      }
      else if (EmailType == EMAIL_TEST||EmailType == EMAIL_LINK_DOWN||EmailType == EMAIL_LINK_UP)
      {
      	  EmailQueue.type[EmailQueue.rear] = EmailType; 
      }
      
      EmailQueue.rear++;
      if (EmailQueue.rear > QUEUE_LENGTH -1)
            EmailQueue.rear = 0;	
}
#endif

#if !defined(SNMP_TRAP_DISABLED)
/*********************************************************************
 * Function:        void AddTrap2Queue(BYTE NumContact, BYTE state)
 *
 * PreCondition:    Initialize the trap Queue
 *
 * Input:           BYTE NumContact, BYTE state
 *
 * Output:          None
 *
 * Side Effects:    None
 *
 * Overview:        Put trap app to the trap_queue
 *
 * Note:            None
 ********************************************************************/
void AddTrap2Queue(BYTE NumContact, BYTE state) //, BYTE traptype)
{
    SNMP_ID nameoid[8] = {NO1SUB, NO2SUB, NO3SUB, NO4SUB, R1NAME, R2NAME, R3NAME, R4NAME};
    SNMP_ID stateoid[8] = {INPUT1S, INPUT2S, INPUT3S, INPUT4S, R1S, R2S, R3S, R4S};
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
            TrapQueue.value[TrapQueue.rear][0].dword = (PTR_BASE)TrapBuffer[NumContact];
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


/*********************************************************************
 * Function:        void SaveAlarmData2EEPROM(BYTE mContact, BYTE Method)
 *
 *
 * Input:           None
 *
 * Output:          None
 *
 * Side Effects:    None
 *
 * Overview:        Record the event to EPPROM
 *
 * Note:            None
 ********************************************************************/
void SaveAlarmData2EEPROM(BYTE mContact, BYTE Method)
{
    DWORD LOGCONTACTADDR[MAX_CONTACT_NUM] = {LOG_NO1INPUT_RECORD,  LOG_NO2INPUT_RECORD,  LOG_NO3INPUT_RECORD,  LOG_NO4INPUT_RECORD,
                                             LOG_NO1OUTPUT_RECORD, LOG_NO2OUTPUT_RECORD, LOG_NO3OUTPUT_RECORD, LOG_NO4OUTPUT_RECORD};
    
    
    DWORD InitADDR, ADDR, place;
  
    BYTE len = 0;
    //calculate the place to store
     place = ContactAlarmTimes[mContact] % 5ul;
     if (place == 0ul) 
            place = 5ul;
     InitADDR = LOGCONTACTADDR[mContact] + (place - 1ul)* LOG_ITEM_LEN; 
     ADDR = InitADDR;
     len = strlen((char*)Contact_EventTime);
     XEEBeginWrite(ADDR);   
     XEEWriteArray(Contact_EventTime, len);
     XEEWrite1BYTE(ADDR+len, 0x00);
     
     ADDR = ADDR + LEN_DATETIME;
     
     XEEWrite1BYTE(ADDR, Contact_CurrState[mContact]);
     if (mContact > 3)
     {
        if (Method)
             XEEWrite1BYTE(ADDR + 1, MANUAL);
        else 
             XEEWrite1BYTE(ADDR + 1, DETECT);
     }
}
/**
void SaveAlarmData2EEPROM(BYTE mContact, BYTE Method)
{
    BYTE* LOGCONTACTADDR[MAX_CONTACT_NUM] = {mLOG_NO1INPUT_RECORD,  mLOG_NO2INPUT_RECORD,  mLOG_NO3INPUT_RECORD,  mLOG_NO4INPUT_RECORD,
                                             mLOG_NO1OUTPUT_RECORD, mLOG_NO2OUTPUT_RECORD, mLOG_NO3OUTPUT_RECORD, mLOG_NO4OUTPUT_RECORD};
    BYTE *InitADDR, *ADDR;
    WORD place;
  
    BYTE len = 0;
    
    //calculate the place to store
     place = ContactAlarmTimes[mContact] % 5ul;
     if (place == 0ul) 
            place = 5ul;
     InitADDR = LOGCONTACTADDR[mContact] + (place - 1ul)* LOG_ITEM_LEN; 
     ADDR = InitADDR;
     len = strlen((char*)Contact_EventTime);
     memcpy(ADDR,Contact_EventTime, len);
     *(ADDR+len) = 0x00;
     //XEEBeginWrite(ADDR);   
     //XEEWriteArray(Contact_EventTime, len);
     //XEEWrite1BYTE(ADDR+len, 0x00);
     
     ADDR = ADDR + LEN_DATETIME;
     *ADDR = Contact_CurrState[mContact];
     //XEEWrite1BYTE(ADDR, Contact_CurrState[mContact]);
     if (mContact > 3)
     {
        if (Method)
             //XEEWrite1BYTE(ADDR + 1, MANUAL);
             *(ADDR+1) = MANUAL;
        else 
             //XEEWrite1BYTE(ADDR + 1, DETECT);
             *(ADDR+1) = DETECT;
     }
}
***/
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
       RELAY_IO = 0x01; 
    else 
    { 
       //if (IsEnableLinkAlarm)
       RELAY_IO = 0x00;
       if (!IsRetainRelayState)
       {
            for(i=0; i<MAX_OUTPUT_NUM; i++)
   	        {
   	        	  if (bContactMethod[i] == CONTACT_CTR_AUTO) 
   	        	  {
   	        	  	ClearBit(&CurrentOutputState,i+4);
   	        	  }//  CurrentOutputState = 0;  // return the default output state
   	        }  
       }  
    }
}


/*********************************************************************
 * Function:        void ProcessOutputContact(void)
 *
 * PreCondition:    Initialize the Queue
 *
 * Input:           BYTE EmailType, BYTE NumberContact, BYTE state
 *
 * Output:          None
 *
 * Side Effects:    None
 *
 * Overview:        Put a email to the email_queue
 *
 * Note:            None
 ********************************************************************/
void ProcessOutputContact(void)
{
   BYTE code;
   BYTE i;
   BOOL state;
   static DWORD INPUTTimer = 0;	
   static BYTE TrapPreviousOutputState = 0x00;
   
  // BYTE i, stateofbit;
   
   if (ServerSocket.IsRxNewPacket)
   {
         ServerSocket.IsRxNewPacket = FALSE;
         PostRevMessage();
   }
  
   code = CurrentOutputState ^ PreviousOutputState;
   if (code == 0) 
      return;
      
   PORTA_PUT(CurrentOutputState);
   RecordEventTime(Contact_EventTime);

   PreviousOutputState = CurrentOutputState;
   
#if !defined(SNMP_TRAP_DISABLED)   
   //SNMP TRAP
   if(trapInfo.table[0].Flags.bEnabled)
   {
       code = TrapPreviousOutputState ^ CurrentOutputState;
       if (!code)
          return;
       TrapPreviousOutputState = CurrentOutputState;
       
       for (i=MAX_INPUT_NUM; i<MAX_OUTPUT_NUM+MAX_INPUT_NUM; i++)
        {
            if (IsSet(code, i)) 
            {
                state = IsSet(CurrentOutputState,i);
                AddTrap2Queue(i, state); //, TRAP_STATE);
                //AddTrap2Queue(i, state, TRAP_SUBJECT);
            }
        }
   }	
#endif
}


void DoOutputData2EPPROM(void)
{
   static DWORD Timer = 0;	
   static BYTE EPPROMPreviousContactState = 0x00;
   BYTE i, code, state;
   
   if(CLOCK - Timer < TICK_SECOND * 2ul)
   {
           return;
   }
   Timer = CLOCK;
   code = EPPROMPreviousContactState ^ CurrentOutputState;
   if (!code)
        return;
           
   EPPROMPreviousContactState = CurrentOutputState;
   for (i=4; i<MAX_OUTPUT_NUM+4; i++)
   {
         if (IsSet(code,i))
         	{
         	      state = IsSet(CurrentOutputState,i);
                Contact_CurrState[i] = state;
                //if (bContactMethod[i-4] != CONTACT_CTR_AUTO && ManualControl[i-4] && IsSet(Relay_IsEmail.Val,i-4))  
                //{                                                              
                //      AddEmail2Queue(EMAIL_OUTPUT, i-4, state);        
                //}                                                               
                ContactAlarmTimes[i]++;                                         
                SaveAlarmData2EEPROM(i, bContactMethod[i-4]);                   
                ManualControl[i-4] = FALSE;                                                                    
         	}
   }
}


/*********************************************************************
 * Function:        void Detectinputcontact(void) 
 *
 * PreCondition:    None
 *
 * Input:           None
 *
 * Output:          None
 *
 * Side Effects:    None
 *
 * Overview:        Check Input event, and send out a message to synchonize it to the other pair.
 *
 * Note:            None
 ********************************************************************/
void DetectInputContact(void)  
{
    BYTE  code;  
    BYTE i;
    BOOL state, realstate;
     
    CurrentInputState = PORTA & 0x0f;
    
    for (i=0; i<MAX_INPUT_NUM; i++)
        {
        	   if (IsSet(ReverseInEEPROM.Val, i))
        	   {
        	   	    if (IsSet(CurrentInputState,i))
        	   	    	 ClearBit(&CurrentInputState,i);
        	   	    else 
        	   	    	 SetBit(&CurrentInputState,i);
        	   }  
        }   
    
    code =  CurrentInputState ^ PreviousInputState;
    if (!code)  //no event in the input
        return;
        
    
    PreviousInputState = CurrentInputState;   

    #if defined(STACK_USE_IGMPV2)
    if (IsMulticast)
    {
        Multicast_IsSendEvent2Slave = TRUE; 
    }
    else
    #endif 
    {
       ClientSocket.IsSendEvent2Slave = TRUE;
    }
    PackMsg2TxBuffer();
}

void DoAddTrap2Queue(void)
{
	  BYTE         code, state, realstate, i;
	  static DWORD INPUTTimer = 0;	
    static BYTE  TrapPreviousInputState = 0x0f;
    
    #if !defined(SNMP_TRAP_DISABLED)        
    //SNMP TRAP
    if(trapInfo.table[0].Flags.bEnabled)
    {
        if (!gbResetCheckTrap  && (CLOCK - INPUTTimer < TICK_MILSECOND * 100ul))
             return;
        gbResetCheckTrap = FALSE; 
        INPUTTimer = TickGet();
        code = TrapPreviousInputState ^ CurrentInputState;
        if (!code)
             return;
        TrapPreviousInputState = CurrentInputState;
        for (i=0; i<MAX_INPUT_NUM; i++)
         {
             if (IsSet(code, i)) 
             {
                 state = IsSet(CurrentInputState,i);
                 if (state)
                    realstate = 0;
                 else 
                    realstate = 1;
                 AddTrap2Queue(i, realstate); //, TRAP_STATE);
                 //AddTrap2Queue(i, realstate, TRAP_SUBJECT);
             }
         }
    }
    #endif        		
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
 * Overview:        Report IO status by DNPv3
 *
 * Note:            None
 ********************************************************************/
 #if defined(STACK_USE_DNPV3)
void DNPv3ReportIOStatus(void)
{
	      BYTE         code0, code1, state, i;
	      static DWORD INPUT_DNP_TIMER = 0;
        static BYTE  DNPv3PreviousInputState = 0x0f;
        static BYTE  DNPv3PreviousRelayState = 0x00;
        
        rtccTime     localTime;
        rtccDate     localDate;	
        if(dnpCtr.enable)
        {
                 if (CLOCK - INPUT_DNP_TIMER < TICK_MILSECOND * 100ul)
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

/*********************************************************************
 * Function:        void DoInputData2EPPROM(void)
 *
 * PreCondition:    None
 *
 * Input:           None
 *
 * Output:          None
 *
 * Side Effects:    None
 *
 * Overview:        Save the input event along with time to EEPROM.
 *
 * Note:            None
 ********************************************************************/
void DoInputData2EPPROM(void)
{
   static DWORD Timer = 0;	
   static BYTE  EPPROMPreviousInputState = 0xff;
   BYTE         i, code, state, realstate;
   
   if(CLOCK - Timer < TICK_SECOND * 2ul)
   {
       return;
   }
   Timer = CLOCK;
   code = EPPROMPreviousInputState ^ CurrentInputState;
   if (!code)
       return;
   EPPROMPreviousInputState = CurrentInputState;
   for (i=0; i<MAX_INPUT_NUM; i++)
   {
       if (IsSet(code, i)) 
       {
       	  state = IsSet(CurrentInputState,i);
       	  if (state)
       	     realstate = 0;
       	  else 
       	     realstate = 1;
       	  Contact_CurrState[i] = realstate; 
       	  RecordEventTime(Contact_EventTime);
       	  ContactAlarmTimes[i]++;
    	      SaveAlarmData2EEPROM(i,0);
       }
   }	
	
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
   static BYTE  EmailPreviousInputState = 0xff;
   static BYTE  EmailPreviousRelayState = 0x00;
   BYTE         i, isinputchanged, isrelaychanged, state, realstate;
   
   if(TickGet() - Timer < TICK_SECOND * 2ul)
   {
       return;
   }
   Timer = TickGet();
   isrelaychanged = EmailPreviousRelayState ^ CurrentOutputState;
   isinputchanged = EmailPreviousInputState ^ CurrentInputState;
   
   if (isinputchanged) 
   {
   	  EmailPreviousInputState = CurrentInputState;
      for (i=0; i<MAX_INPUT_NUM; i++)
      {
          if (IsSet(Input_IsEmail.Val,i))
          {
              if (IsSet(isinputchanged, i)) 
              {
                  state = IsSet(CurrentInputState,i);
                  if (state)
                  	   realstate = 0;
                  else 
                  	   realstate = 1;
                  //strcpy((char*)EmailQueue.eventtime[EmailQueue.rear],(char*)Contact_EventTime);
                  AddEmail2Queue(EMAIL_INPUT, i, realstate);
              }
          }
      }	
   }
   
   if (isrelaychanged)
   {
   	  EmailPreviousRelayState = CurrentOutputState;
      for (i=4; i<MAX_CONTACT_NUM; i++)
      {
          if (IsSet(Relay_IsEmail.Val,i-4))
          {
              if (IsSet(isrelaychanged, i)) 
              {
                  state = IsSet(CurrentOutputState,i);
                  //strcpy((char*)EmailQueue.eventtime[EmailQueue.rear],(char*)Contact_EventTime);
                  AddEmail2Queue(EMAIL_OUTPUT, i-4, state);
              }
          }
      }	
   }
}
#endif



/*********************************************************************
 * Function:        void PackMsg2TxBuffer(void)
 *
 * PreCondition:    None
 *
 * Input:           None
 *
 * Output:          None
 *
 * Side Effects:    None
 *
 * Overview:        Packet a input event message to Tx buffer.
 *
 * Note:            None
 ********************************************************************/
void PackMsg2TxBuffer(void)
{
    static BYTE GroupNumber = 0x30;    //GroupNumber 30..3f;
    BYTE        i;
    BYTE        state;
    
    TxBuffer[0] = GroupNumber;
    #if defined(STACK_USE_IGMPV2)
    if (!IsMulticast)
    {
    #endif
       	 if (ClientSocket.IsSendEvent2Slave)
         {
             GroupNumber++;
         }
     #if defined(STACK_USE_IGMPV2)     
     }
     else 
     
     {
        if (Multicast_IsSendEvent2Slave)
            GroupNumber++;
     }
     #endif
     
       if (GroupNumber > 0x3f)
            GroupNumber = 0x30;
 
    for (i=0; i<MAX_INPUT_NUM; i++)
    {
         state = IsSet(CurrentInputState,i);
         if (state == 1)
                 state = 0;
         else if (state == 0)
                 state = 1;
         	              
         TxBuffer[1+i] = (i+1)<<4 | state;
    }
    TxBuffer[1+i] = '\0';  // Null terminate data
}



/*********************************************************************
 * Function:        void PostRevMessage(void)
 *
 * PreCondition:    None
 *
 * Input:           None
 *
 * Output:          None
 *
 * Side Effects:    None
 *
 * Overview:        When received a event message, then handle it.
 *
 * Note:            None
 ********************************************************************/
void PostRevMessage(void)  
{
      BYTE NoContact, i, state;
      BYTE t_CurrentOutputState;
      BYTE ValidMessage = TRUE;
     
     t_CurrentOutputState = CurrentOutputState & 0xf0;
     i = 1;
     while(1)
     {
     	 if (RxBuffer[i] == 0x00 || i>6)
     	   break;
     	 
      	 NoContact = (RxBuffer[i] >> 4) & 0x0f;
      	 state = RxBuffer[i] & 0x0f;
      	 if (NoContact > MAX_INPUT_NUM || state > 1)
      	 {
      	      ValidMessage = FALSE;
      	      break;
      	 }
      	 
      	 if (bContactMethod[NoContact-1] != CONTACT_CTR_AUTO)
      	 {
      	      i++;
      	      continue;
      	 }
      	    
      	 state = RxBuffer[i] & 0x01;
      	 
        if (state)
            SetBit(&t_CurrentOutputState,NoContact+3);   //NoContact-1+4
        else 
      	     ClearBit(&t_CurrentOutputState,NoContact+3); //NoContact-1+4
      	 i++;
     }
     if (ValidMessage)
     {
     	  //ReceEventTimes++;
     	  CurrentOutputState = t_CurrentOutputState;
     }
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
   BYTE code, code1;
 
   code = ServerSocket.LasttimeConnection ^ ServerSocket.ValidConnection;
   ServerSocket.LasttimeConnection = ServerSocket.ValidConnection;
   code1 = ClientSocket.LasttimeConnection ^ ClientSocket.ValidConnection;
   ClientSocket.LasttimeConnection = ClientSocket.ValidConnection;
   if (code || code1)
   {
   	  Connection.type[POSITION] = 0;
   	  if (ServerSocket.ValidConnection && ClientSocket.ValidConnection)
   	      Connection.state[POSITION] = TRUE;
   	  else 
   	      Connection.state[POSITION] = FALSE;
   	  RecordEventTime(Connection.eventtime[POSITION]);
   	  Connection.recordtimes++;
   	  if (IsEnableLinkAlarm){
   	     if (ServerSocket.ValidConnection && ClientSocket.ValidConnection)
   	         AddEmail2Queue(EMAIL_LINK_UP,0,0) ;
   	     else 
   	     	   AddEmail2Queue(EMAIL_LINK_DOWN,0,0) ; 
   	  }
   }
}


