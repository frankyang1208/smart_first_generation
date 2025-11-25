/*********************************************************************
 *  Application header
 *********************************************************************
 * FileName:        application.h
 * Dependencies:    no
 * Processor:       PIC32
 * Compiler:        Microchip C32 v3.30 or higher
 *					
 * Company:         RLH Industries, Inc.
 *
 * Author               Date      Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Frank K. Yang 	11/01/2017  Initial
 ********************************************************************/
#ifndef __APPLICATION_H
#define __APPLICATION_H


#define USER_APP_RESET_ADDRESS 	    (0x9D006000 + 0x1000)
#define BOOTLOADER_RESET_ADDRESS 	  (0xBFC00000)

#define MAX_CONTACT_NUM             (8ul)
#define MAX_INPUT_NUM               (4ul)
#define MAX_OUTPUT_NUM              (4ul)


#define MULTI_MASTER                (1ul)
#define MULTI_SLAVE                 (0ul)

#define DETECT                      (0ul)
#define MANUAL                      (1ul)


#define CONTACT_CTR_AUTO            (0ul)
#define CONTACT_CTR_OFF             (1ul)
#define CONTACT_CTR_ON              (2ul)

#define CONTACT_AUTO                (0ul)
#define CONTACT_OFF                 (1ul)
#define CONTACT_ON                  (2ul)


#define CONTACT_STATE_ON            (1ul)
#define CONTACT_STATE_OFF           (0ul)


#define EMAIL_INPUT                 (0ul)
#define EMAIL_TEST                  (1ul)
#define EMAIL_OUTPUT                (2ul)  
#define EMAIL_LINK_DOWN             (3ul)
#define EMAIL_LINK_UP               (4ul)

#define SMTP_NO_SECURITY            (0)
#define SMTP_SSL                    (1)
#define SMTP_TLS                    (2)

#define ON                          (1ul)
#define OFF                         (0ul)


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
          unsigned char vServer :   1;		
        	unsigned char vPort :     1;		
        	unsigned char vUsername : 1;
        	unsigned char vPassword : 1;
        	unsigned char vFrom :     1;
        	unsigned char vTo :       1;
        	unsigned char vCC :       1;
        	unsigned char filler :    1;		// future use
        } bits;
} t_bSMTPWriteEPROMSuccess;

extern  t_bSMTPWriteEPROMSuccess bSMTPWriteEPROMSuccess;


typedef union
{
        unsigned char Val;
        struct 
        {
                unsigned char vContact1 : 1;
                unsigned char vContact2 : 1;
                unsigned char vContact3 : 1;
                unsigned char vContact4 : 1;
                unsigned char vContact5 : 1;
                unsigned char vContact6 : 1;
                unsigned char vContact7 : 1;
                unsigned char vContact8 : 1;		
        } bits;
} t_Input;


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

extern  t_Relay       Relay_IsEmail;
extern  t_Relay       RelayNameInEEPROM; 
extern  t_Relay       RelayDesInEEPROM;

extern  t_Input Input_IsEmail;

extern  t_Input InputMsgInEEPROM;

extern  t_Input SubjectInEEPROM;

extern  t_Input ReverseInEEPROM;

#define QUEUE_LENGTH    (8u)

typedef struct
{
   BYTE front;
   BYTE rear;
   BYTE size;
   BYTE state[QUEUE_LENGTH];
   BYTE list[QUEUE_LENGTH];
   BYTE type[QUEUE_LENGTH];
   BYTE method[QUEUE_LENGTH];
   BYTE eventtime[QUEUE_LENGTH][20]; 	
} t_emailqueue;

extern t_emailqueue  EmailQueue;

extern BYTE IsEmailServerChanged;

#define CONNECTION_LENGTH  (10u)

typedef struct
{
   int  recordtimes;
   BYTE type[CONNECTION_LENGTH];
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

extern BYTE bNetWriteEPROMSuccess;

extern BYTE Contact_CurrState[]; 
extern BYTE ContactControl_Email;  

extern BYTE ManualControl[];

extern WORD ContactAlarmTimes[];
 
extern BYTE NTP_Server[];
extern WORD NTP_Port;
extern BYTE bNTPInEPROM[];

#if !defined(SNMP_TRAP_DISABLED)
extern WORD      snmp_agent_port;    // (161)
extern WORD      snmp_nms_port; 
extern TRAP_INFO trapInfo;

#define TRAP_QUEUE_LENGTH    (5u)
#define TRAP_SUBJECT_LEN     (40u)
typedef struct
{
   BYTE     front;
   BYTE     rear;
   BYTE     size;
   SNMP_ID  oid[TRAP_QUEUE_LENGTH][2];
   SNMP_VAL value[TRAP_QUEUE_LENGTH][2];
   BYTE trapid[TRAP_QUEUE_LENGTH];
} t_TrapQueue;

extern t_TrapQueue  TrapQueue;
extern BYTE TrapBuffer[][TRAP_SUBJECT_LEN];
#endif

extern UDP_SOCKET SNMPAgentSocket;

extern BYTE       PreviousInputState;
extern BYTE       CurrentInputState;
extern BYTE       PreviousOutputState;
extern BYTE       CurrentOutputState;
                  
extern BYTE       Contact_EventTime[];
                  
extern BYTE       IsEnableLinkAlarm;
extern BYTE       IsRetainRelayState;

//extern BYTE SocketBuffer[];
//BYTE SocketBuffer[];
extern BYTE       TxBuffer[];
extern BYTE       RxBuffer[];

extern DWORD_VAL  Receiver_IP[];
extern WORD       SocketPort[];

#if defined(STACK_USE_IGMPV2) 
   extern BYTE IsMulticast;
   extern BYTE MulticastDevice;
   extern BYTE IsMulticastLinked;
   extern BYTE PreNetworking;
   extern BYTE Multicast_IsBuildConnection;
   extern BYTE Multicast_IsSendEvent2Slave;
   #define  TCP_NETWORKING           (0u)
   #define  MULTICAST_NETWORKING     (1u)

#endif

typedef enum 
{
	SM_HOME = 0,
	SM_LISTENING,
  SM_CLOSING
} t_TCPServerState;

/*************************************************************************
* Socket:              Server Socket ID;  
* IsBuildConnection:   Need to build a new socket?
* ValidConnection:     Connection built by this ID is a valid connection?
* IsRxNewPacket:       Is there a new packet from this socket?
* LasttimeConnection:  To record the connection event
**************************************************************************/
typedef struct
{
   t_TCPServerState  TCPServerState;
   BYTE  Socket;
   BYTE  IsBuildConnection;	
   BYTE  ValidConnection;
   BYTE  LasttimeConnection;
   BYTE  IsRxNewPacket;
}  t_server_socket;

extern t_server_socket ServerSocket;

typedef enum
{
        BSD_START =0,
        BSD_CONNECT,
        BSD_SEND,
        BSD_ACK

} t_BSDClientState;

typedef struct
{
   BYTE             Socket;
   t_BSDClientState SM;
   BYTE             IsSendEvent2Slave;
   BYTE             IsBuildConnection;
   BYTE             ValidConnection;
   BYTE             LasttimeConnection;
}  t_client_socket;

extern t_client_socket ClientSocket;

extern BYTE bSocketPortSuccess;

extern BYTE EmailSentSuccessfully;

#if defined(STACK_USE_MODBUS_TCP_SERVER)
  extern BYTE IsChangedModbusPort;
  extern BYTE EnableModBus;
  extern WORD MODBUS_Port;
  extern BYTE MODBUS_len;
  extern WORD MODBUS_Base;
  extern BYTE MODBUS_len1;
  extern WORD MODBUS_Base1;
  extern BYTE MODBUS_len2;
  extern WORD MODBUS_Base2;
  extern BYTE bMODBUSInEPROM;
  extern BYTE bMODBUSBaseInEPROM;
  extern BYTE bMODBUSBase1InEPROM;
  extern BYTE bMODBUSBase2InEPROM;
#endif

#if defined(STACK_USE_DNPV3)

extern t_server_socket DNPv3ServerSocket;
extern BYTE            IsResetDNPSocket;
extern BYTE            gCurrentContactState;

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


#define DNP_QUEUE_LEN       5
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
} YKCtr[MAX_OUTPUT_NUM];



typedef struct
{
    BOOL         isChange;
    BOOL         status;
    BYTE         index;
    rtccTime     eventTime;
    rtccDate     eventDate;
}   t_IOStatus;

t_IOStatus dnpioStatus[MAX_INPUT_NUM + MAX_OUTPUT_NUM];
#endif

//extern BYTE          mLOG_NO1INPUT_RECORD[]; 
//extern BYTE          mLOG_NO2INPUT_RECORD[]; 
//extern BYTE          mLOG_NO3INPUT_RECORD[]; 
//extern BYTE          mLOG_NO4INPUT_RECORD[]; 
//extern BYTE          mLOG_NO1OUTPUT_RECORD[];
//extern BYTE          mLOG_NO2OUTPUT_RECORD[];
//extern BYTE          mLOG_NO3OUTPUT_RECORD[];
//extern BYTE          mLOG_NO4OUTPUT_RECORD[];



#endif




