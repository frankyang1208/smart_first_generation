/*********************************************************************
 *  Application header
 *********************************************************************
 * FileName:        application.h
 * Dependencies:    no
 * Processor:       PIC18
 * Compiler:       Microchip C18 v3.30 or higher
 *					
 * Company:        RLH Industries, Inc.
 *
 * Author               Date      Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Frank K. Yang 	  10/26/2017    Initial
 ********************************************************************/
#ifndef __APPLICATION_H
#define __APPLICATION_H

#define USER_APP_RESET_ADDRESS 	        (0x9D006000 + 0x1000)
#define BOOTLOADER_RESET_ADDRESS 	      (0xBFC00000)





#define MAX_CONTACT_NUM               (8ul)
#define MAX_OUTPUT_NUM                (8ul)
#define MAX_INPUT_NUM                 (8ul)

#define CurrentOutputState  CurrentContactState

#define DETECT                        (0ul)
#define MANUAL                        (1ul)

#define MANUAL_CTR                    (0ul)

#define CONTACT_CTR_ON                (2ul)
#define CONTACT_CTR_OFF               (1ul)
#define CONTACT_CTR_AUTO              (0ul)


#define CONTACT_STATE_ON              (1ul)
#define CONTACT_STATE_OFF             (0ul)

#define SMTP_NO_SECURITY              (0)
#define SMTP_SSL                      (1)
#define SMTP_TLS                      (2)

#define EMAIL_RELAY                  (0ul)
#define EMAIL_TEST                   (1ul)
#define EMAIL_LINK_DOWN              (2ul)
#define EMAIL_LINK_UP                (3ul)
                                     
#define ON                           (1ul)
#define OFF                          (0ul)

#define LED_ON                      (1ul)
#define LED_OFF                     (0ul)

#define CONTACT_ON                  (2ul)
#define CONTACT_OFF                 (1ul)
#define CONTACT_AUTO                (0ul)


#define LED_ALL                     0
#define LED_SINGLE                  1

#define TRAP_STATE                  (0)
#define TRAP_SUBJECT                (1)


extern BYTE bSMTPDoneFlag;

extern BYTE EmailServer[];
extern BYTE EmailUsername[];
extern BYTE EmailPassword[];
extern BYTE EmailFrom[];
extern BYTE EmailSendTo[];
extern BYTE EmailSendCc[];

typedef union
{
        unsigned char Val;
        struct 
        {
          unsigned char vServer : 1;		
        	unsigned char vPort : 1;		
        	unsigned char vUsername : 1;
        	unsigned char vPassword : 1;
        	unsigned char vFrom : 1;
        	unsigned char vTo : 1;
        	unsigned char vCC : 1;
        	unsigned char filler : 1;		// future use
        } bits;
} t_bSMTPWriteEPROMSuccess;

extern  t_bSMTPWriteEPROMSuccess bSMTPWriteEPROMSuccess;


typedef union
{
        unsigned char Val;
        struct 
        {
                unsigned char vRelay1 : 1;
                unsigned char vRelay2 : 1;
                unsigned char vRelay3 : 1;
                unsigned char vRelay4 : 1;
                unsigned char vRelay5 : 1;
                unsigned char vRelay6 : 1;
                unsigned char vRelay7 : 1;
                unsigned char vRelay8 : 1;		
        } bits;
} t_Relay;

extern  t_Relay  Relay_IsEmail;
extern  t_Relay  RelayNameInEEPROM; 
extern  t_Relay  RelayDesInEEPROM;

#define QUEUE_LENGTH    (8u)

#define IP_ADDR		DWORD_VAL

typedef struct
{
   BYTE front;
   BYTE rear;
   BYTE size;
   BYTE state[QUEUE_LENGTH];
   BYTE list[QUEUE_LENGTH];
   BYTE type[QUEUE_LENGTH];
   BYTE method[QUEUE_LENGTH];
   IP_ADDR IP[QUEUE_LENGTH];
   BYTE eventtime[QUEUE_LENGTH][20]; 	
} t_emailqueue;

extern t_emailqueue  EmailQueue;

extern BYTE IsEmailServerChanged;

#define CONNECTION_LENGTH  (10u)

typedef struct
{
   int  recordtimes;
   BYTE IP[CONNECTION_LENGTH];
   BYTE state[CONNECTION_LENGTH];
   BYTE eventtime[CONNECTION_LENGTH][20]; 	
} t_connect;

extern t_connect Connection;

#define POSITION   (Connection.recordtimes % CONNECTION_LENGTH)


extern BYTE TimeZone, IsDSTAdjust, IsSync, IsSubmitbyUser;

extern BYTE bPasswordInEPROM;
extern BYTE bContactWriteEPROMSuccess;
extern BYTE StringBuffer[];
extern BYTE LocalBuffer[];
extern BYTE bContactMethod[];

//extern BYTE bContactEmailOn;

extern BYTE      bNetWriteEPROMSuccess;

//extern BYTE ContactCtr_Method[]; 
extern BYTE      Contact_CurrState[]; 
//extern BYTE RelayControl_Email[];  

extern BYTE      ManualControl[];

extern WORD      ContactAlarmTimes[];
 
extern BYTE      NTP_Server[];
extern WORD      NTP_Port;
extern BYTE      bNTPInEPROM[];

extern WORD      snmp_agent_port;    // (161)
extern WORD      snmp_nms_port; 
extern WORD      snmp_nms_port2;
extern TRAP_INFO trapInfo;

#define TRAP_QUEUE_LENGTH    (5u)
typedef struct
{
   BYTE front;
   BYTE rear;
   BYTE size;
   SNMP_ID oid[TRAP_QUEUE_LENGTH][2];
   SNMP_VAL value[TRAP_QUEUE_LENGTH][2];
   BYTE trapid[TRAP_QUEUE_LENGTH];
} t_TrapQueue;

extern t_TrapQueue  TrapQueue;
extern BYTE         TrapBuffer_First[][RELAY_NAME_LEN];
//extern BYTE         TrapBuffer_Second[][RELAY_NAME_LEN];

extern UDP_SOCKET SNMPAgentSocket;

extern BYTE PreviousContactState;
extern BYTE CurrentContactState;

extern BYTE Contact_EventTime[];

extern BYTE SocketBuffer[];

extern WORD SocketPort, MulticastPort;

extern BYTE IsMulticast;

extern BYTE IsSynEvent2Input;

extern BYTE IsMulticastLinked;

extern BYTE IsEnableLinkAlarm;
extern BYTE IsRetainRelayState;

extern BYTE PreNetworking;

extern IP_ADDR Listening_IP;
extern IP_ADDR LeaveMulticastIP, MulticastIP;

#define  TCP_NETWORKING           (0u)
#define  MULTICAST_NETWORKING     (1u)


typedef enum 
{
	SM_HOME = 0,
	SM_LISTENING,
  SM_CLOSING
} t_TCPServerState;


typedef struct
{
   t_TCPServerState  TCPServerState;
   BYTE              Socket;
   BYTE              IsBuildConnection;	
   BYTE              ValidConnection;
   BYTE              LasttimeConnection;
}  t_socket;

extern t_socket ServerSocket[];
extern BYTE     IsResetAppSocket;  
extern BYTE     MaxServerConnection;
extern BYTE     IsRxNewPacket;
extern BYTE     bSocketPortSuccess;
extern BYTE     EmailSentSuccessfully;


#if defined(STACK_USE_MODBUS_TCP_SERVER)
  extern BYTE IsChangedModbusPort;
  extern BYTE EnableModBus;
  extern WORD MODBUS_Port;
  extern BYTE MODBUS_len;
  extern WORD MODBUS_Base;
  extern BYTE MODBUS_len1;
  extern WORD MODBUS_Base1;
  extern BYTE bMODBUSInEPROM;
  extern BYTE bMODBUSBaseInEPROM;
  extern BYTE bMODBUSBase1InEPROM;
#endif

#if defined(STACK_USE_DNPV3)
extern t_socket DNPv3ServerSocket;  
extern BYTE     IsResetDNPSocket;

struct
{
   BYTE       enable;
   BYTE       en_unsol;
   BYTE       en_secure;
   BYTE       en_class60;
   BYTE       en_syntime; //是否允许对时
   BYTE       domodel;
   WORD       sadr; //this machine's address in the Linker layer
   WORD       dadr;
   WORD       port;
   WORD       timeout; 
   BYTE       localControl;
   BYTE       class60_ready;
}  dnpCtr;


#define DNP_QUEUE_LEN       8
#define DNP_SELECT_EXPIRE   (dnpCtr.timeout * TICK_MILSECOND )
//#define QUEUE_HEAD          (q[YKCtr[i].front])

#define RELAY_ST_NULL              0
#define RELAY_ST_PLUSE_ON          1
#define RELAY_ST_PLUSE_OFF         2
#define RELAY_ST_LATCH_ON          3
#define RELAY_ST_LATCH_OFF         4

#define FIRST_TRIP_OUTPUT          4
#define FIRST_CLOSE_OUTPUT         5
#define SECOND_TRIP_OUTPUT         6
#define SECOND_CLOSE_OUTPUT        7

typedef enum 
{
        SM_YK_HOME =0,
        SM_YK_START_ACTIVE,
        SM_YK_ACTIVE_TIME,
        SM_YK_START_INACTIVE,
        SM_YK_INACTIVE_TIME,
        SM_YK_END
} t_smYK;

typedef struct
{
    BYTE         ctrcode;
    int          count;	
    BYTE         ttc;       // trip/close code
    DWORD_VAL    on_msecs;
    DWORD_VAL    off_msecs;
} t_actqueue;    
                 
struct           
{                
    BYTE         prefunc;
    t_smYK       sm;
    BYTE         state;   //nomal or trip relay state
    BYTE         close_st;  //close relay state
    DWORD        timer;
    t_actqueue   q[DNP_QUEUE_LEN];
    BYTE         front;
    BYTE         rear;
    int          size;	
} YKCtr[MAX_CONTACT_NUM];

typedef struct
{
    BOOL         isChange;
    BOOL         status;
    BYTE         index;
    rtccTime     eventTime;
    rtccDate     eventDate;
}   t_IOStatus;

t_IOStatus dnpioStatus[MAX_CONTACT_NUM];
#endif

#endif




