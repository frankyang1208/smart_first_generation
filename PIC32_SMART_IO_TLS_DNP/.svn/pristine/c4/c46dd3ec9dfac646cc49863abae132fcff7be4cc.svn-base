#define __DNPV3_H

#pragma pack(1)  
  
#define DNP_ASDU_LEN                 800   
#define DNP_APDU_LEN                 400  //一个独立的应用分段的长度(AC[1]+AFUNC[1]+DATA[8192])  
#define DNP_TRAN_LAYER_LEN           250  //249+1 传输层长度  
#define DNP_LINK_LAYER_LEN           292  //链路层字节数     [With CRC]//链路帧最大字节数 10+(250/16+1)*18=298  
#define DNP_LINK_LAYER_BLOCK_BYTES   282  //链路层数据块字节数[With CRC]       
#define DNP_MINIMUM_LEN                5
  
  
//同步头字节(0x6405)  
#define DNP_SYSNC1      0x05  
#define DNP_SYSNC2      0x64  
  
#define SECONDARY       0  //PRM=0    
#define PRIMARY         1  //PRM=1      
//控制字节位定义/////////  
#define bDIR  0x80         
#define bPRM  0x40  
#define bFCB  0x20  
#define bFCV  0x10  
#define bRES  0x20  
#define bDFC  0x10  

  
#define DLDIR(x)   (x&bDIR)       
#define DLPRM(x)   (x&bPRM)  
#define DLFCB(x)   (x&bFCB)  
#define DLFCV(x)   (x&bFCV)  
#define DLDFC(x)   (x&bDFC)  
#define DLFUNC(x)  (x&0x0f)         
         
/*************** transport layer **************/  
#define tSEQ      0x3f     // trans layer sequence   bit      
#define tFIR      0x40     // begin flag bit    
#define tFIN      0x80     // end   flag bit   
#define THSEQ(x)  (x&tSEQ)  
#define THFIR(x)  (x&tFIR)  
#define THFIN(x)  (x&tFIN)  
  
/***************  application layer ***********/  
#define aSEQ1     0x0f     // application layer response sequence  bit  
#define aSEQ2     0x1f     // unsolicited sequence bit  
#define aCON      0x20     // control bit   
#define aFIN      0x40   // end flag bit  
#define aFIR      0x80   // begin flag bit  
#define APSEQ1(x) (x&aSEQ1)  
#define APSEQ2(x) (x&aSEQ2)   
#define APSEQ(x)  (x&aSEQ2)   
#define APCON(x)  (x&aCON)  
#define APFIN(x)  (x&aFIN)  
#define APFIR(x)  (x&aFIR)  
  
#define FIR_FIRST_FRAGMENT    1
#define FIN_LAST_FRAGMENT     1


#ifndef MIN
   #define MIN(x,y) ((x)<(y)?(x):(y)) 
#endif 

#ifndef MAX
   #define MAX(x,y) ((x)>(y)?(x):(y))
#endif

typedef struct _tRUN_PORT
{  
   BYTE   buflen; 
   BYTE   bufpos;
   BYTE   bufdata[DNP_LINK_LAYER_LEN]; 
} RUN_PORT; 

RUN_PORT gmRunPort;
  
typedef  struct{  
   BYTE     h05;  
   BYTE     h64;  
   BYTE     hlen;      
   BYTE     hctrl;  
   BYTE     hdes_l;    
   BYTE     hdes_h;    
   BYTE     hsrc_l;  
   BYTE     hsrc_h;  
   BYTE     hCRC_l;  
   BYTE     hCRC_h;  
   BYTE     data[DNP_LINK_LAYER_LEN];  //DNP_LINK_LAYER_LEN-10 OK  
}DNP_LPDU;//Dat Link Layer(Includes CRC)  
  
//transport layer  
typedef struct{  
   BYTE    TH;  
   BYTE    tData[DNP_TRAN_LAYER_LEN];//DNP_TRAN_LAYER_LEN-1 OK  
}DNP_TLAYER;   

DNP_TLAYER tx_trdata, rx_trdata;
  
//一个应用层是一个应用分段，包含完整的用户数据，它在传输层被组成多个传输帧，分别被链路层发送  
//多个传输帧被组成一个完整的应用分段，进行用户数据处理  
//当一个发送的应用层不能被一个传输层一次送出时，用户程序需要记录传输序列和发送应用层的字节位置号  

//一个独立的应用分段缓存区  
typedef struct{  
   BYTE    AC;  
   BYTE    FC;  
   BYTE    aData[DNP_APDU_LEN]; //DNP_APDU_LEN-4 OK  
}DNP_ALAYER;//应用层   
//一个应用层是一个应用分段，包含完整的用户数据，它在传输层被组成多个传输帧，分别被链路层发送  
//多个传输帧被组成一个完整的应用分段，进行用户数据处理  
//当一个发送的应用层不能被一个传输层一次送出时，用户程序需要记录传输序列和发送应用层的字节位置号 

#pragma pack()  


enum LinkStatus 
{  
        LST_OFFLINE  =  0, //链路离线  
        LST_WAIT     =  1, //等待重发  
        LST_ONLINE   =  2, //链路在线  
        LST_BUSY     =  3 //链路忙
};  
//--------------------------------------------------------------------------------------------------------------------------------------------------  
  

  
//DNP规约缓存区  
//typedef 
struct //_DNPBUF
{  
       BYTE      DIR;                         //链路方向 1:主站       0:从站  
       WORD      SrcAddr,DesAddr;            //源站址/目的站址 
        
       //---------------------------------------------------------------------------------------------------------------------------------  
       BYTE      *L_SendBuf; //[DNP_LINK_LAYER_LEN];//链路发送帧(需要确认/响应的帧)  
       size_t    L_SendLen;                   //发送帧字节数  
       BYTE      L_SendFcb;                   //链路发送帧计数  
       BYTE      L_RecvFcb;                   //链路接收帧计数  
       BYTE      L_SendDfc;                   //本地(待发送)的链路/进程空闲状态  
       BYTE      L_RecvDfc;                   //对方(已接收)的链路/进程空闲状态  
       BYTE      L_Status;                    //链路通讯连接状态(0:链路离线 1:等待重发 2:链路在线,3:链路忙)       
       //DWORD     L_DelayWait ;                //链路确认等待延时 
       DWORD     L_WaitClock;  
       UINT      L_ReSendCnt ;                //重复发送次数
          
       //-------------------------------------------------------------------------------------------------------------------------------  
       BYTE      T_RecvSeq,T_SendSeq;         //数据接收发送序列号0--63  
       //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------  
         
       BYTE      A_RecvBufST,A_SendBufST;     //接收 发送缓存区状态 0 空闲  1 已填充   2 正在处理   3 处理完毕   
       BYTE      A_SendSeq1,A_SendSeq2;       //应用层最近序列(0-15 请求响应 /16-31 非请求响应 )     
       BYTE      A_RecvSeq1,A_RecvSeq2;  
       BYTE      A_Solicited;                 //主动上送  
       //UINT      A_Cnt;                       //计时器     
       UINT      A_DelayCon;                  //应用层等待确认延时
       DWORD     A_DelayTimer;  
       BYTE      *A_YKBuf;  
       size_t    A_YKLen;   
       size_t    APDURecvPos,APDUSendPos;       //当前数据索引(指向A_RecvBuf ,A_SendBuf)   
       BYTE      *APDURecvBuf; //[DNP_APDU_LEN];     //接收的一个完整应用分段缓存区  
       size_t    APDURecvLen;                   //接收的一个完整应用分段字节数  
       BYTE      *APDUSendBuf; //[DNP_APDU_LEN];     //发送的一个完整应用分段缓存区  
       size_t    APDUSendLen;                   //发送的一个完整应用分段字节数  
        
       BYTE      ASDUFilled;              //ASDUBuf中尚有未发送的数据   
       BYTE      ASDUFunc;   
       BYTE      *ASDUBuf; //[DNP_ASDU_LEN];//需要发送的应用服务数据  
       size_t    ASDULen;  
       size_t    ASDUPos; 
       BYTE      isResponse;
         
       WORD      A_IInWord;                   //本地内部状态  
} pdnp; //DNPBUF;  
  
//DNPBUF *My_DNP_bufptr;
  
/***************** application function * 
#define AP_CONFIRM_CODE                 0  //对分段报文的确认，不需响应此报文  
#define AP_READ_CODE                    1  //读  
#define AP_WRITE_CODE                   2  //写，下装参数  
#define AP_SELECT_CODE                  3  //遥控选择  
#define AP_OPERATE_CODE                 4  //遥控选择后执行  
#define AP_DIRECT_OPERATE_CODE          5  //直接操作  
#define AP_DIRECT_OPERATE_NO_RESP_CODE  6  //直接操作，无确认  
#define AP_FREEZE_CODE                  7  //立即冻结 指定的对象于一个缓存  
#define AP_FREEZE_NO_RESP_CODE          8  //立即冻结 指定的对象于一个缓存，无确认  
#define AP_FREEZE_CLEAR_CODE            9  //冻结与清除  
#define AP_FREEZE_CLEAR_NO_RESP_CODE    10 //冻结与清除，无确认  
#define AP_FREEZE_TIME_CODE             11 //有时间的冻结  
#define AP_FREEZE_TIME_NO_RESP_CODE     12 //有时间的冻结，无确认  
#define AP_COLD_RESTART_CODE            13 //冷再启动  
#define AP_WARM_RESTART_CODE            14 //暖再启动  
#define AP_INIT_DATA_CODE               15 //将数据初始化到缺省值  
#define AP_INIT_APP_CODE                16 //初始化应用程序  
#define AP_START_APP_CODE               17 //启动应用程序  
#define AP_STOP_APP_CODE                18 //停止应用程序  
#define AP_SAVE_CONFIG_CODE             19 //保存组态  
#define AP_ENABLE_UNSOLICITED_CODE      20 //允许非请响应  
#define AP_DISABLE_UNSOLICITED_CODE     21 //停用非请报文  
#define AP_ASSIGN_CLASS_CODE            22 //分配等级  
#define AP_DELAY_MEASUREMENT_CODE       23 //延迟测量   
  
#define AP_RESPONSE_CODE                129 //响应  
#define AP_UNSOLICITED_CODE             130 //非请响应 
 *****/
#define AST_EMPTY   0  //应用层缓存区为空  
#define AST_READY   1  //应用层缓存区已填充未处理  
#define AST_DOING   2  //应用层缓存区正在处理  
#define AST_DONE    3  //应用层缓存区已经处理  
#define AST_WAITACK 4  //应用层缓存区等待确认(始终不舍弃此应用分段)  

//时间设置常量  
#define ATI_DELAYCON   10000 //100*10=1sec   //应用层确认等待  
#define LTI_DELAYCON   10000 //100*10=1sec  //链路确认等待 

enum AppControlMasks {
	ACM_FIR = 0x80,
	ACM_FIN = 0x40,
	ACM_CON = 0x20,
	ACM_UNS = 0x10,
	ACM_SEQ = 0x0F
};


enum IINMasks {
	IIN_ALL_STATIONS          = 0x0001,
	IIN_CLASS1_EVENTS         = 0x0002,
	IIN_CLASS2_EVENTS         = 0x0004,
	IIN_CLASS3_EVENTS         = 0x0008,
	IIN_NEED_TIME             = 0x0010,
	IIN_LOCAL_CONTROL         = 0x0020,
	IIN_DEVICE_TROUBLE        = 0x0040,
	IIN_DEVICE_RESTART        = 0x0080,
	IIN_FUNC_NOT_SUPPORTED    = 0x0100,
	IIN_OBJECT_UNKNOWN        = 0x0200,
	IIN_PARAM_ERROR           = 0x0400,
	IIN_EVENT_BUFFER_OVERFLOW = 0x0800,
	IIN_ALREADY_EXECUTING     = 0x1000,
	IIN_CONFIG_CORRUPT        = 0x2000,
	IIN_RESERVED1             = 0x4000,
	IIN_RESERVED2             = 0x8000
};

enum AppFunctionCodes {
        AP_CONFIRM_CODE                = 0,  //对分段报文的确认，不需响应此报文        
        AP_READ_CODE                   = 1,  //读                                      
        AP_WRITE_CODE                  = 2,  //写，下装参数                            
        AP_SELECT_CODE                 = 3,  //遥控选择                                
        AP_OPERATE_CODE                = 4,  //遥控选择后执行                          
        AP_DIRECT_OPERATE_CODE         = 5,  //直接操作                                
        AP_DIRECT_OPERATE_NO_RESP_CODE = 6,  //直接操作，无确认                        
        AP_FREEZE_CODE                 = 7,  //立即冻结 指定的对象于一个缓存           
        AP_FREEZE_NO_RESP_CODE         = 8,  //立即冻结 指定的对象于一个缓存，无确认   
        AP_FREEZE_CLEAR_CODE           = 9,  //冻结与清除                              
        AP_FREEZE_CLEAR_NO_RESP_CODE   = 10, //冻结与清除，无确认                      
        AP_FREEZE_TIME_CODE            = 11, //有时间的冻结                            
        AP_FREEZE_TIME_NO_RESP_CODE    = 12, //有时间的冻结，无确认                    
        AP_COLD_RESTART_CODE           = 13, //冷再启动                                
        AP_WARM_RESTART_CODE           = 14, //暖再启动                                
        AP_INIT_DATA_CODE              = 15, //将数据初始化到缺省值                    
        AP_INIT_APP_CODE               = 16, //初始化应用程序                          
        AP_START_APP_CODE              = 17, //启动应用程序                            
        AP_STOP_APP_CODE               = 18, //停止应用程序                            
        AP_SAVE_CONFIG_CODE            = 19, //保存组态                                
        AP_ENABLE_UNSOLICITED_CODE     = 20, //允许非请响应                            
        AP_DISABLE_UNSOLICITED_CODE    = 21, //停用非请报文                            
        AP_ASSIGN_CLASS_CODE           = 22, //分配等级                                
        AP_DELAY_MEASUREMENT_CODE      = 23, //延迟测量                                
                                                                                     
        AP_RESPONSE_CODE               = 129, //响应                                   
        AP_UNSOLICITED_CODE            = 130 //非请响应                               

};


// Sizes of various part of link frames
enum LinkSizes {
	LS_MIN_LENGTH            = 5,
	LS_MAX_LENGTH            = 255,
	LS_HEADER_SIZE           = 10,
	LS_DATA_BLOCK_SIZE       = 16,
	LS_CRC_SIZE              = 2,
	LS_DATA_PLUS_CRC_SIZE    = 18,
	LS_MAX_USER_DATA_SIZE    = 250,
	LS_MAX_FRAME_SIZE        = 292,	//10(header) + 250 (user data) + 32 (block CRC's) = 292 frame bytes
};

// Indices for use with buffers containing link headers
enum LinkHeaderIndex {
	LI_START_05    = 0,
	LI_START_64    = 1,
	LI_LENGTH      = 2,
	LI_CONTROL     = 3,
	LI_DESTINATION = 4,
	LI_SOURCE      = 6,
	LI_CRC         = 8
};

/** These func codes are a little different then those defined in the specification for the following reason.
	For simplicity the PRM bit is included to make the Pri-To-Sec and Sec-To-Pri codes non-overlapping
	This is much simplier and for all intents and purposes you don't have to deal with the PRM bit anymore.

	No implementation of function code 1:

	2004-03-29_DNP3_Doc_Library.pdf: Page 526.
	DNP3 does not define any action associated with the Data Link Layer Reset User Process request function
	code. Support of this function is not required. Function code 1 is now obsolete.
	*/
enum LinkFuncCodes_Pri2Sec {
	// Pri-To-Sec functions, add 0x40 to each to for the PRM bit
	FC_PRI_RESET_LINK_STATES     = 0x00,
	FC_PRI_RESET_APP_STATES      = 0x01,
	FC_PRI_TEST_LINK_STATES      = 0x02,
	FC_PRI_CONFIRMED_USER_DATA   = 0x03,
	FC_PRI_UNCONFIRMED_USER_DATA = 0x04,
	FC_PRI_REQUEST_LINK_STATUS   = 0x09,
	// Used as an error code for return values
	FC_PRI_INVALID               = 0xFF
};

enum LinkFuncCodes_Sec2Pri {
	// Sec-to-Pri functions, just as in the specification
	FC_SEC_ACK               =     0x00,
	FC_SEC_NACK              =     0x01,
	FC_SEC_LINK_STATUS       =     0x0B,
	FC_SEC_NOT_SUPPORTED     =     0x0F,

	// Used as an error code for return values
	FC_SEC_INVALID           =     0xFF
};

//Data Link Layer function code  
#define FUNC_RESET_DL      0 //重启远方链路      CON  
#define FUNC_RESET_APP     1 //重启远方应用程序  CON  
#define FUNC_TST_DLST      2 //链路测试功能      CON  
#define FUNC_USER_DATA     3 //用户数据          CON  
#define FUNC_UNACK_DATA    4 //不确认用户数据    NACK  
#define FUNC_REQ_DLKST     9 //请求链路状态      ACK  
//Data Link Layer confirm code  
#define FUNC_ACK         0  //正确接收数据  
#define FUNC_NACK        1  //信息未收到，链路忙  
#define FUNC_ACK_DLKST   11 //响应链路状态(DFC=0或DFC=1)  


// Masks for use with the CONTROL byte
enum LinkControlMask {
	MASK_DIR = 0x80,
	MASK_PRM = 0x40,
	MASK_FCB = 0x20,
	MASK_FCV = 0x10,
	MASK_FUNC = 0x0F,
	MASK_FUNC_OR_PRM = MASK_PRM | MASK_FUNC
};

//Digital output Models
//There are three output models that apply to binary outputs. Descriptions of the models are as follows:
//   Activation: This output type initiates an action. For example, Initiate Test, Acknowledge Alarm, and Trip Breaker.
//   Complementary Latch: This output type remains latched in an active or non-active state depending on 
//                        which command is received. For example, Illumination On-Off, Enable-Disable, and Auto-Manual.
//   Complementary Two-Output: This output type sets either a close or trip output momentarily active depending on which command is received. 
//                             For example, Run-Stop Motor, Trip-Close Breaker, Raise-Lower Transformer Tap, and Open-Close Valve.
enum DO_MODEL {
	DO_ACTIVATION    = 0,
	DO_COMPLEMENTARY_LATCH    = 1,
	DO_COMPLEMENTARY_2_OUTPUT      = 2,
};

//Trip/CLose relay 
enum TC {
      TC_NULL  = 0,
      TC_CLOSE = 1,
      TC_TRIP  = 2,	
};


WORD mpCrcTable[256];

unsigned char qc;  //Qualifier code
/***
extern t_server_socket DNPv3ServerSocket;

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
#define DNP_SELECT_EXPIRE   (dnpCtr.timeout)
#define QUEUE_HEAD          (q[YKCtr[i].front])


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
****/

BYTE GetFuncByte(BYTE ctrl);
BOOL IsFromMaster(BYTE ctrl) ;
BOOL IsPriToSec(BYTE ctrl);
BOOL IsFcbSet(BYTE ctrl);
BOOL IsFcvDfcSet(BYTE ctrl);
BOOL ValidLength(BYTE aLength);
BOOL IsFcvDfcSet(BYTE ctrl);
BOOL IsFcbSet(BYTE ctrl);
BOOL DNPv3_Init(void);
void DNPv3FreeDynAllocMem(void);
void DNP_ReSendLink(void);
WORD DNP_GetIIns(void) ;
int  DNP_LinkSend(BYTE dlFunc, BYTE dlPrm, BYTE *trdata, size_t trlen);
int  DNP_Fill_APDU(BYTE aFir, BYTE aFin, BYTE aFunc, BYTE *pAsdu, WORD Len);
void DNP_aSend(void);
void DNP_Respond_APCI(void);
void DNP_Confirm_APCI(void);
void DNP_ACK(void);
void DNP_NACK(void);
void DNP_Respond_LST(void);
void DNP_ResetDlk(void);
void DNP_AckReset(void);
void DNP_RTU_Send_Frame(void);
void DNP_RTU_PROCESS_DLINKPacket(DNP_LPDU *lpdu, int datalen);
int DNP_AppDataLen(BYTE Len);
int DNP_GetLinkLayerData(BYTE *buf, size_t buflen, DNP_TLAYER *ptrdata);
int DNP_GetTransLayerData(DNP_TLAYER *ptrdata,int trlen);
void DNP_Unsolicited_AllData(void);
void DNP_YKOP(BYTE aFunc,short Ob, BYTE *data, int datalen);
void DNP_YK_BACK(void);
void DNP_YK_Execute(void);
int DNP_YK_Add2Queue(BYTE, BYTE, BYTE, BYTE, BYTE, DWORD_VAL, DWORD_VAL);
int DNP_Respond_Data(BYTE grp,BYTE var);
void DNP_Respond_Class(void);
void DNP_Respond_Change(void);
int DNP_Respond_AppLayer(void);
int DNP_Respond_DelayTime(BYTE *buf);
int DNP_SetTime(BYTE *data, int Len);
size_t DNP_Respond_Object(BYTE *data, size_t datalen, BYTE aFunc, BYTE grp, BYTE var, BYTE ob_ind_size); //, long start, long count);
size_t Getdigit0101(BYTE *buf);
size_t Getdigit0102(BYTE *buf);
size_t Getdigit0201(BYTE *buf);
size_t Getdigit0202(BYTE *buf);
size_t GetDigit0A01(BYTE *buf);
size_t GetDigit0A02(BYTE *buf);
size_t GetProfile5201(BYTE *buf);
WORD crc_ccitt(BYTE *q, int len);
WORD crc16(const BYTE *buf, WORD length);
WORD CalcCRC(const BYTE* aInput, size_t aLength); //, WORD aStart);
void InitCrcTable(WORD* apTable, unsigned int aPolynomial);
void AddCRC(BYTE * aInput, size_t aLength);
BOOL IsCorrectCRC(const BYTE *aInput, size_t aLength);
void DNPv3TCPClient(void);
void Write_DNPv3_ETH(BYTE *buf, size_t len);
void DNP_RTU_Get_Frame(void);
void DNPv3_Task(void);


//WORD CalCrcCCITT(const BYTE* aInput, size_t aLength);
//void init_crcccitt_tab( void );
//void init_crc16_tab( void );

void testCRC(void);

//#endif  




