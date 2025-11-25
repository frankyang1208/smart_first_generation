/*********************************************************************
 *
 *	Simple Mail Transfer Protocol (SMTP) Client
 *	Module for Microchip TCP/IP Stack
 *   -Provides ability to send Emails
 *	 -Reference: RFC 2821
 *
 *********************************************************************
 * FileName:        SMTP.c
 * Dependencies:    TCP, ARP, DNS, Tick
 * Processor:       PIC18
 * Compiler:        Microchip C18 v3.30 or higher
  * Company:         RLH Industries, Inc.
 *
 *
 * Author               Date    Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Frank K. Yang	10/5/13	rewrite for special purpose
 ********************************************************************/
#define __SMTP_C

#include "TCPIPConfig.h"

#if defined(STACK_USE_SMTP_CLIENT)

#include "TCPIP_Stack/TCPIP.h"
#include "application.h"
#include <wolfssl/ssl.h>          /* wolfSSL security library */
#include <wolfssl/wolfcrypt/error-crypt.h>
#include <wolfssl/internal.h>


extern void XEEReadStr2Buffer(DWORD Address, BYTE *Buffer, BYTE *Length);
extern BYTE XEERead1BYTE(DWORD address);
extern void muitoa(DWORD Value, BYTE* Buffer);
extern BOOL IsSet(const BYTE a, BYTE i);

/****************************************************************************
  Section:
	SMTP Client Configuration Parameters
  ***************************************************************************/
#define SMTP_PORT			 25					// Default port to use when unspecified
#define SMTP_SERVER_REPLY_TIMEOUT	(TICK_SECOND*8)		// How long to wait before assuming the connection has been dropped (default 8 seconds)


/****************************************************************************
  Section:
	SMTP Client Public Variables
  ***************************************************************************/
// The global set of SMTP_POINTERS.
// Set these parameters after calling SMTPBeginUsage successfully.
SMTP_POINTERS SMTPClient;

BYTE          RxRawDataBuff[250];
WOLFSSL*      Myssl;    /* create WOLFSSL object */
WOLFSSL_CTX*  Myctx;


/****************************************************************************
  Section:
	SMTP Client Internal Variables
  ***************************************************************************/
static IP_ADDR SMTPServer;						// IP address of the remote SMTP server
TCP_SOCKET MySMTPSocket = INVALID_SOCKET;	// Socket currently in use by the SMTP client
TCP_SOCKET MySocket = INVALID_SOCKET;	// Socket currently in use by the SMTP client


// State machine for the CR LF Period replacement
// Used by SMTPPut to transparently replace "\r\n." with "\r\n.."
static union
{
	BYTE *Pos;
	enum
	{
		CR_PERIOD_SEEK_CR = 0,		// Idle state, waiting for '\r'
		CR_PERIOD_SEEK_LF,			// "\r" has been written, so check next byte for '\n'
		CR_PERIOD_SEEK_PERIOD,		// "\r\n" has been written, so check next byte for '.'
		CR_PERIOD_NEED_INSERTION	// "\r\n." has been written, so an additional '.'
									//   must be written before the next byte.
	} State;
} CRPeriod;

// State of the transport for the SMTP Client
static enum
{
	TRANSPORT_HOME = 0,			// Idle state
	TRANSPORT_BEGIN,			// Preparing to make connection
	TRANSPORT_NAME_RESOLVE,		// Resolving the SMTP server address
	TRANSPORT_OBTAIN_SOCKET,	// Obtaining a socket for the SMTP connection
	//#if defined(STACK_USE_SSL_CLIENT)
	TRANSPORT_SECURING_SOCKET,	// Securing the socket for the SMTP over SSL connection
	//#endif
	TRANSPORT_SOCKET_OBTAINED,	// SMTP connection successful
	TRANSPORT_CLOSE				// STMP socket is closed
} TransportState = TRANSPORT_HOME;

// Message state machine for the SMTP Client
static enum
{
	SMTP_HOME = 0,				// Idle start state for SMTP client (application is preparing message)
	SMTP_HELO,					// HELO is being sent to server
	SMTP_HELO_ACK,				// Received an ACK for the HELO
	SMTP_STARTTLS,                          //START TLS
	SMTP_STARTTLS_READY,                    //TLS is ready
	SMTP_AUTH_LOGIN,			// Requesting to log in
	SMTP_AUTH_LOGIN_ACK,		// Log in request accepted
	SMTP_AUTH_USERNAME,			// Sending user name
	SMTP_AUTH_USERNAME_ACK,		// User name accepted
	SMTP_AUTH_PASSWORD,			// Sending password
	SMTP_AUTH_PASSWORD_ACK,		// Password was accepted
	SMTP_MAILFROM,				// Sending inital MAIL FROM command
	SMTP_MAILFROM_ACK,			// MAIL FROM was accepted
	SMTP_RCPTTO_INIT,			// Preparing to send RCPT TO
	SMTP_RCPTTO,				// Sending RCPT TO command
	SMTP_RCPTTO_ACK,			// RCPT TO was accepted
	SMTP_RCPTTO_ISDONE,			// Done sending RCPT TO commands
	SMTP_RCPTTOCC_INIT,			// Preparing to send RCPT TO CC commands
	SMTP_RCPTTOCC,				// Sending RCPT TO CC commands
	SMTP_RCPTTOCC_ACK,			// RCPT TO CC was accepted
	SMTP_RCPTTOCC_ISDONE,		// Done sending RCPT TO CC
	SMTP_RCPTTOBCC_INIT,		// Preparing to send RCPT TO BCC commands
	SMTP_RCPTTOBCC,				// Sending RCPT TO BCC commands
	SMTP_RCPTTOBCC_ACK,			// RCPT TO BCC was accepted
	SMTP_RCPTTOBCC_ISDONE,		// Done sending RCPT TO BCC
	SMTP_DATA,					// Sending DATA command
	SMTP_DATA_ACK,				// DATA command accpted
	SMTP_DATA_HEADER,			// Sending message headers
	SMTP_DATA_BODY_INIT,		// Preparing for message body
	SMTP_DATA_BODY,				// Sending message body1
	SMTP_DATA_BODY_ACK,
	
	SMTP_QUIT_INIT,				// Sending QUIT command
	SMTP_QUIT					// QUIT accepted, connection closing
} SMTPState;


// State of the transport for the SMTP Client
static enum
{
	TLS_TRANSPORT_HOME = 0,			// Idle state
	TLS_TRANSPORT_BEGIN,			// Preparing to make connection
	TLS_TRANSPORT_NAME_RESOLVE,		// Resolving the SMTP server address
	TLS_TRANSPORT_OBTAIN_SOCKET,	// Obtaining a socket for the SMTP connection
	TLS_TRANSPORT_SOCKET_OBTAINED,	// SMTP connection successful
	TLS_TRANSPORT_CLOSE				// STMP socket is closed
} TLS_TransportState = TLS_TRANSPORT_HOME;



static enum
{
	TLS_SMTP_HOME = 0,				// Idle start state for SMTP client (application is preparing message)
	//TLS_SMTP_CONNECTION_ACK,
	TLS_SMTP_HELO,					// HELO is being sent to server
	TLS_SMTP_HELO_ACK,				// Received an ACK for the HELO
	TLS_SMTP_STARTTLS,                          //START TLS
	TLS_SMTP_STARTTLS_READY,                    //TLS is ready
	TLS_SMTP_AUTH_LOGIN,			// Requesting to log in
	TLS_SMTP_AUTH_LOGIN_ACK,		// Log in request accepted
	TLS_SMTP_AUTH_USERNAME,			// Sending user name
	TLS_SMTP_AUTH_USERNAME_ACK,		// User name accepted
	TLS_SMTP_AUTH_PASSWORD,			// Sending password
	TLS_SMTP_AUTH_PASSWORD_ACK,		// Password was accepted
	TLS_SMTP_MAILFROM,				// Sending inital MAIL FROM command
	TLS_SMTP_MAILFROM_ACK,			// MAIL FROM was accepted
	TLS_SMTP_RCPTTO_INIT,			// Preparing to send RCPT TO
	TLS_SMTP_RCPTTO,				// Sending RCPT TO command
	TLS_SMTP_RCPTTO_ACK,			// RCPT TO was accepted
	TLS_SMTP_RCPTTO_ISDONE,			// Done sending RCPT TO commands
	TLS_SMTP_RCPTTOCC_INIT,			// Preparing to send RCPT TO CC commands
	TLS_SMTP_RCPTTOCC,				// Sending RCPT TO CC commands
	TLS_SMTP_RCPTTOCC_ACK,			// RCPT TO CC was accepted
	TLS_SMTP_RCPTTOCC_ISDONE,		// Done sending RCPT TO CC
	TLS_SMTP_RCPTTOBCC_INIT,		// Preparing to send RCPT TO BCC commands
	TLS_SMTP_RCPTTOBCC,				// Sending RCPT TO BCC commands
	TLS_SMTP_RCPTTOBCC_ACK,			// RCPT TO BCC was accepted
	TLS_SMTP_RCPTTOBCC_ISDONE,		// Done sending RCPT TO BCC
	TLS_SMTP_DATA,					// Sending DATA command
	TLS_SMTP_DATA_ACK,				// DATA command accpted
	TLS_SMTP_DATA_HEADER,			// Sending message headers
	TLS_SMTP_DATA_BODY_INIT,		// Preparing for message body
	TLS_SMTP_DATA_BODY,				// Sending message body1
	TLS_SMTP_DATA_BODY_ACK,
	TLS_SMTP_QUIT,				// Sending QUIT command
	TLS_SMTP_QUIT_ACK,
	TLS_SMTP_CLOSE_ALERT
} TLS_SMTPState;

// State machine for writing the SMTP message headers
static enum
{
	PUTHEADERS_FROM_INIT = 0,	// Preparing to send From header
	PUTHEADERS_FROM,			// Sending From header
	PUTHEADERS_TO_INIT,			// Preparing to send To header
	PUTHEADERS_TO,				// Sending To header
	PUTHEADERS_CC_INIT,			// Preparing to send CC header
	PUTHEADERS_CC,				// Sending CC header
	PUTHEADERS_SUBJECT_INIT,	// Preparing to send Subject header
	PUTHEADERS_SUBJECT,			// Sending Subject header
	PUTHEADERS_OTHER_INIT,		// Preparing to send additional headers
	PUTHEADERS_OTHER,			// Sending additional headers
	PUTHEADERS_DONE				// Done writing all headers
} PutHeadersState;

// State machine for writing the SMTP message headers
static enum
{
	TLS_PUTHEADERS_FROM_INIT = 0,	// Preparing to send From header
	TLS_PUTHEADERS_FROM,			// Sending From header
	TLS_PUTHEADERS_TO_INIT,			// Preparing to send To header
	TLS_PUTHEADERS_TO,				// Sending To header
	TLS_PUTHEADERS_CC_INIT,			// Preparing to send CC header
	TLS_PUTHEADERS_CC,				// Sending CC header
	TLS_PUTHEADERS_SUBJECT_INIT,	// Preparing to send Subject header
	TLS_PUTHEADERS_SUBJECT,			// Sending Subject header
	TLS_PUTHEADERS_OTHER_INIT,		// Preparing to send additional headers
	TLS_PUTHEADERS_OTHER,			// Sending additional headers
	TLS_PUTHEADERS_DONE				// Done writing all headers
} TLS_PutHeadersState;

// State machine for parsing incoming responses
static enum
{
	RX_BYTE_0 = 0,
	RX_BYTE_1,
	RX_BYTE_2,
	RX_BYTE_3,
	RX_SEEK_CR,
	RX_SEEK_LF
} RXParserState;

// State machine for parsing incoming responses
static enum
{
	TLS_RX_BYTE_0 = 0,
	TLS_RX_BYTE_1,
	TLS_RX_BYTE_2,
	TLS_RX_BYTE_3,
	TLS_RX_SEEK_CR,
	TLS_RX_SEEK_LF
} TLS_RXParserState;

// Internal flags used by the SMTP Client
static union
{
	BYTE Val;
	struct
	{
		unsigned char RXSkipResponse:1;
		unsigned char SMTPInUse:1;
		unsigned char SentSuccessfully:1;
		unsigned char ReadyToStart:1;
		unsigned char ReadyToFinish:1;
		unsigned char ConnectedOnce:1;
		unsigned char DNSDone:1;	
		unsigned char filler:1;
	} bits;
} SMTPFlags = {0x00};

static union
{
	BYTE Val;
	struct
	{
		unsigned char RXSkipResponse:1;
		unsigned char SMTPInUse:1;
		unsigned char SentSuccessfully:1;
		unsigned char ReadyToStart:1;
		unsigned char ReadyToFinish:1;
		unsigned char ConnectedOnce:1;
		unsigned char DNSDone:1;
		unsigned char filler:1;
	} bits;
} TLS_SMTPFlags = {0x00};
	
// Response code from server when an error exists
//static WORD ResponseCode;
WORD ResponseCode;

/****************************************************************************
  Section:
	SMTP Client Internal Function Prototypes
  ***************************************************************************/
static BYTE *FindEmailAddress(BYTE *str, WORD *wLen);
extern BYTE StringBuffer[];
extern BYTE bSMTPDoneFlag;

int SocketReceive(WOLFSSL* ssl, char *buf, int sz,  int sock);

int SocketSend(WOLFSSL* ssl, char *buf, int sz,  int sock);





/****************************************************************************
  Section:
	SMTP Function Implementations
  ***************************************************************************/

/*****************************************************************************
  Function:
	BOOL SMTPBeginUsage(void)

  Summary:
	Requests control of the SMTP client module.

  Description:
	Call this function before calling any other SMTP Client APIs.  This 
	function obtains a lock on the SMTP Client, which can only be used by
	one stack application at a time.  Once the application is finished
	with the SMTP client, it must call SMTPEndUsage to release control
	of the module to any other waiting applications.
	
	This function initializes all the SMTP state machines and variables
	back to their default state.

  Precondition:
	None

  Parameters:
	None

  Return Values:
	TRUE - The application has successfully obtained control of the module
	FALSE - The SMTP module is in use by another application.  Call 
		SMTPBeginUsage again later, after returning to the main program loop
  ***************************************************************************/
BOOL SMTPBeginUsage(void)
{
	if (SMTPClient.UseSecurity != 2)
	{
	    if(SMTPFlags.bits.SMTPInUse)
		      return FALSE;
		
	    if(TLS_SMTPFlags.bits.SMTPInUse)
	    {			
		            wolfSSL_free(Myssl);
                wolfSSL_CTX_free(Myctx);
                wolfSSL_Cleanup();		
		            //TCPDisconnect(MySMTPSocket);
		            TCPClose(MySMTPSocket);
		            MySMTPSocket = INVALID_SOCKET;
		            // Go back to doing nothing
		            TLS_TransportState = TLS_TRANSPORT_HOME;
		            TLS_SMTPFlags.Val = 0x00;
	    }	
	    
	    if (IsEmailServerChanged)
	     {
 		        SMTPFlags.Val = 0x00;
	          IsEmailServerChanged = FALSE;		
	     }
	     else 
	     	{
	     		  if (SMTPFlags.bits.DNSDone)
	          {
	          		 SMTPFlags.Val = 0x00;
	          		 SMTPFlags.bits.DNSDone = TRUE;
	          }
	          else 
	   		       SMTPFlags.Val = 0x00;
	     	}
	    SMTPFlags.bits.SMTPInUse = TRUE;
	    RXParserState = RX_BYTE_0;
      SMTPState = SMTP_HOME;
	    TransportState = TRANSPORT_BEGIN;
	    
	}
	else 
	{
	   if(TLS_SMTPFlags.bits.SMTPInUse)
		         return FALSE;
	   if(SMTPFlags.bits.SMTPInUse)
	   {	
		     TCPDisconnect(MySocket);
		     MySocket = INVALID_SOCKET;
		     TransportState = TRANSPORT_HOME;
     }
    // wolfSSL_free(Myssl);
     //wolfSSL_CTX_free(Myctx);
     //wolfSSL_Cleanup();		
		 //TCPClose(MySMTPSocket);
		 MySMTPSocket = INVALID_SOCKET;
		 // Go back to doing nothing
		 TLS_TransportState = TLS_TRANSPORT_BEGIN;
	   TLS_SMTPState = TLS_SMTP_HOME;
	   if (IsEmailServerChanged)
	   {
	       TLS_SMTPFlags.Val = 0x00;
	       IsEmailServerChanged = FALSE;		
	   }
	   else 
	   {
	   		  if (TLS_SMTPFlags.bits.DNSDone)
	        {
	        		 TLS_SMTPFlags.Val = 0x00;
	        		 TLS_SMTPFlags.bits.DNSDone = TRUE;
	        }
	        else 
	          TLS_SMTPFlags.Val = 0x00;
	   }
	   
	   TLS_SMTPFlags.bits.SMTPInUse = TRUE;
	   TLS_RXParserState = TLS_RX_BYTE_0;
	   SMTPFlags.Val = 0x00;
  }

	return TRUE;
}

/*****************************************************************************
  Function:
	WORD SMTPEndUsage(void)

  Summary:
	Releases control of the SMTP client module.

  Description:
	Call this function to release control of the SMTP client module once
	an application is finished using it.  This function releases the lock
	obtained by SMTPBeginUsage, and frees the SMTP client to be used by 
	another application.

  Precondition:
	SMTPBeginUsage returned TRUE on a previous call.

  Parameters:
	None

  Return Values:
	SMTP_SUCCESS - A message was successfully sent
	SMTP_RESOLVE_ERROR - The SMTP server could not be resolved
	SMTP_CONNECT_ERROR - The connection to the SMTP server failed or was
		prematurely terminated
	1-199 and 300-399 - The last SMTP server response code
  ***************************************************************************/
WORD SMTPEndUsage(void)
{
	if (SMTPClient.UseSecurity != 2)
	{
	       if(!SMTPFlags.bits.SMTPInUse)
		           return 0xFFFF;
	       // Release the DNS module, if in use
	       if(TransportState == TRANSPORT_NAME_RESOLVE )
		         DNSEndUsage();
	       // Release the SMTP module
	       SMTPFlags.bits.SMTPInUse = FALSE;
	       
	       TransportState = TRANSPORT_HOME;
	       // Release the TCP socket, if in use
	       if(MySocket != INVALID_SOCKET)
	       {
		          TCPDisconnect(MySocket);
		          MySMTPSocket = INVALID_SOCKET;
	       }
	       if(SMTPFlags.bits.SentSuccessfully)
	       {
	       	   return 0;
	       }
	       else
	       {
	       	   return ResponseCode;
	       }
	}
	else
	{ 
	       if(!TLS_SMTPFlags.bits.SMTPInUse)
		          return 0xFFFF;
	       // Release the DNS module, if in use
	       if(TLS_TransportState == TLS_TRANSPORT_NAME_RESOLVE )
		          DNSEndUsage();
	       // Release the SMTP module
	       TLS_SMTPFlags.bits.SMTPInUse = FALSE;     
	       
	       TLS_TransportState = TLS_TRANSPORT_HOME;
	       // Release the TCP socket, if in use
	        if(MySMTPSocket != INVALID_SOCKET)
	        {
	        	TCPDisconnect(MySMTPSocket);
	        	MySMTPSocket = INVALID_SOCKET;
	        }
	        if(TLS_SMTPFlags.bits.SentSuccessfully)
	        {
	        	return 0;
	        }
	        else
	        {
	        	return ResponseCode;
	        }
	}

	
}




int SocketReceive(WOLFSSL *ssl, char *buf, int sz, int sock)
{
   
    return TCPGetArray(sock, buf, sz); 
     
}

int SocketSend(WOLFSSL *ssl, char *buf, int sz, int sock)
{
    int len;
    len = TCPPutArray(sock, buf, sz);
    TCPFlush(sock);
    return len;
}



void TLS_SMTPTask(void)
{
	BYTE		     i, idx =0;
	BYTE         wLen;
	static BYTE  *ptr;
	static BYTE  pos;
	WORD		     w;
	BYTE		     vBase64Buffer[4];
	static DWORD Timer;
	static BYTE	 RXBuffer[4];
	static BYTE  IP_Buff[18];
	char         TxDataBuff[600];
	char         RxDataBuff[400];
	char         tempBuff[16];

	static BYTE  *RAMStrPtr;
	static WORD	 wAddressLength;
                               
  int          ret = 0;  
  static BOOL  STARTTLS_Done = FALSE; 
  static BOOL  TLS_HANDSHAKEING = FALSE;
  static BOOL  WAITING_TLS_SMTP_REPLY = FALSE;
  static BOOL  WAITING_SMTP_REPLY = FALSE;
  static BYTE  *tlsptr; 
  static QWORD wait_timer;
  int          templen;
  static DWORD MSG[4]   = {NO1_INPUT_MSG, NO2_INPUT_MSG, NO3_INPUT_MSG, NO4_INPUT_MSG};
  static DWORD SUB[4]   = {NO1_INPUT_SUBJECT, NO2_INPUT_SUBJECT, NO3_INPUT_SUBJECT, NO4_INPUT_SUBJECT};
	static DWORD RNAME[4] = {NO1_RELAY_NAME, NO2_RELAY_NAME, NO3_RELAY_NAME, NO4_RELAY_NAME};
	static DWORD RDES[4]  = {NO1_RELAY_DES, NO2_RELAY_DES, NO3_RELAY_DES, NO4_RELAY_DES};
  
  WORD        rdlen;  
  
 	switch(TLS_TransportState)
	{
		case TLS_TRANSPORT_HOME:
			   break;

		case TLS_TRANSPORT_BEGIN:
			   if(!TLS_SMTPFlags.bits.ReadyToStart)
			   	break;
         
         if (TLS_SMTPFlags.bits.DNSDone)
			   {
			   	   TLS_TransportState = TLS_TRANSPORT_OBTAIN_SOCKET;
			   	   break;
			   }
         
			   if(!DNSBeginUsage())
			   	break;
         DNSResolve(EmailServer, DNS_TYPE_A);
			   
			   Timer = TickGet();
			   TLS_TransportState++;
			   break;

		case TLS_TRANSPORT_NAME_RESOLVE:
			   // Wait for the DNS server to return the requested IP address
			   if(!DNSIsResolved(&SMTPServer))
			   {
			   	 // Timeout after 6 seconds of unsuccessful DNS resolution
			   	 if(TickGet() - Timer > 6*TICK_SECOND)
			   	 {
			   	 	ResponseCode = SMTP_RESOLVE_ERROR;
			   	 	TLS_TransportState = TLS_TRANSPORT_HOME;
			   	 	DNSEndUsage();
			   	 }
			   	 break;
			   }
         
			   // Release the DNS module, we no longer need it
			   if(!DNSEndUsage())
			   {
			   	 ResponseCode = SMTP_RESOLVE_ERROR;
			   	 TLS_TransportState = TLS_TRANSPORT_HOME;
			   	 break;
			   }
         TLS_SMTPFlags.bits.DNSDone = TRUE;
			   TLS_TransportState++;
			   // No need to break here

		case TLS_TRANSPORT_OBTAIN_SOCKET:
			   // Connect a TCP socket to the remote SMTP server
			   MySMTPSocket = TCPOpen(SMTPServer.Val, TCP_OPEN_IP_ADDRESS, SMTPClient.ServerPort, TCP_PURPOSE_DEFAULT);
			   if(MySMTPSocket == INVALID_SOCKET)
			   	  break;
         wolfSSL_Init();      /* initialize wolfSSL */
         if ((Myctx = wolfSSL_CTX_new(wolfTLSv1_client_method())) == NULL)
              break;   //return FALSE;
         wolfSSL_CTX_set_verify(Myctx, SSL_VERIFY_NONE, 0);
         wolfSSL_SetIOSend(Myctx, SocketSend);         //typedef int (*CallbackIOSend)(WOLFSSL *ssl, char *buf, int sz, void *ctx);
			   wolfSSL_SetIORecv(Myctx, SocketReceive);     //typedef int (*CallbackIORecv)(WOLFSSL *ssl, char *buf, int sz, void *ctx);
         
         if ((Myssl = wolfSSL_new(Myctx)) == NULL) 
              break;
         wolfSSL_set_fd(Myssl, MySMTPSocket);
         TLS_TransportState = TLS_TRANSPORT_SOCKET_OBTAINED;
         WAITING_SMTP_REPLY = TRUE;
         TLS_HANDSHAKEING = FALSE;
         WAITING_TLS_SMTP_REPLY = FALSE;
			   Timer = TickGet();
			   // No break; fall into TRANSPORT_SOCKET_OBTAINED
         
		case TLS_TRANSPORT_SOCKET_OBTAINED:
			   if(!TCPIsConnected(MySMTPSocket))
			   {
			   	  if(TLS_SMTPFlags.bits.ConnectedOnce || ((LONG)(TickGet()-Timer) > (LONG)(SMTP_SERVER_REPLY_TIMEOUT)))
			   	  {
			   	  	ResponseCode = SMTP_CONNECT_ERROR;
			   	  	TLS_TransportState = TLS_TRANSPORT_CLOSE;
			   	  }
			   	  break;
			   }
			   
			   TLS_SMTPFlags.bits.ConnectedOnce = TRUE;
			   
			   if (TLS_HANDSHAKEING)
	       {
	             if (wolfSSL_connect(Myssl) != SSL_SUCCESS)
	                return;
	             else 
	             {
	               //TLS_HANDSHAKE_DONE = TRUE;
	               TLS_HANDSHAKEING = FALSE;
	               strcpy (TxDataBuff,"EHLO RLHSMARTIO\r\n");
	       	       wolfSSL_write(Myssl, TxDataBuff, strlen(TxDataBuff)); 
	       	       WAITING_TLS_SMTP_REPLY = TRUE;
	       	       TLS_SMTPState++;
	       	       //return;
	             }
	       }
	       
	       if (WAITING_SMTP_REPLY)
	       {
	            while(TCPIsGetReady(MySMTPSocket))
			        {       
			            TCPGet(MySMTPSocket, &i); 
			        	  switch(TLS_RXParserState)
			        	  {
			        	  	case TLS_RX_BYTE_0:
			        	  	case TLS_RX_BYTE_1:
			        	  	case TLS_RX_BYTE_2:
			        	  		   RXBuffer[TLS_RXParserState] = i;
			        	  		   TLS_RXParserState++;
			        	  		   break;
			        	  	case TLS_RX_BYTE_3:
			        	  		   switch(i)
			        	  		   {
			        	  		   	case ' ':
			        	  		   		TLS_SMTPFlags.bits.RXSkipResponse = FALSE;
			        	  		   		TLS_RXParserState++;
			        	  		   		break;
			        	  		   	case '-':
			        	  		   		TLS_SMTPFlags.bits.RXSkipResponse = TRUE;
			        	  		   		TLS_RXParserState++;
			        	  		   		break;
			        	  		   	case '\r':
			        	  		   		TLS_RXParserState = TLS_RX_SEEK_LF;
			        	  		   		break;
			        	  		   }
			        	  		   break;
			        	  	case TLS_RX_SEEK_CR:
			        	  		   if(i == '\r')
			        	  		   	TLS_RXParserState++;
			        	  		   break;
	                                  
			        	  	case TLS_RX_SEEK_LF:
			        	  		   if(i == '\n')   // If we received the whole command
			        	  		   {
			        	  		   	  TLS_RXParserState = TLS_RX_BYTE_0;
			        	  		   	  if(!TLS_SMTPFlags.bits.RXSkipResponse)
			        	  		   	  {
			        	  		   	  	RXBuffer[3] = 0;
			        	  		   	  	ResponseCode = atoi((char*)RXBuffer);
			        	  		   	  	// Handle the response
			        	  		   	  	switch(TLS_SMTPState)
			        	  		   	  	{
			        	  		   	  		case TLS_SMTP_HOME:
                                     if(ResponseCode >= 200u && ResponseCode <= 299u)
			   	      			               	 TLS_SMTPState++;
			   	      			               else
			   	      			               	 TLS_SMTPState = TLS_SMTP_QUIT;
			   	      			               break;	
			        	  		   	  		case TLS_SMTP_HELO_ACK:
			        	  		   	  			   if(ResponseCode >= 200u && ResponseCode <= 299u)
			        	  		   	  		          TLS_SMTPState = TLS_SMTP_STARTTLS;  // before STARTTLS
			        	  		   	  			   else
			        	  		   	  			        TLS_SMTPState = TLS_SMTP_QUIT;
			        	  		   	  			   break;
			        	  		   	  			
			        	  		   	  		case TLS_SMTP_STARTTLS_READY:
			        	  		   	  		     if(ResponseCode == 220u)  // server is ready for tls;
			        	  		   	  			   {
			        	  		   	  			        STARTTLS_Done = TRUE;
			        	  		   	  			        TLS_SMTPState = TLS_SMTP_HELO;
			        	  		   	  			   }
			        	  		   	  		     else
			        	  		   	  			       TLS_SMTPState = TLS_SMTP_QUIT;
			        	  		   	  			   break;
			        	  		   	  		default:
			        	  		   	  			   break;
			        	  		   	  	}
			        	  		   	  	WAITING_SMTP_REPLY = FALSE;
			        	  		   	  }
			        	  		   }
			        	  		   else if(i != '\r')
			        	  		   	TLS_RXParserState--;
	                                  
			        	  		   break;
			        	  } // end switch(TLS_RXParserState)
			        }//end while(TCPIsGetReady(MySMTPSocket))	
	       }
			   
			   // See if the server sent us anything			
			   if (WAITING_TLS_SMTP_REPLY)
	       {
             if ((templen = ReceiveData(Myssl, RxDataBuff, 300, 0))<0 )
                  return;
             tlsptr  = RxDataBuff;
             
             while(templen>0)
             {
                i = *tlsptr;   tlsptr++; templen--;
                switch(TLS_RXParserState)
			           {
			   	      	case TLS_RX_BYTE_0:
			   	      	case TLS_RX_BYTE_1:
			   	      	case TLS_RX_BYTE_2:
			   	      		   RXBuffer[TLS_RXParserState] = i;
			   	      		   TLS_RXParserState++;
			   	      		   break;
	                              
			   	      	case TLS_RX_BYTE_3:
			   	      		   switch(i)
			   	      		   {
			   	      		   	case ' ':
			   	      		   		TLS_SMTPFlags.bits.RXSkipResponse = FALSE;
			   	      		   		TLS_RXParserState++;
			   	      		   		break;
			   	      		   	case '-':
			   	      		   		TLS_SMTPFlags.bits.RXSkipResponse = TRUE;
			   	      		   		TLS_RXParserState++;
			   	      		   		break;
			   	      		   	case '\r':
			   	      		   		TLS_RXParserState = TLS_RX_SEEK_LF;
			   	      		   		break;
			   	      		   }
			   	      		   break;
	                              
			   	      	case TLS_RX_SEEK_CR:
			   	      		   if(i == '\r')
			   	      		   	 TLS_RXParserState++;
			   	      		   break;
	                              
			   	      	case TLS_RX_SEEK_LF:
			   	      		   // If we received the whole command
			   	      		   if(i == '\n')
			   	      		   {
			   	      		   	  TLS_RXParserState = TLS_RX_BYTE_0;
                                           
			   	      		   	  if(!TLS_SMTPFlags.bits.RXSkipResponse)
			   	      		   	  {
			   	      		   	  	// The server sent us a response code
			   	      		   	  	// Null terminate the ASCII reponse code so we can convert it to an integer
			   	      		   	  	RXBuffer[3] = 0;
			   	      		   	  	ResponseCode = atoi((char*)RXBuffer);
                            //templen = 0;
			   	      		   	  	// Handle the response
			   	      		   	  	switch(TLS_SMTPState)
			   	      		   	  	{
			   	      		   	  		case TLS_SMTP_HELO_ACK:
			   	      		   	  			   if(ResponseCode >= 200u && ResponseCode <= 299u)
			   	      		   	  			   {
			   	      		   	  			   	if (EmailUsername[0] != 0x00)
			   	      		   	  			   	     TLS_SMTPState = TLS_SMTP_AUTH_LOGIN;
			   	      		   	  			   	else 
			   	      		   	  			   	     TLS_SMTPState = TLS_SMTP_MAILFROM;
			   	      		   	  			   }
			   	      		   	  			   else
			   	      		   	  			   	TLS_SMTPState = TLS_SMTP_QUIT;
			   	      		   	  			   break;
			   	      		   	  			
			   	      		   	  		case TLS_SMTP_AUTH_LOGIN_ACK:
			   	      		   	  		case TLS_SMTP_AUTH_USERNAME_ACK:
			   	      		   	  		     if(ResponseCode == 334u)
			   	      		   	  				    TLS_SMTPState++;
			   	      		   	  			   else
			   	      		   	  			   	  TLS_SMTPState = TLS_SMTP_QUIT;
			   	      		   	  			   break;
			   	      		   	  		case TLS_SMTP_AUTH_PASSWORD_ACK:
			   	      		   	  			   if(ResponseCode == 235u)
			   	      		   	  			   	  TLS_SMTPState++;
			   	      		   	  			   else
			   	      		   	  			   	  TLS_SMTPState = TLS_SMTP_QUIT;
			   	      		   	  			   break;
			   	      		   	  		case TLS_SMTP_MAILFROM_ACK:
			   	      		   	  		case TLS_SMTP_RCPTTO_ACK:
			   	      		   	  		case TLS_SMTP_RCPTTOCC_ACK:
			   	      		   	  		case TLS_SMTP_RCPTTOBCC_ACK:
			   	      		   	  			   if(ResponseCode >= 200u && ResponseCode <= 299u)
 			   	      		   	  			       TLS_SMTPState++;
			   	      		   	  			   else
			   	      		   	  			       TLS_SMTPState = TLS_SMTP_QUIT;
			   	      		   	  			   break;
			   	      		   	  		case TLS_SMTP_DATA_ACK:
			   	      		   	  			   if(ResponseCode == 354)
			   	      		   	  			   	 TLS_SMTPState++;
			   	      		   	  			   else
			   	      		   	  			   	 TLS_SMTPState = TLS_SMTP_QUIT;
			   	      		   	  			   break;
			   	      		   	  		case TLS_SMTP_DATA_BODY_ACK:
			   	      		   	  			   if(ResponseCode >= 200u && ResponseCode <= 299u)
			   	      		   	  			   {
			   	      		   	  			   	  TLS_SMTPState++;
			   	      		   	  			   	  TLS_SMTPFlags.bits.SentSuccessfully = TRUE;
			   	      		   	  			   	  EmailSentSuccessfully = TRUE;
			   	      		   	  			   }
                                   TLS_SMTPState = TLS_SMTP_QUIT;
			   	      		   	  			   break;
			   	      		   	  		case TLS_SMTP_QUIT_ACK:
			   	      		   	  		     if(ResponseCode == 221)
			   	      		   	  		     {
			   	      		   	  			   	TLS_SMTPState++;
			   	      		   	  			   	TLS_SMTPFlags.bits.SentSuccessfully = TRUE;
			   	      		   	  			   	EmailSentSuccessfully = TRUE;
			   	      		   	  		     }
			   	      		   	  		     TLS_SMTPState = TLS_SMTP_CLOSE_ALERT;
			   	      		   	  		     break;
			   	      		   	  		default:
			   	      		   	  			   break;
			   	      		   	  	}
			   	      		   	  	templen = 0;
			   	      		   	  	WAITING_TLS_SMTP_REPLY = FALSE;
			   	      		   	  }
			   	      		   }
			   	      		   else if(i != '\r')
			   	      		   	   TLS_RXParserState--;
			   	      		   break;
			           } // end switch(TLS_RXParserState)
			       } //while(templen>0)
	       }  //end if (WAITING_TLS_SMTP_REPLY)
			   
			   TLS_SMTPFlags.bits.ConnectedOnce = TRUE;
			   if(TCPIsPutReady(MySMTPSocket) < 150u)
			   	  break;
			   switch(TLS_SMTPState)
			   {
			   	case TLS_SMTP_HELO:
			   	     if (!STARTTLS_Done)
			   	     {
			   		      TCPPutROMString(MySMTPSocket, (BYTE*)"EHLO RLHSMARTIO\r\n");
			   		      TCPFlush(MySMTPSocket);
			   		      TLS_SMTPState++;
			   		      WAITING_SMTP_REPLY = TRUE;
			   	     }
			   	     else 
			   	     {
			   	         if (TLS_HANDSHAKEING == FALSE)
			   	         {
			   	              wolfSSL_connect(Myssl);
			   	              //if (wolfSSL_connect(Myssl) != SSL_SUCCESS)
	                      //    return;
			   	              TLS_HANDSHAKEING = TRUE;
			   	         }
               }
			   		   break;
			   		
			   	case TLS_SMTP_STARTTLS:
			   	     TCPPutROMString(MySMTPSocket, (BYTE*)"STARTTLS\r\n");
			   		   TCPFlush(MySMTPSocket);
			   		   TLS_SMTPState++;
			   		   WAITING_SMTP_REPLY = TRUE;
			   		   break;
         
			   	case TLS_SMTP_AUTH_LOGIN:
			   	     strcpy (TxDataBuff,"AUTH LOGIN\r\n");
			   	     wolfSSL_write(Myssl, TxDataBuff, strlen(TxDataBuff));  
			   		   TLS_SMTPState++;
			   		   WAITING_TLS_SMTP_REPLY = TRUE;
			   		   break;
               
			   	case TLS_SMTP_AUTH_USERNAME:
			   		   RAMStrPtr = EmailUsername;
			   		   w = strlen((char *)EmailUsername);
			   		   if (w==0)
			   		   {
			   		       strcpy(TxDataBuff, (char*)("\r\n"));
			   		       idx = 2;	
			   		   }
			   		   else 
			   		   {
			   		       idx = 0;
			   		       while(w)
			   		       {
			   		       	 i = 0;
			   		       	 while((i < w) && (i < sizeof(vBase64Buffer)*3/4))
			   		       	 {
			   		       	 	vBase64Buffer[i] = *RAMStrPtr++;
			   		       	 	i++;
			   		       	 }
			   		       	 w -= i;					
			   		       	 Base64Encode(vBase64Buffer, i, vBase64Buffer, sizeof(vBase64Buffer));
			   		       	 memcpy(TxDataBuff+idx, vBase64Buffer, 4);
			   		       	 idx += 4;
			   		       }
			   		       TxDataBuff[idx] = '\r';
			   		       TxDataBuff[idx+1] = '\n';
			   		       TxDataBuff[idx+2] = '\0';
			   		       idx += 2;
			   	     }
			   		   wolfSSL_write(Myssl, TxDataBuff, idx); 
			   		   TLS_SMTPState++;
			   		   WAITING_TLS_SMTP_REPLY = TRUE;
			   		   break;
         
			   	case TLS_SMTP_AUTH_PASSWORD:
			   		   w = strlen((char*)EmailPassword);
			   		   RAMStrPtr = EmailPassword;
			   		   if (w==0)
			   		   {
			   		       strcpy(TxDataBuff, (char*)("\r\n"));
			   		       idx = 2;	
			   		   }
			   		   else 
			   		   {
			   		      idx = 0;
			   		      while(w)
			   		      {
			   		      	i = 0;
			   		      	while((i < w) && (i < sizeof(vBase64Buffer)*3/4))
			   		      	{
			   		      		vBase64Buffer[i] = *RAMStrPtr++;
			   		      		i++;
			   		      	}
			   		      	w -= i;					
			   		      	Base64Encode(vBase64Buffer, i, vBase64Buffer, sizeof(vBase64Buffer));
			   		      	memcpy(TxDataBuff+idx, vBase64Buffer, 4);
			   		      	idx += 4;
			   		      }
			   		      TxDataBuff[idx] = '\r';
			   		      TxDataBuff[idx+1] = '\n';
			   		      TxDataBuff[idx+2] = '\0';
			   		      idx += 2;
			   	     }
			   		   wolfSSL_write(Myssl, TxDataBuff, idx);
			   		   TLS_SMTPState++;
			   		   WAITING_TLS_SMTP_REPLY = TRUE;
			   		   break;
         
			   	case TLS_SMTP_MAILFROM:
			   		   if (!IsValidEmailAddress(EmailFrom))
			   		   {
			   		      TLS_SMTPState = TLS_SMTP_RCPTTOCC_INIT;
			   		      break;	
                }
			   		   RAMStrPtr = FindEmailAddress(EmailFrom, &wAddressLength);
			   		   strcpy (TxDataBuff, "MAIL FROM:<");
			   		   strcat (TxDataBuff, RAMStrPtr);
			   		   strcat (TxDataBuff, ">\r\n");
			   	           wolfSSL_write(Myssl, TxDataBuff, strlen(TxDataBuff)); 
			   		   TLS_SMTPState++;
			   		   WAITING_TLS_SMTP_REPLY = TRUE;
			   		   break;
         
			   	case TLS_SMTP_RCPTTO_INIT:
			   		   if (!IsValidEmailAddress(EmailSendTo))
			   		   {
			   		      TLS_SMTPState = TLS_SMTP_RCPTTOCC_INIT;
			   		      break;	
                }
			   		   RAMStrPtr = FindEmailAddress(EmailSendTo, &wAddressLength);
			   		   if(wAddressLength)
			   		   {
			   		        TLS_SMTPState = TLS_SMTP_RCPTTO;
			   		        break;
			   		   }
			   		   TLS_SMTPState = TLS_SMTP_RCPTTOCC_INIT;
			   		   break;
         
			   	case TLS_SMTP_RCPTTO:
			   	case TLS_SMTP_RCPTTOCC:
			   	case TLS_SMTP_RCPTTOBCC:
			   	     strcpy (TxDataBuff, "RCPT TO:<");
               memcpy (TxDataBuff+9, RAMStrPtr, wAddressLength);
               *(TxDataBuff+9+wAddressLength) = 0x00;
               strcat (TxDataBuff, ">\r\n");
               wolfSSL_write(Myssl, TxDataBuff, strlen(TxDataBuff)); 
			   		   TLS_SMTPState++;
			   		   WAITING_TLS_SMTP_REPLY = TRUE;
			   		   break;
         
			   	case TLS_SMTP_RCPTTO_ISDONE:
			   		   // See if we have any more (To) recipients to process
			   		   // If we do, we must roll back a couple of states
			   		   RAMStrPtr = FindEmailAddress(RAMStrPtr+wAddressLength, &wAddressLength);
			   		   if(wAddressLength)
			   		   {
			   		   	TLS_SMTPState = TLS_SMTP_RCPTTO;
			   		   	break;
			   		   }
 			   	     TLS_SMTPState++;
			   		   //No break
         
			   	case TLS_SMTP_RCPTTOCC_INIT:
			   		   // See if there are any Carbon Copy (CC) recipients to process
			   		   //XEEReadStr2Buffer(EMAIL_CC_ADDR, StringBuffer, &w);
			   		   if (!IsValidEmailAddress(EmailSendCc))
			   		   {
			   		      TLS_SMTPState = TLS_SMTP_DATA;
			   		      break;	
                }
			   		   RAMStrPtr = FindEmailAddress(EmailSendCc, &wAddressLength);
			   		   if(wAddressLength)
			   		   {
			   		       TLS_SMTPState = TLS_SMTP_RCPTTOCC;
			   		       break;
			   		   }
			   		   TLS_SMTPState = TLS_SMTP_DATA;
			   		   break;
         
			   	case TLS_SMTP_RCPTTOCC_ISDONE:
			   		   RAMStrPtr = FindEmailAddress(RAMStrPtr+wAddressLength, &wAddressLength);
               
			   		   if(wAddressLength)
			   		   {
			   		   	TLS_SMTPState = TLS_SMTP_RCPTTOCC;
			   		   	break;
			   		   }
			   		   // All done with CC field
			   		   TLS_SMTPState = TLS_SMTP_DATA;
			   		   //No break
			   	case TLS_SMTP_DATA:
			   	     strcpy (TxDataBuff, "DATA\r\n");
                wolfSSL_write(Myssl, TxDataBuff, strlen(TxDataBuff)); 
			   		   TLS_SMTPState++;
			   		   TLS_PutHeadersState = TLS_PUTHEADERS_FROM_INIT;
			   		   WAITING_TLS_SMTP_REPLY = TRUE;
			   		   break;
               
			   	case TLS_SMTP_DATA_HEADER:
			   		   while((TLS_PutHeadersState != TLS_PUTHEADERS_DONE) && (TCPIsPutReady(MySMTPSocket) > 250u))
			   		   {
			   		   	  switch(TLS_PutHeadersState)
			   		   	  {
			   		   	  	case TLS_PUTHEADERS_FROM_INIT:
			   		   	  	     TLS_PutHeadersState = TLS_PUTHEADERS_FROM;
			   		   	  	     strcpy (TxDataBuff, "From: ");
			   		   	  		   break;
			   		   	  	case TLS_PUTHEADERS_FROM:
			   		   	  	     strcat (TxDataBuff, EmailFrom);
			   		   	  	     TLS_PutHeadersState = TLS_PUTHEADERS_TO_INIT;
			   		   	  		   break;
			   		   	  	case TLS_PUTHEADERS_TO_INIT:
			   		   	  		   TLS_PutHeadersState = TLS_PUTHEADERS_TO;
			   		   	  		   strcat (TxDataBuff, "\r\nTo: ");
			   		   	  		   break;
			   		   	  	case TLS_PUTHEADERS_TO:
			   		   	  	     strcat (TxDataBuff, EmailSendTo);
			   		   	  	     TLS_PutHeadersState = TLS_PUTHEADERS_CC_INIT;
			   		   	  		   break;
			   		   	  	case TLS_PUTHEADERS_CC_INIT:
			   		   	  	     TLS_PutHeadersState = TLS_PUTHEADERS_CC;
			   		   	  	     strcat (TxDataBuff, "\r\nCC: ");
			   		   	  		   break;
			   		   	  	case TLS_PUTHEADERS_CC:
			   		   	  	     if (!IsValidEmailAddress(EmailSendCc))
			   		              {
			   		                 TLS_PutHeadersState = TLS_PUTHEADERS_SUBJECT_INIT;
			   		                 break;	
                          	}
			   		   	  	     strcat (TxDataBuff, EmailSendCc);
			   		   	  	     TLS_PutHeadersState = TLS_PUTHEADERS_SUBJECT_INIT;
			   		   	  		   break;
			   		   	  	case TLS_PUTHEADERS_SUBJECT_INIT:
			   		   	  	     TLS_PutHeadersState = TLS_PUTHEADERS_SUBJECT;
			   		   	  	     strcat (TxDataBuff,"\r\nSubject: ");
			   		   	  		   break;
			   		   	  		
			   		   	  	case TLS_PUTHEADERS_SUBJECT: 
			   		   	  		   GetNetBIOSNameStr(AppConfig.NetBIOSName, tempBuff);
			   		   	  	     strcat (TxDataBuff,tempBuff);
			   		   	  	     if (EmailQueue.type[EmailQueue.front] == EMAIL_INPUT)
			   		   	  	     {
			   		                 if (IsSet(SubjectInEEPROM.Val, EmailQueue.list[EmailQueue.front]))
			   		                 {
			   		                      strcat (TxDataBuff, " - ");
			   		                      wLen = XEERead1BYTE(SUB[EmailQueue.list[EmailQueue.front]]);
			   		                      XEEReadStr2Buffer(SUB[EmailQueue.list[EmailQueue.front]], StringBuffer, &wLen);
			   		                      strcat (TxDataBuff, StringBuffer);
			                       }
			                       else 
			                       {
			   		                      strcat (TxDataBuff, " - Input ");
			   		   	  	              tempBuff[0] = (char)(EmailQueue.list[EmailQueue.front] + 0x31);
			   		   	  	              tempBuff[1] = '\0';
			   		                      strcat (TxDataBuff, tempBuff);
			   		                 }
			   		   	  	         if (EmailQueue.state[EmailQueue.front] == CONTACT_STATE_ON)
			   		                 {
			   		                      //if (IsSet(ReverseInEEPROM.Val, EmailQueue.list[EmailQueue.front]))
			   		                      //{
			   		                      //   strcat (TxDataBuff, " - OFF");
			   		                      //}
			   		                      //else 
			   		                      //{
			   		                         strcat (TxDataBuff, " - ON");
			   		                      //}
			   		                 }
			   		                 else if (EmailQueue.state[EmailQueue.front] == CONTACT_STATE_OFF)
			   		                 {
			   		                      //if (IsSet(ReverseInEEPROM.Val, EmailQueue.list[EmailQueue.front]))
			   		                      //{
			   		                      //   strcat (TxDataBuff, " - ON");
			   		                      //}
			   		                      //else 
			   		                      //{
			   		                         strcat (TxDataBuff, " - OFF");
			   		                      //}
			   		                 }
			   		   	  	     }
			   		   	  	     else if (EmailQueue.type[EmailQueue.front] == EMAIL_TEST)
			   		   	  	     {
			   		   	  	        strcat (TxDataBuff, " - Email Configuration Test");
			   		   	  	     }
			   		   	  	     else if (EmailQueue.type[EmailQueue.front] == EMAIL_LINK_DOWN)
			   		   	  	     {
			   		   	  	        strcat (TxDataBuff, " - System Link is Down");
			   		   	  	     }
			   		   	  	     else if (EmailQueue.type[EmailQueue.front] == EMAIL_LINK_UP)
			   		   	  	     {
			   		   	  	        strcat (TxDataBuff, " - The System Link is Up");
			   		   	  	     }
			   		   	  	     else if (EmailQueue.type[EmailQueue.front] == EMAIL_OUTPUT)
			   		   	  	     {
			   		   	  	         if (IsSet(RelayNameInEEPROM.Val,EmailQueue.list[EmailQueue.front]))
			   		                 {
			   		                      strcat (TxDataBuff, " - ");
			   		                      XEEReadStr2Buffer(RNAME[EmailQueue.list[EmailQueue.front]], StringBuffer, &wLen);
			   		                      strcat (TxDataBuff, StringBuffer);
			   		                 }
			   		                 else 
			   		                 {
			   		                      strcat (TxDataBuff, " - Relay ");  // If Subject is not available, then use the default name, such as "Relay 1"
					                        tempBuff[0] = (char)(EmailQueue.list[EmailQueue.front] + 0x31);
			   	                        tempBuff[1] = '\0';
			  		                      strcat (TxDataBuff, tempBuff);
					                   }
					                   if (EmailQueue.state[EmailQueue.front] == CONTACT_STATE_ON)
			  		                 {
			  		                      strcat (TxDataBuff, " - ON");
			  		                 }
			  		                 else if (EmailQueue.state[EmailQueue.front] == CONTACT_STATE_OFF)
			  		                 {
			  		                      strcat (TxDataBuff, " - OFF");
			  		                 }
			   		   	  	     }
			   		   	  	     TLS_PutHeadersState = TLS_PUTHEADERS_OTHER_INIT;
         		   	  			 break;
                  
			   		   	  	case TLS_PUTHEADERS_OTHER_INIT:
			   		   	  	     strcat (TxDataBuff, "\r\n");
			   		   	  		   TLS_PutHeadersState = TLS_PUTHEADERS_DONE;
			   		   	  		   TLS_SMTPState++;
			   		   	  		   break;
			   		   	  		
			   		   	  	case TLS_PUTHEADERS_OTHER:
			   		   	  		   break;
			   		   	  	
			   		   	  	// Default case needed to supress compiler diagnostics
			   		   	  	default:
			   		   	  		   break;
			   		   	  }
			   		   }
			   		   wolfSSL_write(Myssl, TxDataBuff, strlen(TxDataBuff));
			   		   break;
		     
			   	case TLS_SMTP_DATA_BODY_INIT:
			   		   //if(TCPIsPutReady(MySMTPSocket) < 250) 
			   		     //     return; //break;
			   		   //strcpy (TxDataBuff, "\r\n");                                
               //wolfSSL_write(Myssl, TxDataBuff, strlen(TxDataBuff));        
			   		   if (EmailQueue.type[EmailQueue.front] == EMAIL_INPUT)
			   		   {       
			   		       strcpy (TxDataBuff, "\r\n");                                
                   wolfSSL_write(Myssl, TxDataBuff, strlen(TxDataBuff)); 
			   		       switch(EmailQueue.list[EmailQueue.front])               
			  		       {                                                       
			  		       	 case 0:                                              
			  		       	 	     strcpy (TxDataBuff, (ROM BYTE*)"Input 1 ");   
			  		       	 	     break;                                         
			  		       	 case 1:                                              
			  		       	 	     strcpy (TxDataBuff, (ROM BYTE*)"Input 2 ");   
			  		       	 	     break;                                         
			  		       	 case 2:                                              
			  		       	 	     strcpy (TxDataBuff, (ROM BYTE*)"Input 3 ");   
			  		       	 	     break;                                         
			  		       	 case 3:
			  		       	 	     strcpy (TxDataBuff, (ROM BYTE*)"Input 4 ");
			  		       	 	     break;
			  		       	 default:
			  		       	 	     strcpy (TxDataBuff, (ROM BYTE*)"Input 1 ");
			  		       	 	     break;
			  		       }
			   		       
			   		       if (IsSet(SubjectInEEPROM.Val, EmailQueue.list[EmailQueue.front]))
			   		       {
			   		            strcat (TxDataBuff, (ROM BYTE*)": ");
			   		            wLen = XEERead1BYTE(SUB[EmailQueue.list[EmailQueue.front]]);
			   		            XEEReadStr2Buffer(SUB[EmailQueue.list[EmailQueue.front]], StringBuffer, &wLen);
			   		            strcat (TxDataBuff, StringBuffer);
			             }
			   		      
			   		       if (EmailQueue.state[EmailQueue.front] == CONTACT_STATE_ON)
			   		       {
			   		            //if (IsSet(ReverseInEEPROM.Val, EmailQueue.list[EmailQueue.front]))
			   		            //{
			   		            //   strcat (TxDataBuff, " - OFF");
			   		            //}
			   		            //else 
			   		            //{
			   		               strcat (TxDataBuff, " - ON");	
			   		            //}
			   		       }
			   		       else if (EmailQueue.state[EmailQueue.front] == CONTACT_STATE_OFF)
			   		       {
			   		            //if (IsSet(ReverseInEEPROM.Val, EmailQueue.list[EmailQueue.front]))
			   		            //{
			   		            //   strcat (TxDataBuff, " - ON");
			   		            //}
			   		            //else 
			   		            //{
			   		               strcat (TxDataBuff, " - OFF");
			   		            //}
			   		       }
			   		       strcat (TxDataBuff, "\r\n");
                   wolfSSL_write(Myssl, TxDataBuff, strlen(TxDataBuff));
			   		       
			   	     }
			   	     //else if (EmailQueue.type[EmailQueue.front] == EMAIL_TEST||EmailQueue.type[EmailQueue.front] == EMAIL_LINK_DOWN||EmailQueue.type[EmailQueue.front] == EMAIL_LINK_UP)
			   	     //{
			   	     //	   strcpy (TxDataBuff, "   \n\n");
			   	     //} 
			   	     else if (EmailQueue.type[EmailQueue.front] == EMAIL_OUTPUT)
			   	     {
			   	         strcpy (TxDataBuff, "\r\n");                                
                   wolfSSL_write(Myssl, TxDataBuff, strlen(TxDataBuff));
			   	         switch(EmailQueue.list[EmailQueue.front])               
			  		       {                                                       
			  		       	 case 0:                                              
			  		       	 	     strcpy (TxDataBuff, (ROM BYTE*)"Relay 1: ");   
			  		       	 	     break;                                         
			  		       	 case 1:                                              
			  		       	 	     strcpy (TxDataBuff, (ROM BYTE*)"Relay 2: ");   
			  		       	 	     break;                                         
			  		       	 case 2:                                              
			  		       	 	     strcpy (TxDataBuff, (ROM BYTE*)"Relay 3: ");   
			  		       	 	     break;                                         
			  		       	 case 3:
			  		       	 	     strcpy (TxDataBuff, (ROM BYTE*)"Relay 4: ");
			  		       	 	     break;
			  		       	 default:
			  		       	 	     strcpy (TxDataBuff, (ROM BYTE*)"Relay 1: ");
			  		       	 	     break;
			  		       }
			   	         
			   		       if (IsSet(RelayNameInEEPROM.Val,EmailQueue.list[EmailQueue.front]))
			   		       {
			   		            XEEReadStr2Buffer(RNAME[EmailQueue.list[EmailQueue.front]], StringBuffer, &wLen);
			   		            strcat (TxDataBuff, StringBuffer);
			   		            strcat (TxDataBuff,  " -");
			   		       }
		  		         strcat (TxDataBuff,  " is now ");
			  		       if (EmailQueue.method[EmailQueue.front] != CONTACT_CTR_AUTO)
			  		       {
			  		           strcat (TxDataBuff, "(Administratively) ");
			  		       }
			  		       
			  		       if (EmailQueue.state[EmailQueue.front] == CONTACT_STATE_ON)
			  		       {
			  		            strcat (TxDataBuff, "ON!");
			  		       }
			  		       else if (EmailQueue.state[EmailQueue.front] == CONTACT_STATE_OFF)
			  		       {
			  		            strcat (TxDataBuff, "OFF!");
			  		       }
			  		       strcat (TxDataBuff, "\r\n");
                   wolfSSL_write(Myssl, TxDataBuff, strlen(TxDataBuff));
			   	     } 
			   	     //strcat (TxDataBuff, "\r\n");
               // wolfSSL_write(Myssl, TxDataBuff, strlen(TxDataBuff));
			   		   TLS_SMTPState++;
			   		   break;
		     
			   	case TLS_SMTP_DATA_BODY:
               if (EmailQueue.type[EmailQueue.front] == EMAIL_INPUT)
			   		   { 
			   		       if (IsSet(InputMsgInEEPROM.Val, EmailQueue.list[EmailQueue.front]))
			   		       {
			   		          wLen = XEERead1BYTE(MSG[EmailQueue.list[EmailQueue.front]]);
			   		          strcpy (TxDataBuff,  "\nInput Description: ");
			   		          XEEReadStr2Buffer(MSG[EmailQueue.list[EmailQueue.front]], StringBuffer, &wLen);
			   		          strcat (TxDataBuff,   StringBuffer);
			   		          strcat (TxDataBuff,  "\n\nEvent Time: ");
			   		       }
			   		       else 
			   		       {
			   		           strcpy (TxDataBuff, " ");	
			   		           strcat (TxDataBuff,  "\nEvent Time: ");
			   		       }
			   	     }
			   	     else if (EmailQueue.type[EmailQueue.front] == EMAIL_TEST)
			   		   { 
			   		        strcpy (TxDataBuff, "Test email successfully sent from RLH Industries Smart IO device."); 
			   		        strcat (TxDataBuff,  "\n\nEvent Time: ");
			   		   }
			   		   else if (EmailQueue.type[EmailQueue.front] == EMAIL_LINK_DOWN)
			   		   { 
			   		      GetNetBIOSNameStr(AppConfig.NetBIOSName, StringBuffer);
			  		      strcpy(TxDataBuff, StringBuffer);
			   		      strcat(TxDataBuff, " - The System Link is Down, check connectivity to your remote device.");
			   		      strcat (TxDataBuff,  "\n\nEvent Time: ");
			   		   }
			   		   else if (EmailQueue.type[EmailQueue.front] == EMAIL_LINK_UP)
			   		   { 
			   		      GetNetBIOSNameStr(AppConfig.NetBIOSName, StringBuffer);
			  		      strcpy(TxDataBuff, StringBuffer);
			   		      strcat (TxDataBuff, " - The System Link is Up."); 
			   		      strcat (TxDataBuff,  "\n\nEvent Time: ");
			   		   }
			   		   else if (EmailQueue.type[EmailQueue.front] == EMAIL_OUTPUT)
			   		   {
			   		       if (IsSet(RelayDesInEEPROM.Val,EmailQueue.list[EmailQueue.front]))
			   		       {
			   		            strcpy (TxDataBuff,  "\nRelay Description: ");
			   		            XEEReadStr2Buffer(RDES[EmailQueue.list[EmailQueue.front]], StringBuffer, &wLen);
			   		            strcat (TxDataBuff, StringBuffer);
			   		            strcat (TxDataBuff,  "\n\nEvent Time: ");
			   		       }
			   		       else 
			   		       	{
			   		            strcpy (TxDataBuff, "  ");
			   		            strcat (TxDataBuff,  "\nEvent Time: ");
			   		        }
			   		   }
			   		   //strcat (TxDataBuff,  "\n\nEvent Time: ");
					     ptr = EmailQueue.eventtime[EmailQueue.front];
					     strcat (TxDataBuff, ptr); 
					     
					     strcat (TxDataBuff, "\n\n");
					     GetNetBIOSNameStr(AppConfig.NetBIOSName, StringBuffer); //Hostname
					     strcat (TxDataBuff,StringBuffer);
			  		   strcat (TxDataBuff," - ");
			  		   PrintIP2Buff(AppConfig.MyIPAddr, StringBuffer);
               strcat (TxDataBuff, StringBuffer);
               strcat (TxDataBuff, "\n\nSmart IO device by RLH Industries Inc.\n");
			   		   strcat (TxDataBuff, "\r\n.\r\n"); // end mark for the email body
			   		   wolfSSL_write(Myssl, TxDataBuff, strlen(TxDataBuff));
               WAITING_TLS_SMTP_REPLY = TRUE;
			   		   TLS_SMTPState++;
			   		   break;     
		     
			   	case TLS_SMTP_QUIT:
  		   		   strcpy (TxDataBuff, "QUIT\r\n");
			   		   wolfSSL_write(Myssl, TxDataBuff, strlen(TxDataBuff));
                //WAITING_TLS_SMTP_REPLY = TRUE;
                TLS_SMTPState = TLS_SMTP_CLOSE_ALERT;
                wait_timer = TickGet();
			   		   break;
			   		
			     case TLS_SMTP_CLOSE_ALERT:
			          if (TickGet() - wait_timer < TICK_MILSECOND * 2)
			            return; 
			          SendAlert(Myssl,1,0);  //alert_warning = 1, close_notify = 0,
			          TLS_TransportState = TLS_TRANSPORT_CLOSE;
			          break;
			   	// Default case needed to supress compiler diagnostics
			   	default:
			   		    break;
			   }
			   break;

		case TLS_TRANSPORT_CLOSE:
			   // Close the socket and TLS so it can be used by other modules
			   wolfSSL_free(Myssl);
         wolfSSL_CTX_free(Myctx);
         wolfSSL_Cleanup();		
         STARTTLS_Done = FALSE; 
         TLS_HANDSHAKEING = FALSE;
         WAITING_TLS_SMTP_REPLY = FALSE;
         WAITING_SMTP_REPLY = FALSE;	
			   TCPClose(MySMTPSocket);
			   MySMTPSocket = INVALID_SOCKET;
			   // Go back to doing nothing
			   TLS_TransportState = TLS_TRANSPORT_HOME;
			   break;
	}
}


/*****************************************************************************
  Function:
	void SMTPTask(void)

  Summary:
	Performs any pending SMTP client tasks

  Description:
	This function handles periodic tasks associated with the SMTP client,
	such as processing initial connections and command sequences.

  Precondition:
	None

  Parameters:
	None

  Returns:
	None

  Remarks:
	This function acts as a task (similar to one in an RTOS).  It
	performs its task in a co-operative manner, and the main application
	must call this function repeatedly to ensure that all open or new
	connections are served in a timely fashion.
  ***************************************************************************/
void SMTPTask(void)
{
	BYTE		i;
	BYTE            wLen;
	static BYTE     *ptr;
	WORD		w;
	BYTE		vBase64Buffer[4];
	static DWORD	Timer;
	static BYTE	RXBuffer[4];
	static ROM BYTE *ROMStrPtr;
	static BYTE 	*RAMStrPtr;
	static WORD	wAddressLength;
	static DWORD MSG[4]   = {NO1_INPUT_MSG, NO2_INPUT_MSG, NO3_INPUT_MSG, NO4_INPUT_MSG};
	static DWORD SUB[4]   = {NO1_INPUT_SUBJECT, NO2_INPUT_SUBJECT, NO3_INPUT_SUBJECT, NO4_INPUT_SUBJECT};
  static DWORD RNAME[4] = {NO1_RELAY_NAME, NO2_RELAY_NAME, NO3_RELAY_NAME, NO4_RELAY_NAME};
  static DWORD RDES[4]  = {NO1_RELAY_DES, NO2_RELAY_DES, NO3_RELAY_DES, NO4_RELAY_DES};
	                                                            	
	switch(TransportState)
	{
		case TRANSPORT_HOME:
			   // SMTPBeginUsage() is the only function which will kick 
			   // the state machine into the next state
			   break;

		case TRANSPORT_BEGIN:
			   // Wait for the user to program all the pointers and then 
			   // call SMTPSendMail()
			   if(!SMTPFlags.bits.ReadyToStart)
			   	break;
         
         if (SMTPFlags.bits.DNSDone)
			   {
			   	   TransportState = TRANSPORT_OBTAIN_SOCKET;
			   	   break;
			   }
			   
			   // Obtain ownership of the DNS resolution module
			   if(!DNSBeginUsage())
			   	break;
         
			   // Obtain the IP address associated with the SMTP mail server
			   //XEEReadStr2Buffer((DWORD)EMAIL_SERVER_ADDR, StringBuffer, &w);  
         //DNSResolve(StringBuffer, DNS_TYPE_A);
         DNSResolve(EmailServer, DNS_TYPE_A);
			   Timer = TickGet();
			   TransportState++;
			   break;

		case TRANSPORT_NAME_RESOLVE:
			   // Wait for the DNS server to return the requested IP address
			   if(!DNSIsResolved(&SMTPServer))
			   {
			   	// Timeout after 6 seconds of unsuccessful DNS resolution
			   	if(TickGet() - Timer > 6*TICK_SECOND)
			   	{
			   		ResponseCode = SMTP_RESOLVE_ERROR;
			   		TransportState = TRANSPORT_HOME;
			   		DNSEndUsage();
			   	}
			   	break;
			   }
         
			   // Release the DNS module, we no longer need it
			   if(!DNSEndUsage())
			   {
			   	// An invalid IP address was returned from the DNS 
			   	// server.  Quit and fail permanantly if host is not valid.
			   	ResponseCode = SMTP_RESOLVE_ERROR;
			   	TransportState = TRANSPORT_HOME;
			   	break;
			   }
         SMTPFlags.bits.DNSDone = TRUE;
			   TransportState++;
			   // No need to break here

		case TRANSPORT_OBTAIN_SOCKET:
			   // Connect a TCP socket to the remote SMTP server
			   MySocket = TCPOpen(SMTPServer.Val, TCP_OPEN_IP_ADDRESS, SMTPClient.ServerPort, TCP_PURPOSE_DEFAULT);
			   
			   // Abort operation if no TCP sockets are available
			   // If this ever happens, add some more 
			   // TCP_PURPOSE_DEFAULT sockets in TCPIPConfig.h
			   if(MySocket == INVALID_SOCKET)
			   	break;
         
			   TransportState++;
			   Timer = TickGet();
			   // No break; fall into TRANSPORT_SOCKET_OBTAINED
			
		#if defined(STACK_USE_SSL_CLIENT)
		case TRANSPORT_SECURING_SOCKET:		
			   if(!TCPIsConnected(MySocket))
			   {
			   	// Don't stick around in the wrong state if the
			   	// server was connected, but then disconnected us.
			   	// Also time out if we can't establish the connection 
			   	// to the SMTP server
			   	if((LONG)(TickGet()-Timer) > (LONG)(SMTP_SERVER_REPLY_TIMEOUT))
			   	{
			   		ResponseCode = SMTP_CONNECT_ERROR;
			   		TransportState = TRANSPORT_CLOSE;
			   	}
         
			   	break;
			   }
			   SMTPFlags.bits.ConnectedOnce = TRUE;
			   
			   // Start SSL if needed for this connection
			   if(SMTPClient.UseSecurity == SMTP_SSL && !TCPStartSSLClient(MySocket,NULL))
			   	break;
			   
			   // Move on to main state
			   Timer = TickGet();
			   TransportState++;
			   break;		
		#endif

		case TRANSPORT_SOCKET_OBTAINED:
			   if(!TCPIsConnected(MySocket))
			   {
			   	// Don't stick around in the wrong state if the
			   	// server was connected, but then disconnected us.
			   	// Also time out if we can't establish the connection 
			   	// to the SMTP server
			   	if(SMTPFlags.bits.ConnectedOnce || ((LONG)(TickGet()-Timer) > (LONG)(SMTP_SERVER_REPLY_TIMEOUT)))
			   	{
			   		ResponseCode = SMTP_CONNECT_ERROR;
			   		TransportState = TRANSPORT_CLOSE;
			   	}
         
			   	break;
			   }
			   SMTPFlags.bits.ConnectedOnce = TRUE;
			   
			   #if defined(STACK_USE_SSL_CLIENT)
			   // Make sure the SSL handshake has completed
			   if(SMTPClient.UseSecurity == SMTP_SSL && TCPSSLIsHandshaking(MySocket))
			   	   break;
			   #endif
			   // See if the server sent us anything
			   while(TCPIsGetReady(MySocket))
			   {
			   	  TCPGet(MySocket, &i);
			   	  switch(RXParserState)
			   	  {
			   	  	case RX_BYTE_0:
			   	  	case RX_BYTE_1:
			   	  	case RX_BYTE_2:
			   	  		   RXBuffer[RXParserState] = i;
			   	  		   RXParserState++;
			   	  		   break;
			   	  	case RX_BYTE_3:
			   	  		   switch(i)
			   	  		   {
			   	  		   	case ' ':
			   	  		   		SMTPFlags.bits.RXSkipResponse = FALSE;
			   	  		   		RXParserState++;
			   	  		   		break;
			   	  		   	case '-':
			   	  		   		SMTPFlags.bits.RXSkipResponse = TRUE;
			   	  		   		RXParserState++;
			   	  		   		break;
			   	  		   	case '\r':
			   	  		   		RXParserState = RX_SEEK_LF;
			   	  		   		break;
			   	  		   }
			   	  		   break;
			   	  	case RX_SEEK_CR:
			   	  		   if(i == '\r')
			   	  		   	RXParserState++;
			   	  		   break;
			   	  	case RX_SEEK_LF:
			   	  		   // If we received the whole command
			   	  		   if(i == '\n')
			   	  		   {
			   	  		   	  RXParserState = RX_BYTE_0;
			   	  		   	  if(!SMTPFlags.bits.RXSkipResponse)
			   	  		   	  {
			   	  		   	  	// The server sent us a response code
			   	  		   	  	// Null terminate the ASCII reponse code so we can convert it to an integer
			   	  		   	  	RXBuffer[3] = 0;
			   	  		   	  	ResponseCode = atoi((char*)RXBuffer);
                      
			   	  		   	  	// Handle the response
			   	  		   	  	switch(SMTPState)
			   	  		   	  	{
			   	  		   	  		case SMTP_HELO_ACK:
			   	  		   	  			   if(ResponseCode >= 200u && ResponseCode <= 299u)
			   	  		   	  			   {
			   	  		   	  			   	if (EmailUsername[0] != 0x00)
			   	  		   	  			   	     SMTPState = SMTP_AUTH_LOGIN;
			   	  		   	  			   	else 
			   	  		   	  			   	     SMTPState = SMTP_MAILFROM;
			   	  		   	  			   }
			   	  		   	  			   else
			   	  		   	  			   	SMTPState = SMTP_QUIT_INIT;
			   	  		   	  			   break;
                      
                      
			   	  		   	  		case SMTP_AUTH_LOGIN_ACK:
			   	  		   	  		case SMTP_AUTH_USERNAME_ACK:
			   	  		   	  			   if(ResponseCode == 334u)
		   	  		   	  			   	    SMTPState++;
			   	  		   	  			   else
			   	  		   	  			   	  SMTPState = SMTP_QUIT_INIT;
			   	  		   	  			   break;
                      
			   	  		   	  		case SMTP_AUTH_PASSWORD_ACK:
			   	  		   	  			   if(ResponseCode == 235u)
			   	  		   	  			   	  SMTPState++;
			   	  		   	  			   else
			   	  		   	  			   	  SMTPState = SMTP_QUIT_INIT;
			   	  		   	  			   break;
                      
			   	  		   	  		case SMTP_HOME:
                               if(ResponseCode >= 200u && ResponseCode <= 299u)
			   	  		   	  			   	SMTPState++;
			   	  		   	  			   else
			   	  		   	  			   	SMTPState = SMTP_QUIT_INIT;
			   	  		   	  			   break;									
			   	  		   	  		case SMTP_MAILFROM_ACK:
			   	  		   	  		case SMTP_RCPTTO_ACK:
			   	  		   	  		case SMTP_RCPTTOCC_ACK:
			   	  		   	  		case SMTP_RCPTTOBCC_ACK:
			   	  		   	  			   if(ResponseCode >= 200u && ResponseCode <= 299u)
			   	  		   	  			   	  SMTPState++;
			   	  		   	  			   else
			   	  		   	  			   	  SMTPState = SMTP_QUIT_INIT;
			   	  		   	  			   break;
			   	  		   	  
			   	  		   	  		case SMTP_DATA_ACK:
			   	  		   	  			   if(ResponseCode == 354)
			   	  		   	  			   	  SMTPState++;
			   	  		   	  			   else
			   	  		   	  			   	  SMTPState = SMTP_QUIT_INIT;
			   	  		   	  			   break;
			   	  		   	  
			   	  		   	  		case SMTP_DATA_BODY_ACK:
			   	  		   	  			   if(ResponseCode >= 200u && ResponseCode <= 299u)
			   	  		   	  			   {
			   	  		   	  			   	SMTPFlags.bits.SentSuccessfully = TRUE;
			   	  		   	  			   	bSMTPDoneFlag = TRUE;
			   	  		   	  			   	EmailSentSuccessfully = TRUE;
			   	  		   	  			   }
                                 SMTPState = SMTP_QUIT_INIT;
			   	  		   	  			   break;
                      
			   	  		   	  		default:
			   	  		   	  			   break;
			   	  		   	  	}
			   	  		   	  }
			   	  		   }
			   	  		   else if(i != '\r')
			   	  		   	  RXParserState--;
			   	  		   break;
			   	  }
			   }
         
			   // Generate new data in the TX buffer, as needed, if possible
			   if(TCPIsPutReady(MySocket) < 64u)
			   	  break;
         
			   switch(SMTPState)
			   {
			   	case SMTP_HELO:
			   		   TCPPutROMString(MySocket, (ROM BYTE*)"EHLO CONTACTUNION\r\n");
			   		   TCPFlush(MySocket);
			   		   SMTPState++;
			   		   break;
         
			   	case SMTP_AUTH_LOGIN:
			   		   TCPPutROMString(MySocket, (ROM BYTE*)"AUTH LOGIN\r\n");
			   		   TCPFlush(MySocket);
			   		   SMTPState++;
			   		   break;
         
			   	case SMTP_AUTH_USERNAME:
			   		   // Base 64 encode and transmit the username.
			   		   //XEEReadStr2Buffer(EMAIL_USERNAME_ADDR, StringBuffer, &w);
			   		   //RAMStrPtr = StringBuffer;
			   		   RAMStrPtr = EmailUsername;
			   		   w = strlen((char *)EmailUsername);
			   		   while(w)
			   		   {
			   		   	  i = 0;
			   		   	  while((i < w) && (i < sizeof(vBase64Buffer)*3/4))
			   		   	  {
			   		   	  	vBase64Buffer[i] = *RAMStrPtr++;
			   		   	  	i++;
			   		   	  }
			   		   	  w -= i;					
			   		   	  Base64Encode(vBase64Buffer, i, vBase64Buffer, sizeof(vBase64Buffer));
			   		   	  TCPPutArray(MySocket, vBase64Buffer, sizeof(vBase64Buffer));
			   		   }
			   		   TCPPutROMString(MySocket, (ROM BYTE*)"\r\n");
			   		   TCPFlush(MySocket);
			   		   SMTPState++;
			   		   break;
         
			   	case SMTP_AUTH_PASSWORD:
			   		   // Base 64 encode and transmit the password
			   		   //XEEReadStr2Buffer(EMAIL_PASSWORD_ADDR, StringBuffer, &w);
			   		   w = strlen((char*)EmailPassword);
			   		   RAMStrPtr = EmailPassword;
			   		   while(w)
			   		   {
			   		   	  i = 0;
			   		   	  while((i < w) && (i < sizeof(vBase64Buffer)*3/4))
			   		   	  {
			   		   	  	vBase64Buffer[i] = *RAMStrPtr++;
			   		   	  	i++;
			   		   	  }
			   		   	  w -= i;					
			   		   	  Base64Encode(vBase64Buffer, i, vBase64Buffer, sizeof(vBase64Buffer));
			   		   	  TCPPutArray(MySocket, vBase64Buffer, sizeof(vBase64Buffer));
			   		   }
			   		   TCPPutROMString(MySocket, (ROM BYTE*)"\r\n");
			   		   TCPFlush(MySocket);
			   		   SMTPState++;
			   		   break;
         
			   	case SMTP_MAILFROM:
			   		   // Send MAIL FROM header.  Note that this is for the SMTP server validation, 
			   		   // not what actually will be displayed in the recipients mail client as a 
			   		   // return address.
			   		   //XEEReadStr2Buffer(EMAIL_FROM_ADDR, StringBuffer, &w);
			   		   if (!IsValidEmailAddress(EmailFrom))
			   		   {
			   		      SMTPState = SMTP_RCPTTOCC_INIT;
			   		      break;	
                }
			   		   RAMStrPtr = FindEmailAddress(EmailFrom, &wAddressLength);
			   		   TCPPutROMString(MySocket, (ROM BYTE*)"MAIL FROM:<");
			   		    
			   		   TCPPutArray(MySocket, RAMStrPtr, wAddressLength);
			   		   TCPPutROMString(MySocket, (ROM BYTE*)">\r\n");
			   		   TCPFlush(MySocket);
			   		   SMTPState++;
			   		   break;
         
			   	case SMTP_RCPTTO_INIT:
			   		   // See if there are any (To) recipients to process
			   		   
			   		   //XEEReadStr2Buffer(EMAIL_TO_ADDR, StringBuffer, &w);
			   		   if (!IsValidEmailAddress(EmailSendTo))
			   		   {
			   		      SMTPState = SMTP_RCPTTOCC_INIT;
			   		      break;	
                }
			   		   RAMStrPtr = FindEmailAddress(EmailSendTo, &wAddressLength);
			   		   if(wAddressLength)
			   		   	{
			   		   		SMTPState = SMTP_RCPTTO;
			   		   		break;
			   		   	}
			   		   SMTPState = SMTP_RCPTTOCC_INIT;
			   		   break;
         
			   	case SMTP_RCPTTO:
			   	case SMTP_RCPTTOCC:
			   	case SMTP_RCPTTOBCC:
			   		   TCPPutROMString(MySocket, (ROM BYTE*)"RCPT TO:<");
			   		   TCPPutArray(MySocket, RAMStrPtr, wAddressLength);
			   		   TCPPutROMString(MySocket, (ROM BYTE*)">\r\n");
			   		   TCPFlush(MySocket);
			   		   SMTPState++;
			   		   break;
         
			   	case SMTP_RCPTTO_ISDONE:
			   		   // See if we have any more (To) recipients to process
			   		   // If we do, we must roll back a couple of states
			   		   RAMStrPtr = FindEmailAddress(RAMStrPtr+wAddressLength, &wAddressLength);
	             
			   		   if(wAddressLength)
			   		   {
			   		   	SMTPState = SMTP_RCPTTO;
			   		   	break;
			   		   }
               
			   		   // All done with To field
			   		   SMTPState++;
			   		   //No break
         
			   	case SMTP_RCPTTOCC_INIT:
			   		   // See if there are any Carbon Copy (CC) recipients to process
			   		   //XEEReadStr2Buffer(EMAIL_CC_ADDR, StringBuffer, &w);
			   		   if (!IsValidEmailAddress(EmailSendCc))
			   		   {
			   		      SMTPState = SMTP_DATA;;
			   		      break;	
                }
			   		   RAMStrPtr = FindEmailAddress(EmailSendCc, &wAddressLength);
			   		   if(wAddressLength)
			   		   	{
			   		   		SMTPState = SMTP_RCPTTOCC;
			   		   		break;
			   		   	}
			   		   SMTPState = SMTP_RCPTTOBCC_INIT;
			   		   break;
         
			   	case SMTP_RCPTTOCC_ISDONE:
			   		   RAMStrPtr = FindEmailAddress(RAMStrPtr+wAddressLength, &wAddressLength);
			   		   if(wAddressLength)
			   		   {
			   		   	SMTPState = SMTP_RCPTTOCC;
			   		   	break;
			   		   }
			   		   // All done with CC field
			   		   SMTPState =SMTP_DATA;
			   		   //No break
                                          
			   	case SMTP_DATA:
			   		   TCPPutROMString(MySocket, (ROM BYTE*)"DATA\r\n");
			   		   SMTPState++;
			   		   PutHeadersState = PUTHEADERS_FROM_INIT;
			   		   TCPFlush(MySocket);
			   		   break;
         
			   	case SMTP_DATA_HEADER:
			   		   while((PutHeadersState != PUTHEADERS_DONE) && (TCPIsPutReady(MySocket) > 64u))
			   		   {
			   		   	  switch(PutHeadersState)
			   		   	  {
			   		   	  	case PUTHEADERS_FROM_INIT:
			   		   	  	     PutHeadersState = PUTHEADERS_FROM;
			   		   	  		   TCPPutROMString(MySocket, (ROM BYTE*)"From: ");
			   		   	  		   break;
			   		   	  	case PUTHEADERS_FROM:
			   		   	  	     TCPPutString(MySocket, EmailFrom); 
			   		   	  	     PutHeadersState = PUTHEADERS_TO_INIT;
			   		   	  		   break;
			   		   	  	case PUTHEADERS_TO_INIT:
			   		   	  		   PutHeadersState = PUTHEADERS_TO;
			   		   	  		   TCPPutROMString(MySocket, (ROM BYTE*)"\r\nTo: ");
			   		   	  		   break;
			   		   	  	case PUTHEADERS_TO:
			   		   	  	     TCPPutString(MySocket, EmailSendTo);
			   		   	  	     PutHeadersState = PUTHEADERS_CC_INIT;
			   		   	  		   break;
			   		   	  	case PUTHEADERS_CC_INIT:
			   		   	  	     PutHeadersState = PUTHEADERS_CC;
			   		   	  		   TCPPutROMString(MySocket, (ROM BYTE*)"\r\nCC: ");
			   		   	  		   break;
			   		   	  	case PUTHEADERS_CC:
			   		   	  	    if (!IsValidEmailAddress(EmailSendCc))
			   		            {
			   		               PutHeadersState = PUTHEADERS_SUBJECT_INIT;
			   		               break;	
                        }
			   		   	  	    TCPPutString(MySocket, EmailSendCc);
			   		   	  	    PutHeadersState = PUTHEADERS_SUBJECT_INIT;
			   		   	  		  break;
                  
			   		   	  	case PUTHEADERS_SUBJECT_INIT:
			   		   	  	     PutHeadersState = PUTHEADERS_SUBJECT;
			   		   	  	     TCPPutROMString(MySocket, (ROM BYTE*)"\r\nSubject: ");
			   		   	  		   break;
			   		   	  		
			   		   	  	case PUTHEADERS_SUBJECT: 
			   		   	  		   GetNetBIOSNameStr(AppConfig.NetBIOSName, StringBuffer); //Host name
			   		   	  	     TCPPutROMString(MySocket, StringBuffer);
			   		   	  	     if (EmailQueue.type[EmailQueue.front] == EMAIL_INPUT)
			   		   	  	     {
			   		   	  	          if (IsSet(SubjectInEEPROM.Val, EmailQueue.list[EmailQueue.front]))
					                    {
					                         TCPPutROMString(MySocket, (ROM BYTE*)" - ");
					                         wLen = XEERead1BYTE(SUB[EmailQueue.list[EmailQueue.front]]);
					                         XEEReadStr2Buffer(SUB[EmailQueue.list[EmailQueue.front]], StringBuffer, &wLen);
					                         TCPPutString(MySocket, StringBuffer);	
			                        }
					                    else
					                    {
			   		   	  	               TCPPutROMString(MySocket, (ROM BYTE*)" - Input ");
			   		                       TCPPut(MySocket, EmailQueue.list[EmailQueue.front] + 0x31);
			   		                  }
			   		                  
			   		   	  	          if (EmailQueue.state[EmailQueue.front] == CONTACT_STATE_ON)
					                    {
					                        //if (IsSet(ReverseInEEPROM.Val, EmailQueue.list[EmailQueue.front]))
					                        //{
					                        //   TCPPutROMString(MySocket, (ROM BYTE*)" - OFF");
					                        //}
					                        //else 
					                        //{
					                           TCPPutROMString(MySocket, (ROM BYTE*)" - ON");	
					                        //}
					                    }
					                    else if (EmailQueue.state[EmailQueue.front] == CONTACT_STATE_OFF)
					                    {
					                        //if (IsSet(ReverseInEEPROM.Val, EmailQueue.list[EmailQueue.front]))
					                        //{
					                        //   TCPPutROMString(MySocket, (ROM BYTE*)" - ON");
					                        //}
					                        //else 
					                        //{
					                           TCPPutROMString(MySocket, (ROM BYTE*)" - OFF");
					                        //}
					                    }
			   		   	  	     }
			   		   	  	     else if (EmailQueue.type[EmailQueue.front] == EMAIL_TEST)
			   		   	  	     {
			   		   	  	         TCPPutROMString(MySocket, (ROM BYTE*)" - Email Configuration Test");
			   		   	  	     }
			   		   	  	     else if (EmailQueue.type[EmailQueue.front] == EMAIL_LINK_DOWN)
			   		   	  	     {
			   		   	  	         TCPPutROMString(MySocket, (ROM BYTE*)" - System Link is Down");
			   		   	  	     }
			   		   	  	     else if (EmailQueue.type[EmailQueue.front] == EMAIL_LINK_UP)
			   		   	  	     {
			   		   	  	         TCPPutROMString(MySocket, (ROM BYTE*)" - System Link is Up");	
			   		   	  	     }
			   		   	  	     else if (EmailQueue.type[EmailQueue.front] == EMAIL_OUTPUT)
			   		   	  	     {
			   		   	  	          if (IsSet(RelayNameInEEPROM.Val,EmailQueue.list[EmailQueue.front]))
			   		                  {
			   		                       TCPPutROMString (MySocket, (ROM BYTE*)" - ");
			   		                       XEEReadStr2Buffer(RNAME[EmailQueue.list[EmailQueue.front]], StringBuffer, &wLen);
			   		                       TCPPutROMString (MySocket, StringBuffer);
			   		                  }
			   		                  else 
			   		                  {
			   		                       TCPPutROMString(MySocket, (ROM BYTE*)" - Relay ");  // If Subject is not available, then use the default name, such as "Relay 1"
					                         TCPPut(MySocket, EmailQueue.list[EmailQueue.front] + 0x31);
					                    }
					                    if (EmailQueue.state[EmailQueue.front] == CONTACT_STATE_ON)
			  		                  {
			  		                       TCPPutROMString(MySocket, (ROM BYTE*)" - ON");
			  		                  }
			  		                  else if (EmailQueue.state[EmailQueue.front] == CONTACT_STATE_OFF)
			  		                  {
			  		                       TCPPutROMString(MySocket, (ROM BYTE*)" - OFF");
			  		                  }
			   		   	  	     }
			   		   	  	     PutHeadersState = PUTHEADERS_OTHER_INIT;
         		   	  			 break;
                  
			   		   	  	case PUTHEADERS_OTHER_INIT:
			   		   	  	     TCPPutROMArray(MySocket, (ROM BYTE*)"\r\n", 2);
			   		   	  		   PutHeadersState = PUTHEADERS_DONE;
			   		   	  		   SMTPState++;
			   		   	  		   break;
			   		   	  		
			   		   	  	case PUTHEADERS_OTHER:
			   		   	  		   break;
			   		   	  	// Default case needed to supress compiler diagnostics
			   		   	  	default:
			   		   	  		break;
			   		   	  }
			   		   }
			   		   TCPFlush(MySocket);
			   		   break;
		     
			   	case SMTP_DATA_BODY_INIT:
			   		   if(TCPIsPutReady(MySocket) < 150) 
			   		          return; //break;
			   		   if (EmailQueue.type[EmailQueue.front] == EMAIL_INPUT)
			   		   {       
			   		       TCPPutROMString(MySocket, (ROM BYTE*)"Input ");
			   		       TCPPut(MySocket, EmailQueue.list[EmailQueue.front] + 0x31);
			   		       if (IsSet(SubjectInEEPROM.Val, EmailQueue.list[EmailQueue.front]))
					         {
     			   		        TCPPutROMString(MySocket, (ROM BYTE*)": ");
					              wLen = XEERead1BYTE(SUB[EmailQueue.list[EmailQueue.front]]);
					              XEEReadStr2Buffer(SUB[EmailQueue.list[EmailQueue.front]], StringBuffer, &wLen);
					              TCPPutString(MySocket, StringBuffer);	
			             }
			             
			   		       if (EmailQueue.state[EmailQueue.front] == CONTACT_STATE_ON)
					         {
					              //if (IsSet(ReverseInEEPROM.Val, EmailQueue.list[EmailQueue.front]))
					              //{
					              //   TCPPutROMString(MySocket, (ROM BYTE*)" - OFF");
					              //}
					              //else 
					              //{
					                 TCPPutROMString(MySocket, (ROM BYTE*)" - ON");	
					              //}
					         }
					         else if (EmailQueue.state[EmailQueue.front] == CONTACT_STATE_OFF)
					         {
					              //if (IsSet(ReverseInEEPROM.Val, EmailQueue.list[EmailQueue.front]))
					              //{
					              //   TCPPutROMString(MySocket, (ROM BYTE*)" - ON");
					              //}
					              //else 
					              //{
					                 TCPPutROMString(MySocket, (ROM BYTE*)" - OFF");
					              //}
					         }
			   	     }
			   	     else if (EmailQueue.type[EmailQueue.front] == EMAIL_TEST||EmailQueue.type[EmailQueue.front] == EMAIL_LINK_DOWN||EmailQueue.type[EmailQueue.front] == EMAIL_LINK_UP)
			   	     {
			   	     	  TCPPutROMString(MySocket, (ROM BYTE*)"   \n\n");
			   	     } 
			   	     else if (EmailQueue.type[EmailQueue.front] == EMAIL_OUTPUT)
			   	     {
			   	         TCPPutROMString(MySocket, (ROM BYTE*)"Relay ");
			   		       TCPPut(MySocket, EmailQueue.list[EmailQueue.front] + 0x31);
			   		       if (IsSet(RelayNameInEEPROM.Val,EmailQueue.list[EmailQueue.front]))
			   		       {
			   		            TCPPutROMString(MySocket, (ROM BYTE*)": ");
			   		            XEEReadStr2Buffer(RNAME[EmailQueue.list[EmailQueue.front]], StringBuffer, &wLen);
			   		            TCPPutROMString (MySocket, StringBuffer);
			   		            TCPPutROMString(MySocket, (ROM BYTE*)" - is now ");
			   		       }
		  		         else 
		  		         	    TCPPutROMString(MySocket, (ROM BYTE*)" is now ");
		  		         
		  		         if (EmailQueue.method[EmailQueue.front] != CONTACT_CTR_AUTO)
			  		       {
			  		           TCPPutROMString(MySocket, (ROM BYTE*)"(Administratively) ");
			  		       }
			  		       if (EmailQueue.state[EmailQueue.front] == CONTACT_STATE_ON)
			  		       {
			  		            TCPPutROMString(MySocket, (ROM BYTE*)"ON.");
			  		       }
			  		       else if (EmailQueue.state[EmailQueue.front] == CONTACT_STATE_OFF)
			  		       {
			  		            TCPPutROMString(MySocket, (ROM BYTE*)"OFF.");
			  		       }
			   	     } 
               TCPPutROMString(MySocket, (ROM BYTE*)"\r\n");
			   		   TCPFlush(MySocket);
			   		   SMTPState++;
			   		   break;
		     
			   	case SMTP_DATA_BODY:
               if (EmailQueue.type[EmailQueue.front] == EMAIL_INPUT)
			   		   { 
			   		       if (IsSet(InputMsgInEEPROM.Val, EmailQueue.list[EmailQueue.front]))
			   		       {
			   		          TCPPutROMString(MySocket, (ROM BYTE*)"\nInput Description: ");
			   		          wLen = XEERead1BYTE(MSG[EmailQueue.list[EmailQueue.front]]);
			   		          XEEReadStr2Buffer(MSG[EmailQueue.list[EmailQueue.front]], StringBuffer, &wLen);
			   		          TCPPutString(MySocket, StringBuffer);
			   		          TCPPutROMString(MySocket,  "\n");
			   		       }
			   	     }
			   	     else if (EmailQueue.type[EmailQueue.front] == EMAIL_TEST)
			   		   { 
					          TCPPutROMString(MySocket, (ROM BYTE*)"Test email successfully sent from RLH Industries Smart IO device.\n");

			   		   }
			   		   else if (EmailQueue.type[EmailQueue.front] == EMAIL_LINK_DOWN)
			   		   { 
			   		   	    GetNetBIOSNameStr(AppConfig.NetBIOSName,StringBuffer);
			   		   	    TCPPutROMString(MySocket, StringBuffer);
        		        TCPPutROMString(MySocket, (ROM BYTE*)" - System Link is Down, check connectivity to your remote device.\n"); 
			   		   }
			   		   else if (EmailQueue.type[EmailQueue.front] == EMAIL_LINK_UP)
			   		   { 
			   		   	    GetNetBIOSNameStr(AppConfig.NetBIOSName, StringBuffer);
			   		   	    TCPPutROMString(MySocket, StringBuffer);
					          TCPPutROMString(MySocket, (ROM BYTE*)" - System Link is Up !\n");
			   		   }
			   		   else if (EmailQueue.type[EmailQueue.front] == EMAIL_OUTPUT)
			   		   {
			   		      if (IsSet(RelayDesInEEPROM.Val,EmailQueue.list[EmailQueue.front]))
			   		      {
			   		            TCPPutROMString(MySocket,  "\nRelay Description: ");
			   		            XEEReadStr2Buffer(RDES[EmailQueue.list[EmailQueue.front]], StringBuffer, &wLen);
			   		            TCPPutROMString(MySocket, StringBuffer);
			   		            TCPPutROMString(MySocket,  "\n");
			   		      }
			   		   }
			   		   TCPPutROMString(MySocket, (ROM BYTE*)"\nEvent Time: ");
					     ptr = EmailQueue.eventtime[EmailQueue.front];
					     TCPPutString(MySocket, ptr);
					     TCPPutROMString(MySocket, (ROM BYTE*)"\n\n");
					     GetNetBIOSNameStr(AppConfig.NetBIOSName, StringBuffer); //Hostname
			  		   TCPPutROMString(MySocket, StringBuffer);
			  		   TCPPutROMString(MySocket, (ROM BYTE*)" - ");
			  		   PrintIP2Buff(AppConfig.MyIPAddr, StringBuffer);
               TCPPutROMString(MySocket,StringBuffer);
					     TCPPutROMString(MySocket, (ROM BYTE*)"\n\nSmart IO device by RLH Industries Inc.");
               TCPPutROMString(MySocket, (ROM BYTE*)"\r\n.\r\n"); // end mark for the email body
					     TCPFlush(MySocket);
					     SMTPState++;
			   		   break;     
		     
			   	case SMTP_QUIT_INIT:
			   		   SMTPState++;
			   		   ROMStrPtr = (ROM BYTE*)"QUIT\r\n";
			   		   // No break here
         
			   	case SMTP_QUIT:
			   		  if(*ROMStrPtr)
			   		  {
			   		      ROMStrPtr = TCPPutROMString(MySocket, ROMStrPtr);
			   		      TCPFlush(MySocket);
			   		  }
			   		  if(*ROMStrPtr == 0u)
			   		  {
			   		      TransportState = TRANSPORT_CLOSE;
			   		  }
			   		  break;
			   	
			   	// Default case needed to supress compiler diagnostics
			   	default:
			   		  break;
			   }
			   break;
         
		case TRANSPORT_CLOSE:
			   // Close the socket so it can be used by other modules
			   TCPDisconnect(MySocket);
			   MySocket = INVALID_SOCKET;
         
			   // Go back to doing nothing
			   TransportState = TRANSPORT_HOME;
			   break;
	}
}

/*****************************************************************************
  Function:
	void SMTPSendMail(void)

  Summary:
	Initializes the message sending process.

  Description:
	This function starts the state machine that performs the actual
	transmission of the message.  Call this function after all the fields
	in SMTPClient have been set.

  Precondition:
	SMTPBeginUsage returned TRUE on a previous call.

  Parameters:
	None

  Returns:
	None
  ***************************************************************************/
void SMTPSendMail(void)
{
     if (SMTPClient.UseSecurity != 2)
	SMTPFlags.bits.ReadyToStart = TRUE;
     else 
        TLS_SMTPFlags.bits.ReadyToStart = TRUE;
}

/*****************************************************************************
  Function:
	BOOL SMTPIsBusy(void)

  Summary:
	Determines if the SMTP client is busy.

  Description:
	Call this function to determine if the SMTP client is busy performing
	background tasks.  This function should be called after any call to 
	SMTPSendMail, SMTPPutDone to determine if the stack has finished
	performing its internal tasks.  It should also be called prior to any
	call to SMTPIsPutReady to verify that the SMTP client has not
	prematurely disconnected.  When this function returns FALSE, the next
	call should be to SMTPEndUsage to release the module and obtain the
	status code for the operation.

  Precondition:
	SMTPBeginUsage returned TRUE on a previous call.

  Parameters:
	None

  Return Values:
	TRUE - The SMTP Client is busy with internal tasks or sending an 
		on-the-fly message.
	FALSE - The SMTP Client is terminated and is ready to be released.
  ***************************************************************************/
BOOL SMTPIsBusy(void)
{
	if (SMTPClient.UseSecurity != 2)
        	return TransportState != TRANSPORT_HOME;
        else  
                return TLS_TransportState != TLS_TRANSPORT_HOME;
}


/*****************************************************************************
  Function:
	static BYTE *FindEmailAddress(BYTE *str, WORD *wLen)

  Summary:
	Searches a string for an e-mail address.

  Description:
	This function locates an e-mail address in a string.  It is used 
	internally by the SMTP client to parse out the actual address from
	the From and To strings so that the MAIL FROM and RCPT TO commands
	can be sent to the SMTP server.

  Precondition:
	SMTPBeginUsage returned TRUE on a previous call.

  Parameters:
	str - The string in which to search for an e-mail address
	wLen - the length of str

  Returns:
	A pointer to the e-mail address
  ***************************************************************************/
static BYTE *FindEmailAddress(BYTE *str, WORD *wLen)
{
	BYTE *lpStart;
	BYTE c;

	union
	{
		BYTE Val;
		struct
		{
			BYTE FoundAt	     : 1;
		} bits;
	} ParseStates;

	lpStart = str;
	*wLen = 0x0000;
	ParseStates.Val = 0x00;

	while((c = *str++))
	{	
		if(c == '@')
			ParseStates.bits.FoundAt = 1;


		if( !ParseStates.bits.FoundAt &&
		    (c == ' ' || c == ',' || c == ';' ))
		{
			lpStart = str;
			continue;
		}
		else if(c == ',' || c == ';')
			break;

		// Advance to next character
		*wLen += 1;
	}

	return lpStart;
}





BYTE IsValidEmailAddress(BYTE *str)
{
	BYTE c;
	//BYTE IsValid = 0;
	union
	{
		BYTE Val;
		struct
		{
			BYTE FoundAt	      : 1;
			BYTE FoundDot         : 1;
		} bits;
	} ParseStates;

	ParseStates.Val = 0x00;

	while((c = *str++))
	{	
		if(c == '@')
		{
			ParseStates.bits.FoundAt = 1;
			
		}
	  else if (c == '.')
	  {
	       if (ParseStates.bits.FoundAt)
	           return TRUE;
    }
	}

   return FALSE;
}

#endif








