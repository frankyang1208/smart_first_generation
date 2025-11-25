/*********************************************************************
 *  SMTP Client
 *********************************************************************
 * FileName:        SMTP.c
 * Dependencies:    TCP/IP stack
 * Processor:       PIC18
 * Compiler:       Microchip C18 v3.30 or higher
 *					
 * Company:        RLH Industries, Inc.
 *
 * Author               Date      Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Frank K. Yang 	4/26/2013  Moved from IP_Monitor.c
 ********************************************************************/
#define __SMTPDEMO_C

#include "TCPIPConfig.h"

#include "TCPIP_Stack/TCPIP.h"
#include "main.h"
//#include "ping.h"
#include "application.h"

BYTE EmailServer[50];
BYTE EmailUsername[50];
BYTE EmailPassword[20];
BYTE EmailFrom[100];
BYTE EmailSendTo[100];
BYTE EmailSendCc[100];

//BYTE bContactAlarm  = FALSE;

BYTE bSMTPDoneFlag = TRUE;
BYTE EmailSentSuccessfully = FALSE;
BOOL IsRepeat = FALSE;
DWORD SMTP_RepeatTimer=0;


#define SMTP_REPEAT_INTERVAL		(60ull* TICK_SECOND)  
void ResetEmail(void);  
void SMTP(void);

/*****************************************************************************
  Function:
	void SMTP(void)

  Description:
	This function demonstrates the use of the SMTP client.  The function is
	called periodically by the stack, and checks if BUTTON2 and BUTTON3 are
	pressed simultaneously.  If they are, it attempts to send an e-mail 
	message using parameters hard coded in the function below.
	
	For an example of sending a longer message (one that does not exist in
	RAM all at once), see the commented secondary implementation of this
	function in this file (SMTPDemo.c) below.  For an example of sending
	a message using parameters gathered at run time, and/or a message with 
	attachments, see the implementation of HTTPPostEmail in CustomHTTPApp.c.

  Precondition:
	The SMTP client is initialized.

  Parameters:
	None

  Returns:
  	None
  ***************************************************************************/
 
void SMTP(void)
{
	static enum
	{
		MAIL_HOME = 0,
		MAIL_BEGIN,
		MAIL_SMTP_FINISHING,
		MAIL_DONE
	} MailState = MAIL_HOME;
	
	switch(MailState)
	{
		case MAIL_HOME:
		        if (EmailQueue.size == 0)   //the queue is empty.
                 return;
            if(!bSMTPDoneFlag) 
                 return;
            if (IsRepeat)
		        {
		            if (TickGet()-SMTP_RepeatTimer < SMTP_REPEAT_INTERVAL)
		               return;	
		        }
		        IsRepeat = FALSE;     

            MailState++;
            bSMTPDoneFlag = FALSE;
            EmailSentSuccessfully = FALSE;
 		case MAIL_BEGIN:
			      if(SMTPBeginUsage())
			      {
			      	SMTPSendMail();
			      	MailState++;
            
			      }
			      break;

		case MAIL_SMTP_FINISHING:
			      if(!SMTPIsBusy())
			      {
			      	// Finished sending mail
			      	MailState++;
			      	SMTPEndUsage();
			      	
			      }
			      break;

		case MAIL_DONE:

			     bSMTPDoneFlag = TRUE;
			     
			     if (EmailSentSuccessfully)
			     {
			        EmailQueue.front++;
			        
			        if ( EmailQueue.size != 0)
			        {
			             EmailQueue.size--;
			        }
              if (EmailQueue.front > QUEUE_LENGTH -1)
              {
                  EmailQueue.front = 0;
              }
           }
           else 
           {
                 SMTP_RepeatTimer = TickGet();
                 IsRepeat = TRUE;	
           }
           MailState = MAIL_HOME;
			     break;
	}
}

void ResetEmail(void)
{
     EmailQueue.rear = 0;
     EmailQueue.front = 0;
     EmailQueue.size = 0;	
     SMTP_RepeatTimer = TickGet();	
     IsEmailServerChanged=TRUE;
}



