/********************************************************************
 FileName:      HardwareProfile.h
 Dependencies:  See INCLUDES section
 Processor:     PIC32
 Hardware:      The code is natively intended to be used on the 
                  following hardware platforms: 
                  Explorer 16
                  USB Starter Kit
                  Ethernet Starter Kit
                  The firmware may be modified for use on other 
                  platforms by editing this file (HardwareProfile.h)
 Compiler:  	Microchip C32 (for PIC32)
 Company:       Microchip Technology, Inc.

 Software License Agreement:

 The software supplied herewith by Microchip Technology Incorporated
 (the �Company�) for its PIC� Microcontroller is intended and
 supplied to you, the Company�s customer, for use solely and
 exclusively on Microchip PIC Microcontroller products. The
 software is owned by the Company and/or its supplier, and is
 protected under applicable copyright laws. All rights are reserved.
 Any use in violation of the foregoing restrictions may subject the
 user to criminal sanctions under applicable laws, as well as to
 civil liability for the breach of the terms and conditions of this
 license.

 THIS SOFTWARE IS PROVIDED IN AN �AS IS� CONDITION. NO WARRANTIES,
 WHETHER EXPRESS, IMPLIED OR STATUTORY, INCLUDING, BUT NOT LIMITED
 TO, IMPLIED WARRANTIES OF MERCHANTABILITY AND FITNESS FOR A
 PARTICULAR PURPOSE APPLY TO THIS SOFTWARE. THE COMPANY SHALL NOT,
 IN ANY CIRCUMSTANCES, BE LIABLE FOR SPECIAL, INCIDENTAL OR
 CONSEQUENTIAL DAMAGES, FOR ANY REASON WHATSOEVER.

********************************************************************/


#ifndef HARDWARE_PROFILE_H
#define HARDWARE_PROFILE_H


#define SYS_FREQ (80000000L)



// Common macros 
// Clock frequency values
// These directly influence timed events using the Tick module.  They also are used for UART and SPI baud rate generation.
#define GetSystemClock()		SYS_FREQ			// Hz
#define GetInstructionClock()	(GetSystemClock()/1)	// 
#define GetPeripheralClock()	(GetSystemClock()/1)	// Divisor is dependent on the value of FPBDIV set(configuration bits).

#define mLED               LATAbits.LATA9
#define mLED1              LATAbits.LATA10
// Blinks LED 5 on explorer 16 board
#define BlinkLED()  (mLED = ((ReadCoreTimer() & 0x0800000) == 0))
#define BlinkLED1() (mLED1 = ((ReadCoreTimer() & 0x0800000) == 0))
#define InitLED() do{DDPCON = 0; TRISAbits.TRISA9= 0; TRISAbits.TRISA10= 0; }while(0)
// Switch ON all the LEDs to indicate Error.
#define Error()   (LATAbits.LATA9 = 1; LATAbits.LATA10 = 1; )

// Switch S3 on Explorer 16.
#define ReadSwitchStatus() (PORTReadBits(IOPORT_B, BIT_2) & BIT_2)
	
		


// Specify which SPI to use for the ENC28J60 or ENC624J600.  SPI1 is 
// the topmost slot with pin 1 on it.  SPI2 is the middle slot 
// starting on pin 33.

#define ENC_IN_SPI1     // Use SPI1 with Ex-16 and PIM
//#define ENC_IN_SPI2  // Use SPI2 with USB starterkit + IO expansion board.
		

#define ENC100_INTERFACE_MODE			0
		
// If using a parallel interface, direct RAM addressing can be used (if all 
// addresses wires are connected), or a reduced number of pins can be used 
// for indirect addressing.  If using an SPI interface or PSP Mode 9 or 10 
// (multiplexed 16-bit modes), which require all address lines to always be 
// connected, then this option is ignored. Comment out or uncomment this 
// macro to match your hardware connections.
#define ENC100_PSP_USE_INDIRECT_RAM_ADDRESSING
		

// Auto-crossover pins on Fast 100Mbps Ethernet PICtail/PICtail Plus.  If 
// your circuit doesn't have such a feature, delete these two defines.
#define ENC100_MDIX_TRIS				(TRISBbits.TRISB3)
#define ENC100_MDIX_IO					(LATBbits.LATB3)
		
// ENC624J600 I/O control and status pins
// If a pin is not required for your selected ENC100_INTERFACE_MODE 
// interface selection (ex: WRH/B1SEL for PSP modes 1, 2, 5, and 6), then 
// you can ignore, delete, or put anything for the pin definition.  Also, 
// the INT and POR pins are entirely optional.  If not connected, comment 
// them out.
#define ENC100_INT_TRIS					(TRISEbits.TRISE9)		// INT signal is optional and currently unused in the Microchip TCP/IP Stack.  Leave this pin disconnected and comment out this pin definition if you don't want it.
#define ENC100_INT_IO					(PORTEbits.RE9)

#define ENC100_CS_TRIS					(TRISDbits.TRISD14)	// CS is mandatory when using the SPI interface
#define ENC100_CS_IO					(LATDbits.LATD14)
#define ENC100_POR_TRIS					(TRISDbits.TRISD15)	// POR signal is optional.  If your application doesn't have a power disconnect feature, comment out this pin definition.
#define ENC100_POR_IO					(LATDbits.LATD15)
#define ENC100_ISR_ENABLE		(IEC0bits.INT2IE)
#define ENC100_ISR_FLAG			(IFS0bits.INT2IF)
#define ENC100_ISR_POLARITY		(INTCONbits.INT2EP)
#define ENC100_ISR_PRIORITY		(IPC2bits.INT2IP)
#define ENC100_SPI_ENABLE		(ENC100_SPICON1bits.ON)
#define ENC100_SPI_IF			(IFS0bits.SPI1RXIF)
#define ENC100_SSPBUF			(SPI1BUF)
#define ENC100_SPICON1			(SPI1CON)
#define ENC100_SPISTATbits		(SPI1STATbits)
#define ENC100_SPICON1bits		(SPI1CONbits)
#define ENC100_SPIBRG			(SPI1BRG)

#endif  //HARDWARE_PROFILE_H
