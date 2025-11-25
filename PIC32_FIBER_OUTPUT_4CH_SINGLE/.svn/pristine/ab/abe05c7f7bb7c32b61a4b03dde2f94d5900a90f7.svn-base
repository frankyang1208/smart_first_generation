/*********************************************************************
 *
 *  Main Application Entry Point and TCP/IP Stack
 *   RLH Smart Series Output Device
 *
 *********************************************************************
 * FileName:        main.c
 * Processor:       PIC32
 * Compiler:        Microchip C32 v2.00 or higher
 * Company:         RLH Indursties, Inc.
 *
 *
 * Author               Date                   Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Frank K. Yang	7/29/2015 	 
 ********************************************************************/

#include "platform.h"
#include "Compiler.h"
#include "GenericTypeDefs.h"
#include "Delay.h"
#include "ENCX24J600.h"
#include "Helpers.h"
#include "MAC.h"
#include "Tick.h"
#include "Delay.h"

// Include functions specific to this stack application
#include "main.h"

#pragma config FPLLODIV = DIV_1, FPLLMUL = MUL_20, FPLLIDIV = DIV_2, FWDTEN = OFF, FPBDIV = DIV_1, POSCMOD = XT, FNOSC = PRIPLL, CP = OFF, FSOSCEN = ON /* Enable SOSC */



// Clock frequency values
// These directly influence timed events using the Tick module.  They also are used for UART and SPI baud rate generation.
#define GetSystemClock()		(80000000ul)			// Hz
#define GetInstructionClock()	(GetSystemClock()/1)	// Normally GetSystemClock()/4 for PIC18, GetSystemClock()/2 for PIC24/dsPIC, and GetSystemClock()/1 for PIC32.  Might need changing if using Doze modes.
#define GetPeripheralClock()	(GetSystemClock()/1)	// Normally GetSystemClock()/4 for PIC18, GetSystemClock()/2 for PIC24/dsPIC, and GetSystemClock()/1 for PIC32.  Divisor may be different if using a PIC32 since it's configurable.


#define MAX_CONTACT_NUM             (8ul)
#define MAX_INPUT_NUM               (8ul)
#define MAX_OUTPUT_NUM              (8ul)


#define MESSAGE_TEXT  (0x0)
#define MESSAGE_ACK   (0x1)
#define MESSGAE_LENGTH   (MAX_INPUT_NUM+3)
#define CYCLE_PERIOD     (3)


DWORD CLOCK = 0;
DWORD SEND_CLOCK = 0;
DWORD RECEIVE_CLCOK = 0;
DWORD CYC_SEND_CLOCK = 0;


BYTE GroupNum = 0x29;

BYTE PreviousInputState = 0xff;
BYTE CurrentInputState = 0xff;

BYTE PreviousOutputState = 0x00;
BYTE CurrentOutputState = 0x00;

BOOL IsWaitingAck = FALSE;
BOOL IsReceivedAck = FALSE;
BOOL ValidConnection_TX = FALSE;
BOOL ValidConnection_RX = FALSE;
BOOL IsRxNewPacket = FALSE;



//BYTE SocketBuffer[25];
BYTE TxBuffer[20];
BYTE TxAckBuffer[20];
BYTE RxBuffer[20];


extern MAC_ADDR  remoteMACAddr, MyMACAddr;  //defined in ENCX24J600.c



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
    static DWORD LED10Timer = 0;
    
    static DWORD RESETTimer = 0;
    
    // Initialize application specific hardware
    InitializeBoard();

    TickInit();

    MACInit();
    
    CYC_SEND_CLOCK = TickGet();
    
    while(1)
    {
        
         CheckPower();
        // Blink LED0 (right most one) every second.
         CLOCK = TickGet();
         
         if(CLOCK - LED10Timer >= TICK_SECOND/2ul)
         {
               LED10Timer = TickGet();
               PORTA10_IO ^= 1;
               
         }
         if (ValidConnection_TX && ValidConnection_RX)
             PORTA9_IO = 1;
         else 
             PORTA9_IO = 0;
        

         if (RESETSW_IO == 0u)
          {
              RESETTimer = TickGet();
              
              while (RESETSW_IO == 0u)
              {
                   if (TickGet() - RESETTimer >= 3 * TICK_SECOND)
                   {
                       while(RESETSW_IO == 0u);
                       Reset();	
                   }
              }
          }

        ProcessVittualInputContact();
       
        ProcessOutputContact();
        
        ManageConnection();
        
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
   //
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

    //AD1PCFG = 0xffff; 
    
    PORTA9_TRIS = 0;
    PORTA10_TRIS = 0;
    
        
    
    DC1_TRIS = 1;   
    DC2_TRIS = 1;
    RELAY_TRIS = 0;  //POWER CONTACT
    
    LINK_TRIS = 0;

    AD1PCFG = 0xffff;  //define every Analog/Digital IO as digital IO
    

    RESETSW_TRIS = 1;


          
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
    
    CH0_LED_IO = 0;
    CH1_LED_IO = 0;
    CH2_LED_IO = 0;
    CH3_LED_IO = 0;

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
   BYTE state;
   
   ProcessLANRxPkt();
   
   if (IsRxNewPacket)
        {
              IsRxNewPacket = FALSE;
              ValidConnection_RX = TRUE;
              if (ValidConnection_TX)
                  PostRecvMessage();
              else 
                  return;
        }
   
   state = CurrentOutputState ^ PreviousOutputState;
   if (state == 0) 
      return;
      
   ContactControl(CurrentOutputState);
 
   PreviousOutputState = CurrentOutputState;

}




/*********************************************************************
 * Function:        void ProcessVittualInputContact(void) 
 *
 * PreCondition:    None
 *
 * Input:           None
 *
 * Output:          None
 *
 * Side Effects:    None
 *
 * Overview:        Play a virtual Input to bulid bidirection connection.
 *
 * Note:            None
 ********************************************************************/
void ProcessVittualInputContact(void)  
{
        BYTE  code;  //state, i, realstate;
         
        CurrentInputState = 0xff;
        
       
        code =  CurrentInputState ^ PreviousInputState;
        
        if (!code)  //no event in the input
            return;
            
       PreviousInputState = CurrentInputState;   
       PackMsg2TxBuffer();
       ProcessLANTxPkt();
       CYC_SEND_CLOCK = TickGet();
}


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
    BYTE i;
    //BYTE state;
    
        TxBuffer[0] = MESSGAE_LENGTH;
        TxBuffer[1] = MESSAGE_TEXT;
        TxBuffer[2] = GroupNumber;
        GroupNumber++;
        if (GroupNumber > 0x3f)
             GroupNumber = 0x30;
        
        for (i=0; i<MAX_INPUT_NUM; i++)
        {
             TxBuffer[3+i] = i<<4 | 0x00;  //dumy data
        }
        TxBuffer[MESSGAE_LENGTH] = '\0';  // Null terminate data, but '\0' will not be sent out
}






/*********************************************************************
 * Function:        void PostRecvMessage(void)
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
void PostRecvMessage(void)  
{
      BYTE Contact, i, state;
      BYTE t_CurrentOutputState;
      BYTE ValidMessage = TRUE;
      
     t_CurrentOutputState = CurrentOutputState & 0xff;
     for (i=1; i<MAX_OUTPUT_NUM + 1; i++)
     {
      	 Contact = (RxBuffer[i] >> 4) & 0x0f;
      	 state = RxBuffer[i] & 0x0f;
      	 if (Contact > MAX_INPUT_NUM || state > 1)
      	 {
      	      ValidMessage = FALSE;
      	      break;
      	 }
      	 
     	state = RxBuffer[i] & 0x01;
      	 
        if (state)
             SetBit(&t_CurrentOutputState,  Contact);   //NoContact-1+4
        else 
      	     ClearBit(&t_CurrentOutputState,Contact);   //NoContact-1+4
     }
     if (ValidMessage)
     {
     	  CurrentOutputState = t_CurrentOutputState;
     }
}

void ProcessLANRxPkt(void)
{
      static BYTE MsgAck[MESSGAE_LENGTH] = {MESSGAE_LENGTH, MESSAGE_ACK, 0x06, 0x06, 0x06, 0x06, 0x06,0x06, 0x06, 0x06, 0x06};
      BYTE RxAckMsg[MESSGAE_LENGTH];
      WORD length;
      BYTE MsgType;
      
    
      if(!MACGetHeader())
          return;
          
      length     = MACGet();   //message length
      MsgType    = MACGet();   //message type;
      
      

      	  //MACGetArray(PCMRxBuffer[chip], length.Val - 5);
     if (MsgType == MESSAGE_ACK)
      {
      	   MACGetArray(RxAckMsg, MESSGAE_LENGTH-2);
      	   IsReceivedAck = TRUE;
      }
      else if (MsgType == MESSAGE_TEXT)  //need send answer message to other party
      {
      	    MACGetArray(RxBuffer, MESSGAE_LENGTH-2);
      	    //if (RxBuffer[0] != GroupNum)
      	    {
      	       IsRxNewPacket = TRUE;
      	       GroupNum = RxBuffer[0];
      	    }
      	    //Reply 
      	    while(!MACIsTxReady());
            MACSetWritePtr(BASE_TX_ADDR);
    
            MACPutHeader(&remoteMACAddr, MAC_ARP, MESSGAE_LENGTH);
            MACPutArray(MsgAck, MESSGAE_LENGTH);
            MACFlush();
     } 
}



void ProcessLANTxPkt(void)
{
       while(!MACIsTxReady());
       
       MACSetWritePtr(BASE_TX_ADDR);
    
       MACPutHeader(&remoteMACAddr, MAC_ARP, MESSGAE_LENGTH);
       MACPutArray(TxBuffer, MESSGAE_LENGTH);
       MACFlush();
       
       IsWaitingAck = TRUE;	
       SEND_CLOCK  = TickGet();
}


void ManageConnection(void)
{
   if (IsWaitingAck)
   {
      if (TickGet() - SEND_CLOCK >= 1 * TICK_SECOND)
      {	
   	   if (!IsReceivedAck)
   	   {
   	       ValidConnection_TX = FALSE;
   	   }
   	   else 
   	   {
   	       ValidConnection_TX = TRUE;
   	   }
           IsWaitingAck = FALSE;
           IsReceivedAck = FALSE;
      }
   }
   if (!MACIsLinked())
   {
   	ValidConnection_TX = FALSE;
   	ValidConnection_RX = FALSE;
   }

   if (!(ValidConnection_TX && ValidConnection_RX))
   {
   	    CurrentOutputState = 0x00;
   	    //PORTA_PUT(CurrentOutputState);
        PreviousOutputState = 0x00;
        GroupNum = 0x29;
        CH0_LED_IO = 0;
        CH1_LED_IO = 0;
        CH2_LED_IO = 0;
        CH3_LED_IO = 0;
        ContactControl(CurrentOutputState);
   }
   
   if (TickGet() - CYC_SEND_CLOCK >= CYCLE_PERIOD * TICK_SECOND)
   {
   	  ProcessLANTxPkt();  //Tx again every CYCLE_PERIOD;
   	  CYC_SEND_CLOCK = TickGet();
   }
   

}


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


void CheckPower(void)
{
     if (ValidConnection_TX && ValidConnection_RX)
       RELAY_IO = 0x01; 
    else  
       RELAY_IO = 0x00;
}

void ContactControl(BYTE state)
{
    BYTE temp;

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
}

