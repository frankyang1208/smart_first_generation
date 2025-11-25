/*********************************************************************
 *
 *       Headers for COntact Closure Over Ethernet(Master) App
 *
 *********************************************************************
 * FileName:        Application.h
 * Dependencies:    Compiler.h
 * Processor:       PIC24F
 * Compiler:        Microchip C30 v3.12 or higher
 * Company:         RLH Industries, Inc.
 *
 * Author               Date       Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Frank K. Yang	Jun/26/14  Initial
 ********************************************************************/


#ifndef _APPLICATION_H
#define _APPLICATION_H

#define USER_APP_RESET_ADDRESS 	    (0x9D006000 + 0x1000)
#define BOOTLOADER_RESET_ADDRESS 	  (0xBFC00000)

#define CONTACT_CTR_AUTO            (0ul)
#define CONTACT_CTR_OFF             (1ul)
#define CONTACT_CTR_ON              (2ul)


#define CONTACT_STATE_ON           (1ul)
#define CONTACT_STATE_OFF          (0ul)
                                   
                                   
#define MAX_CONTACT_NUM            (8ul)
//#define MAX_INPUT_NUM              (8ul)

//extern BYTE gCurrentContactState;
//#define CurrentInputState  gCurrentContactState

#define SUCCESS                     (0x01)
#define LED_ON                      (1ul)
#define LED_OFF                     (0ul)

#define AUTO_METHOD                 (0ul)
#define TURN_OFF                    (1ul)
#define TURN_ON                     (2ul)

#define CONTACT_NO1                 (0ul)
#define CONTACT_NO2                 (1ul)
#define CONTACT_NO3                 (2ul)
#define CONTACT_NO4                 (3ul)

#define DETECT                      (0ul)
#define MANUAL                      (1ul)

#define SMTP_NO_SECURITY            (0)
#define SMTP_SSL                    (1)
#define SMTP_TLS                    (2)

#define TRAP_STATE                  (0)
#define TRAP_SUBJECT                (1)

#define EMAIL_CONTACT              (0ul)
#define EMAIL_TEST                 (1ul)
#define EMAIL_LINK_DOWN            (2ul)
#define EMAIL_LINK_UP              (3ul)

#define ON                        (1ul)
#define OFF                       (0ul)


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
                unsigned char vContact1 : 1;
                unsigned char vContact2 : 1;
                unsigned char vContact3 : 1;
                unsigned char vContact4 : 1;
                unsigned char vContact5 : 1;
                unsigned char vContact6 : 1;
                unsigned char vContact7 : 1;
                unsigned char vContact8 : 1;		
        } bits;
} t_ContactCtr_IsEmail;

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
} t_bContactMsgInEEPROM;


typedef union
{
        unsigned char Val;
        struct 
        {
                unsigned char vSubject1 : 1;
                unsigned char vSubject2 : 1;
                unsigned char vSubject3 : 1;
                unsigned char vSubject4 : 1;
                unsigned char vSubject5 : 1;
                unsigned char vSubject6 : 1;
                unsigned char vSubject7 : 1;
                unsigned char vSubject8 : 1;		
        } bits;
} t_bSubjectInEEPROM;


typedef union
{
        unsigned char Val;
        struct 
        {
                unsigned char vRev1 : 1;
                unsigned char vRev2 : 1;
                unsigned char vRev3 : 1;
                unsigned char vRev4 : 1;
                unsigned char vRev5 : 1;
                unsigned char vRev6 : 1;
                unsigned char vRev7 : 1;
                unsigned char vRev8 : 1;		
        } bits;
} t_bReverseInEEPROM;



typedef union
{
        unsigned char Val;
        struct 
        {
                unsigned char vInput1 : 1;
                unsigned char vInput2 : 1;
                unsigned char vInput3 : 1;
                unsigned char vInput4 : 1;
                unsigned char vInput5 : 1;
                unsigned char vInput6 : 1;
                unsigned char vInput7 : 1;
                unsigned char vInput8 : 1;		
        } bits;
} t_bEnableInput;


typedef union
{
        unsigned char Val;
        struct 
        {
                unsigned char Input1 : 1;
                unsigned char Input2 : 1;
                unsigned char Input3 : 1;
                unsigned char Input4 : 1;
                unsigned char Input5 : 1;
                unsigned char Input6 : 1;
                unsigned char Input7 : 1;
                unsigned char Input8 : 1;		
        } bits;
} t_PortA;


extern  t_ContactCtr_IsEmail ContactCtr_IsEmail;

extern  t_bContactMsgInEEPROM  ContactMsgInEEPROM;

extern  t_bSubjectInEEPROM   SubjectInEEPROM;

extern  t_bReverseInEEPROM   ReverseInEEPROM;

extern  t_bEnableInput  EnableInput;

#define QUEUE_LENGTH    (15u)

typedef struct
{
   BYTE front;
   BYTE rear;
   BYTE size;
   BYTE state[QUEUE_LENGTH];
   BYTE list[QUEUE_LENGTH];
   BYTE type[QUEUE_LENGTH];
   BYTE eventtime[QUEUE_LENGTH][20]; 	
} t_emailqueue;

extern BYTE          IsEmailServerChanged;

extern t_emailqueue  EmailQueue;

#define CONNECTION_LENGTH  (10u)

typedef struct
{
   WORD  recordtimes;
   BYTE  IP[CONNECTION_LENGTH];
   BYTE  state[CONNECTION_LENGTH];
   BYTE  eventtime[CONNECTION_LENGTH][20]; 	
} t_connect;

extern t_connect Connection;

#define POSITION   (Connection.recordtimes % CONNECTION_LENGTH)


extern BYTE TimeZone, IsDSTAdjust, IsSync, IsSubmitbyUser;

extern BYTE bPasswordInEPROM;
extern BYTE bContactWriteEPROMSuccess;
extern BYTE StringBuffer[];
extern BYTE LocalBuffer[];

extern BYTE ContactCtr_Method[]; 
extern BYTE Contact_CurrState[]; 
extern BYTE ContactControl_Email;  
extern WORD ContactAlarmTimes[];
 
extern BYTE NTP_Server[];
extern WORD NTP_Port;
extern BYTE bNTPInEPROM[];

#if !defined(SNMP_TRAP_DISABLED)
extern WORD        snmp_agent_port;    // (161)
extern WORD        snmp_nms_port; 
extern WORD        snmp_nms_port2;
extern TRAP_INFO   trapInfo;

#define TRAP_QUEUE_LENGTH    (10u)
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
extern BYTE         TrapBuffer_First[][SUBJECT_LEN];
extern BYTE         TrapBuffer_Second[][SUBJECT_LEN];
#endif

extern UDP_SOCKET SNMPAgentSocket;

extern BYTE PreviousContactState;
extern BYTE CurrentContactState;

extern BYTE FirstTimeConnection;
extern BYTE Contact_EventTime[];


//extern BYTE Socket_bEmailOn;
extern BYTE SocketBuffer[];

typedef enum
{
        BSD_START =0,
        BSD_CONNECT,
        BSD_SEND,
        BSD_ACK

} t_BSDMasterState;

#define TCP_NETWORKING         (0u)
#define MULTICAST_NETWORKING   (1u)

extern BYTE PreNetworking;
extern BYTE IsSynEvent2Output;
extern BYTE IsEnableLinkAlarm;

typedef struct
{
   BYTE  Socket;
   t_BSDMasterState SM;
   BYTE  IsSendEvent2Slave;
   BYTE  IsBuildConnection;
   BYTE  ValidConnection;
   BYTE  LasttimeConnection;
}  t_socket;


// Definition to represent an IP address
#define IP_ADDR		DWORD_VAL


extern t_socket MasterSocket,MulticastSocket;

extern IP_ADDR ReceiverIP, MulticastIP;
extern WORD    SocketPort, MulticastPort;
extern BYTE    IsMulticast;


//#define MulticastIP    (ReceiverIP[3])
//#define MulticastPort   (SocketPort[3])
extern BYTE EmailSentSuccessfully;

//extern BYTE IsSaveEvent;

#if defined(STACK_USE_MODBUS_TCP_SERVER)
  extern BYTE IsChangedModbusPort;
  extern BYTE EnableModBus;
  extern WORD MODBUS_Port;
  extern BYTE MODBUS_len;
  extern WORD MODBUS_Base;
  extern BYTE bMODBUSInEPROM;
  extern BYTE bMODBUSBaseInEPROM;
#endif




#define MAX_INPUT_NUM      (8ul)
extern BYTE gCurrentContactState;
#define CurrentInputState  gCurrentContactState

/*************************************************************************
* Socket:              Server Socket ID;  
* IsBuildConnection:   Need to build a new socket?
* ValidConnection:     Connection built by this ID is a valid connection?
* IsRxNewPacket:       Is there a new packet from this socket?
* LasttimeConnection:  To record the connection event
**************************************************************************/
typedef enum 
{
	SM_HOME = 0,
	SM_LISTENING,
        SM_CLOSING
} t_TCPServerState;


typedef struct
{
   t_TCPServerState  TCPServerState;
   BYTE  Socket;
   BYTE  IsBuildConnection;	
   BYTE  ValidConnection;
   BYTE  LasttimeConnection;
   BYTE  IsRxNewPacket;
}  t_server_socket;


#if defined(STACK_USE_DNPV3)
extern t_server_socket DNPv3ServerSocket;
extern BYTE            IsResetDNPSocket;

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


#define DNP_QUEUE_LEN       20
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
                 
//struct           
//{                
//    BYTE         prefunc;
//    t_smYK       sm;
//    BYTE         state;   //nomal or trip relay state
//    BYTE         close_st;  //close relay state
//    DWORD        timer;
//    t_actqueue   q[DNP_QUEUE_LEN];
//    BYTE         front;
//    BYTE         rear;
//    int          size;	
//} YKCtr[MAX_OUTPUT_NUM];



typedef struct
{
    BOOL         isChange;
    BOOL         status;
    BYTE         index;
    rtccTime     eventTime;
    rtccDate     eventDate;
}   t_IOStatus;

t_IOStatus dnpioStatus[MAX_INPUT_NUM];
#endif

extern BYTE mLOG_NO1CONTACT_RECORD[];  
extern BYTE mLOG_NO2CONTACT_RECORD[];
extern BYTE mLOG_NO3CONTACT_RECORD[];
extern BYTE mLOG_NO4CONTACT_RECORD[];
extern BYTE mLOG_NO5CONTACT_RECORD[];
extern BYTE mLOG_NO6CONTACT_RECORD[];
extern BYTE mLOG_NO7CONTACT_RECORD[];
extern BYTE mLOG_NO8CONTACT_RECORD[];

#endif // _APPLICATION_H


