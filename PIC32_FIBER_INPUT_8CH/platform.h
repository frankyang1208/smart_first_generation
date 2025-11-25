 /*********************************************************************
 *
 *	Hardware specific definitions for:
 *    - RLH Smart Input NO TCPIP
 *    - PIC32MX795F512L
 *    - Fast 100Mbps Ethernet PICtail Plus (ENC624J600)
 *
 *********************************************************************
 * FileName:        HardwareProfile.h
 * Dependencies:    Compiler.h
 * Processor:       PIC32MX795F512L
 * Compiler:        Microchip C32 v2.00 or higher
 * Company:         RLH, Inc.
 *
 * Author               Date		Comment
 *~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
 * Frank Yang		07/29/2015	
 ********************************************************************/
#ifndef HARDWARE_PROFILE_H
#define HARDWARE_PROFILE_H

#include "Compiler.h"

// Define a macro describing this hardware set up (used in other files)
#define EXPLORER_16


// Set configuration fuses (but only in MainDemo.c where THIS_IS_STACK_APPLICATION is defined)
#if defined(THIS_IS_STACK_APPLICATION)
	#pragma config FPLLODIV = DIV_1, FPLLMUL = MUL_20, FPLLIDIV = DIV_2, FWDTEN = OFF, FPBDIV = DIV_1, POSCMOD = XT, FNOSC = PRIPLL, CP = OFF, FSOSCEN = ON /* Enable SOSC */
#endif


// Clock frequency values
// These directly influence timed events using the Tick module.  They also are used for UART and SPI baud rate generation.
#define GetSystemClock()		(80000000ul)			// Hz
#define GetInstructionClock()	(GetSystemClock()/1)	// Normally GetSystemClock()/4 for PIC18, GetSystemClock()/2 for PIC24/dsPIC, and GetSystemClock()/1 for PIC32.  Might need changing if using Doze modes.
#define GetPeripheralClock()	(GetSystemClock()/1)	// Normally GetSystemClock()/4 for PIC18, GetSystemClock()/2 for PIC24/dsPIC, and GetSystemClock()/1 for PIC32.  Divisor may be different if using a PIC32 since it's configurable.



// Hardware I/O pin mappings

// LEDs
#define INPUT1_TRIS			(TRISAbits.TRISA0)	
#define INPUT1_IO			(PORTAbits.RA0)         
                                                                
#define INPUT2_TRIS			(TRISAbits.TRISA1)	
#define INPUT2_IO			(PORTAbits.RA1)         
                                                                
#define INPUT3_TRIS			(TRISAbits.TRISA2)	
#define INPUT3_IO			(PORTAbits.RA2)         
                                                                
#define INPUT4_TRIS			(TRISAbits.TRISA3)	
#define INPUT4_IO			(PORTAbits.RA3)         

#define INPUT5_TRIS			(TRISAbits.TRISA4)	
#define INPUT5_IO			(PORTAbits.RA4)         
                                                                
#define INPUT6_TRIS			(TRISAbits.TRISA5)	
#define INPUT6_IO			(PORTAbits.RA5)         
                                                                
#define INPUT7_TRIS			(TRISAbits.TRISA6)	
#define INPUT7_IO			(PORTAbits.RA6)         
                                                                
#define INPUT8_TRIS			(TRISAbits.TRISA7)	
#define INPUT8_IO			(PORTAbits.RA7)
                                                                
#define PORTA9_TRIS			(TRISAbits.TRISA9)	// Working LED
#define PORTA9_IO			(LATAbits.LATA9)

#define PORTA10_TRIS			(TRISAbits.TRISA10)	// Networking LED
#define PORTA10_IO			(LATAbits.LATA10)


#define PORTA_GET()			(*((volatile unsigned char*)(&LATA)))
#define PORTA_PUT(a)			(*((volatile unsigned char*)(&LATA)) = (a))


#define LINK_TRIS                        (TRISDbits.TRISD0)  //Link CONTACT
#define LINK_IO                          (LATDbits.LATD0)  

#define DC1_TRIS                        (TRISDbits.TRISD1)  //POWER CONTACT
#define DC1_IO                          (PORTDbits.RD1)  


#define DC2_TRIS                        (TRISDbits.TRISD2)
#define DC2_IO                          (PORTDbits.RD2)

#define RELAY_TRIS                      (TRISDbits.TRISD3)
#define RELAY_IO                        (LATDbits.LATD3)


#define RESETSW_TRIS		(TRISBbits.TRISB2)	// Reset button
#define	RESETSW_IO		(PORTBbits.RB2)



// ENC624J600 Interface Configuration
// Comment out ENC100_INTERFACE_MODE if you don't have an ENC624J600 or 
// ENC424J600.  Otherwise, choose the correct setting for the interface you 
// are using.  Legal values are:
//  - Commented out: No ENC424J600/624J600 present or used.  All other 
//                   ENC100_* macros are ignored.
//	- 0: SPI mode using CS, SCK, SI, and SO pins
//  - 1: 8-bit demultiplexed PSP Mode 1 with RD and WR pins
//  - 2: *8-bit demultiplexed PSP Mode 2 with R/Wbar and EN pins
//  - 3: *16-bit demultiplexed PSP Mode 3 with RD, WRL, and WRH pins
//  - 4: *16-bit demultiplexed PSP Mode 4 with R/Wbar, B0SEL, and B1SEL pins
//  - 5: 8-bit multiplexed PSP Mode 5 with RD and WR pins
//  - 6: *8-bit multiplexed PSP Mode 6 with R/Wbar and EN pins
//  - 9: 16-bit multiplexed PSP Mode 9 with AL, RD, WRL, and WRH pins
//  - 10: *16-bit multiplexed PSP Mode 10 with AL, R/Wbar, B0SEL, and B1SEL 
//        pins
// *IMPORTANT NOTE: DO NOT USE PSP MODE 2, 4, 6, OR 10 ON EXPLORER 16! 
// Attempting to do so will cause bus contention with the LCD module which 
// shares the PMP.  Also, PSP Mode 3 is risky on the Explorer 16 since it 
// can randomly cause bus contention with the 25LC256 EEPROM.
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
#define ENC100_INT_TRIS				(TRISEbits.TRISE9)		// INT signal is optional and currently unused in the Microchip TCP/IP Stack.  Leave this pin disconnected and comment out this pin definition if you don't want it.
#define ENC100_INT_IO				(PORTEbits.RE9)

// SPI pinout
#define ENC100_CS_TRIS					(TRISDbits.TRISD14)	// CS is mandatory when using the SPI interface
#define ENC100_CS_IO					(LATDbits.LATD14)
#define ENC100_POR_TRIS					(TRISDbits.TRISD15)	// POR signal is optional.  If your application doesn't have a power disconnect feature, comment out this pin definition.
#define ENC100_POR_IO					(LATDbits.LATD15)


// ENC624J600 SPI SFR register selection (controls which SPI peripheral to 
// use on PICs with multiple SPI peripherals).  If a parallel interface is 
// used (ENC100_INTERFACE_MODE is >= 1), then the SPI is not used and this 
// section can be ignored or deleted.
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


// 25LC256 I/O pins
#define EEPROM_CS_TRIS		(TRISDbits.TRISD12)
#define EEPROM_CS_IO		(LATDbits.LATD12)
#define EEPROM_SCK_TRIS		(TRISGbits.TRISG6)
#define EEPROM_SDI_TRIS		(TRISGbits.TRISG7)
#define EEPROM_SDO_TRIS		(TRISGbits.TRISG8)
#define EEPROM_SPI_IF		(IFS1bits.SPI2RXIF)
#define EEPROM_SSPBUF		(SPI2BUF)
#define EEPROM_SPICON1		(SPI2CON)
#define EEPROM_SPICON1bits	(SPI2CONbits)
#define EEPROM_SPIBRG		(SPI2BRG)
#define EEPROM_SPISTAT		(SPI2STAT)
#define EEPROM_SPISTATbits	(SPI2STATbits)




#endif // #ifndef HARDWARE_PROFILE_H
