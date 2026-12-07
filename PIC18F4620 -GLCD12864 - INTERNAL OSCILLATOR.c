//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*USFULL LIBRARIES*/////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include <xc.h>
#include "CODE MPLABX/LOGO1.h"
#include "CODE MPLABX/LOGO2.h"
#include "CODE MPLABX/font.h"
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*DEFINED THE PINS OF LCD*//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define LCD1602_RS RE0
#define LCD1602_RW RE1	//DELETE AFTER WORKING!!! W/R CONNECT TO GND!!!
#define LCD1602_EN RE2

#define LCD1602_D4 RD4
#define LCD1602_D5 RD5
#define LCD1602_D6 RD6
#define LCD1602_D7 RD7
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*DEFINITIONS FOR LCD*//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define _XTAL_FREQ 8000000
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*CONFIGURATION WORD *//////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////

//CONFIG1H
 #pragma config OSC=INTIO67 //HS               //RA6+RA7 AS I/O (PORT)
 #pragma config FCMEN=OFF
 #pragma config IESO=OFF
//CONFIG2L
 #pragma config PWRT=OFF
 #pragma config BOREN=OFF//???
 //#pragma config BORV=46//???
//CONFIG2H
 #pragma config WDT=OFF
// #pragma config WDTPS=//???
//CONFIG3H
 #pragma config MCLRE=ON
 #pragma config LPT1OSC=OFF
 #pragma config PBADEN=OFF/////////////
//#pragma config CCP2MX=PORTC
//CONFIG4L
 #pragma config STVREN=OFF///////////
 #pragma config LVP=OFF
 #pragma config XINST=OFF
//CONFIG5L
 #pragma config CP0=OFF
 #pragma config CP1=OFF
 #pragma config CP2=OFF
 #pragma config CP3=OFF
//CONFIG5H
 #pragma config CPB=OFF
 #pragma config CPD=OFF
//CONFIG6L
 #pragma config WRT0=OFF
 #pragma config WRT1=OFF
 #pragma config WRT2=OFF
 #pragma config WRT3=OFF
//CONFIG6H
 #pragma config WRTB=OFF
 #pragma config WRTC=OFF
 #pragma config WRTD=OFF
//CONFIG7L
 #pragma config EBTR0=OFF
 #pragma config EBTR1=OFF
 #pragma config EBTR2=OFF
 #pragma config EBTR3=OFF
//CONFIG7H
 #pragma config EBTRB=OFF


#define  LCD_DATA_POUT    TRISD=0x00
#define  LCD_Control_OUT  TRISE&=0X00
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*FUNCTIONS*////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void LCD1602_INITIAL();
void LCD1602_PORT(unsigned char data);
void LCD1602_WRITE_COMMAND(unsigned char data);
void LCD1602_CLEAR();
void LCD1602_SET_CURSOR(unsigned char line,unsigned char place);
void LCD1602_WRITE_CHAR(unsigned char data);
void LCD1602_WRITE_STRING(unsigned char *data);
///////////
void LCD_EnableGraphics();
void LCD_DisableGraphics();
void LCD_ClearGraphics();
void LCD_WriteByte(unsigned char command);
void LCD_WriteData(unsigned char data);
void LCD_WriteCommand(unsigned char command);
void LCD_FillScreenGraphics(const unsigned char* graphic);
void LCD_GraphicsDisplayString(unsigned char line, char* str);
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*INITIAL LCD 1602 FOR 8 BITS*//////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void LCD1602_INITIAL()
{
	LCD1602_PORT(0x00);				//0x00 data
	LCD1602_RS=0;					//choose IR register (command)
	__delay_ms(25);					//wait to voltage on lcd 1602 be 4.5v


  	LCD1602_WRITE_COMMAND(0x03);	//initial command
	__delay_ms(5);
  	LCD1602_WRITE_COMMAND(0x03);	//initial command
	__delay_ms(11);
  	LCD1602_WRITE_COMMAND(0x03);	//initial command

  	LCD1602_WRITE_COMMAND(0x02);    //function set
  	LCD1602_WRITE_COMMAND(0x02);
  	LCD1602_WRITE_COMMAND(0x08);
  	LCD1602_WRITE_COMMAND(0x00);
  	LCD1602_WRITE_COMMAND(0x0C);    //display on,cursor off,blink off
  	LCD1602_WRITE_COMMAND(0x00);
  	LCD1602_WRITE_COMMAND(0x06);    //entry mode, set increment
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*THE PORT FROM PIC TO LCD 1602*////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void LCD1602_PORT(unsigned char data)
{									//the 8 bits to lcd 1602
	if(data&1)
	{
		LCD1602_D4=1;
	}
	else
	{
		LCD1602_D4=0;
	}
	if(data&2)
	{
		LCD1602_D5=1;
	}
	else
	{
		LCD1602_D5=0;
	}
	if(data&4)
	{
		LCD1602_D6=1;
	}
	else
	{
		LCD1602_D6=0;
	}
	if(data&8)
	{
		LCD1602_D7=1;
	}
	else
	{
		LCD1602_D7=0;
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*THE PORT FROM PIC TO LCD 1602*////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void LCD1602_WRITE_COMMAND(unsigned char data)
{
  LCD1602_RS=0;             //choose IR register (command)
  LCD1602_PORT(data);       //data transfer
  LCD1602_EN=1;             //E = '1' (E must change from '1' to '0' to enable the lcd 1602)
  __delay_ms(5);
  LCD1602_EN=0;             //E = '0'
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*COMMAND TO LCD 1602 - CLEAR DISPLAY*//////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void LCD1602_CLEAR()
{
	  LCD1602_WRITE_COMMAND(0);
	  LCD1602_WRITE_COMMAND(1);
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*PLACE CURSOR IN LCD 1602*/////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void LCD1602_SET_CURSOR(unsigned char line,unsigned char place)
{
    	unsigned char a,b,c;

	switch(line)
	{
		case 1:										//line no.1
                                a=0x80+place;
                                b=a>>4;								//shift the data to D4-D7
                                c=(0x80+place)&0x0F;
                                LCD1602_WRITE_COMMAND(b);
                                LCD1602_WRITE_COMMAND(c);
				break;
		case 2:										//line no.2
                                a=0x90+place;
                                b=a>>4;								//shift the data to D4-D7
                                c=(0x90+place)&0x0F;
                                LCD1602_WRITE_COMMAND(b);
                                LCD1602_WRITE_COMMAND(c);
				break;
		case 3:										//line no.3
                                a=0x88+place;
                                b=a>>4;								//shift the data to D4-D7
                                c=(0x88+place)&0x0F;
                                LCD1602_WRITE_COMMAND(b);
                                LCD1602_WRITE_COMMAND(c);
				break;
		case 4:										//line no.4
                                a=0x98+place;
                                b=a>>4;								//shift the data to D4-D7
                                c=(0x98+place)&0x0F;
                                LCD1602_WRITE_COMMAND(b);
                                LCD1602_WRITE_COMMAND(c);
				break;
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*SEND CHAR DATA TO LCD 1602*///////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void LCD1602_WRITE_CHAR(unsigned char data)
{
	unsigned char up_bits,lo_bits;

	up_bits=data&0x0F;
	lo_bits=data&0xF0;

   	LCD1602_RS=1;             //choose DR register (data)
   	LCD1602_PORT(lo_bits>>4); //data transfer (shift the data to D4-D7)
   	LCD1602_EN=1;             //E = '1' (E must change from '1' to '0' to enable the lcd 1602)
   	__delay_ms(5);
   	LCD1602_EN=0;             //E = '0'
   	LCD1602_PORT(up_bits);    //data transfer
   	LCD1602_EN=1;             //E = '1' (E must change from '1' to '0' to enable the lcd 1602)
   	__delay_ms(5);
   	LCD1602_EN=0;             //E = '0'
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*SEND STRING DATA TO LCD 1602*/////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void LCD1602_WRITE_STRING(unsigned char *data)
{
	int i;
	for(i=0;data[i]!='\0';i++)
	{
		LCD1602_WRITE_CHAR(data[i]);
	}
}
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void LCD_EnableGraphics()
{
	LCD_WriteCommand(0x20);
	__delay_ms(1);
	LCD_WriteCommand(0x24);			// Switch to extended instruction mode.
	__delay_ms(1);
	LCD_WriteCommand(0x26);			// Enable graphics mode.
	__delay_ms(1);
}

void LCD_DisableGraphics()
{
	LCD_WriteCommand(0x20);			// Graphics and extended instruction mode turned off.
	__delay_ms(1);
}

void LCD_ClearGraphics()
{
	// This function performs similar to the LCD_FillScreenGraphics but
	// only zeros are sent into the screen instead of data from an array.
	unsigned char x, y;
	for(y = 0; y < 64; y++)
	{
		if(y < 32)
		{
			LCD_WriteCommand(0x80 | y);
                        LCD_WriteCommand(0x80);
		}
		else
		{
			LCD_WriteCommand(0x80 | (y-32));
                        LCD_WriteCommand(0x88);
		}
		for(x = 0; x < 8; x++)
		{
			LCD_WriteData(0x00);
			LCD_WriteData(0x00);
		}
	}
}
void LCD_WriteByte(unsigned char command)
{
    LCD1602_EN = 1;
	__delay_us(20);
	// Move higher nibble first
	LCD1602_D4 = (command & (1 << 4)) >> 4;
    LCD1602_D5 = (command & (1 << 5)) >> 5;
    LCD1602_D6 = (command & (1 << 6)) >> 6;
    LCD1602_D7 = (command & (1 << 7)) >> 7;
	__delay_us(20);
	LCD1602_EN = 0;

	LCD1602_EN = 1;
	__delay_us(20);
	// Then move the lower nibble
    LCD1602_D4 = (command & (1 << 0)) >> 0;
    LCD1602_D5 = (command & (1 << 1)) >> 1;
    LCD1602_D6 = (command & (1 << 2)) >> 2;
    LCD1602_D7 = (command & (1 << 3)) >> 3;
	__delay_us(20);
    LCD1602_EN = 0;
//10-30-50-100-500-1000 => FOR 4MHZ!!!
//	__delay_us(10);					// Please increase this delay if the screen is not showing things correctly.
}

void LCD_WriteData(unsigned char data) //write data
{
	LCD1602_RS=1;
	LCD_WriteByte(data);
}

void LCD_WriteCommand(unsigned char command) //write command
{
	LCD1602_RS=0;
	LCD_WriteByte(command);
}
void LCD_FillScreenGraphics(const unsigned char* graphic)
{
	unsigned char x, y;
	for(y = 0; y < 64; y++)
	{
		if(y < 32)
		{
			for(x = 0; x < 8; x++)							// Draws top half of the screen.
			{												// In extended instruction mode, vertical and horizontal coordinates must be specified before sending data in.
				LCD_WriteCommand(0x80 | y);					// Vertical coordinate of the screen is specified first. (0-31)
    			LCD_WriteCommand(0x80 | x);					// Then horizontal coordinate of the screen is specified. (0-8)
				LCD_WriteData(graphic[2*x + 16*y]);			// Data to the upper byte is sent to the coordinate.
				LCD_WriteData(graphic[2*x+1 + 16*y]);		// Data to the lower byte is sent to the coordinate.
			}
		}
		else
		{
			for(x = 0; x < 8; x++)							// Draws bottom half of the screen.
			{												// Actions performed as same as the upper half screen.
				LCD_WriteCommand(0x80 | (y-32));			// Vertical coordinate must be scaled back to 0-31 as it is dealing with another half of the screen.
    			LCD_WriteCommand(0x88 | x);
				LCD_WriteData(graphic[2*x + 16*y]);
				LCD_WriteData(graphic[2*x+1 + 16*y]);
			}
		}

	}
}
///////////////////*****************************
void LCD_GraphicsDisplayString(unsigned char line, char* str)
{
	// Output text to the LCD in graphics mode using a 5x7 font
	// Each char occupies 6 cols, 8 lines, including of space to next char
	unsigned char row;
	unsigned char colInd;
	unsigned char shouldContinue = 1;
	unsigned char count = 0;

	while(*str && shouldContinue)
	{
		unsigned char letterA = *str++;
		if (letterA == 0)
		{
			letterA = 32;
			shouldContinue = 0;
		}

		// if string length is odd, last letter does not come in pair, append space
		unsigned char letterB = *str++;
		if (letterB == 0)
		{
			letterB = 32; // odd number of characters in a string, replace NULL with space
			shouldContinue = 0;
		}

		unsigned char indA = letterA < 0x52 ? letterA - 0x20 : letterA - 0x52;
		unsigned char indB = letterB < 0x52 ? letterB - 0x20 : letterB - 0x52;
		unsigned char colListA[5];
		unsigned char colListB[5];

	    if(letterA < 0x52){
			colListA[4] = Alpha1[(indA*5)];
			colListA[3] = Alpha1[(indA*5)+1];
			colListA[2] = Alpha1[(indA*5)+2];
			colListA[1] = Alpha1[(indA*5)+3];
			colListA[0] = Alpha1[(indA*5)+4];
		}
		else
		{
			colListA[4] = Alpha2[(indA*5)];
			colListA[3] = Alpha2[(indA*5)+1];
			colListA[2] = Alpha2[(indA*5)+2];
			colListA[1] = Alpha2[(indA*5)+3];
			colListA[0] = Alpha2[(indA*5)+4];
		}

	    if(letterB < 0x52){
			colListB[4] = Alpha1[(indB*5)];
			colListB[3] = Alpha1[(indB*5)+1];
			colListB[2] = Alpha1[(indB*5)+2];
			colListB[1] = Alpha1[(indB*5)+3];
			colListB[0] = Alpha1[(indB*5)+4];
		}
		else
		{
			colListB[4] = Alpha2[(indB*5)];
			colListB[3] = Alpha2[(indB*5)+1];
			colListB[2] = Alpha2[(indB*5)+2];
			colListB[1] = Alpha2[(indB*5)+3];
			colListB[0] = Alpha2[(indB*5)+4];
		}

		for (row=0;row<8;row++)
		{
			if (line < 4)	// first half
			{
				LCD_WriteCommand(0x80 | (line * 8 + row));
				LCD_WriteCommand(0x80 | count);
			}
			else
			{
				LCD_WriteCommand(0x80 | ( (line-4) * 8 + row));
				LCD_WriteCommand(0x88 | count);
			}

			unsigned char dataA = 0x00;
			for (colInd=0;colInd<5;colInd++)
			{
				if (colListA[colInd] & (1 << row))
				{
					dataA = dataA | (1 << (colInd+3));
				}
			}

			unsigned char dataB = 0x00;
			for (colInd=0;colInd<5;colInd++)
			{
				if (colListB[colInd] & (1 << row))
				{
					dataB = dataB | (1 << (colInd+3));
				}
			}

			LCD_WriteData(dataA);
			LCD_WriteData(dataB);
		}

		count++;
	}
}

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*MAIN PROGRAM*/////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void main(void)
{
    unsigned int j, i;

    //INITIAL PIC18F4620
    INTCON=0x00;
    //PLLEN=1;   // 4MHZ*4 (PLL= *4) =>16MHZ
    //page 32
    OSCCON= 0b11100010;
     //////////////////////////////////
    TRISB=0x00;
    PORTB=0x00;

            RB7=1;

     LCD_DATA_POUT;
     LCD_Control_OUT;

	 PORTD=0x00;
	 PORTE=0x00;

//  	 LCD1602_INITIAL();

     ADCON1=0X0f; 				//MAKE ALL PORTS AS DIGITAL!!!

	LCD1602_CLEAR();
     while(1)
     {
       LCD1602_INITIAL();
       for(j=0;j<1;j++)
         {
		LCD1602_CLEAR();
                for(i=0;i<20;i++)        //200ms
                {
   	 	__delay_ms(10);
                }
		LCD1602_SET_CURSOR(1,0);
                LCD1602_WRITE_STRING("DUVSH + TUSH");
                for(i=0;i<20;i++)        //200ms
                {
   	 	__delay_ms(10);
                }
                LCD1602_SET_CURSOR(2,0);
                LCD1602_WRITE_STRING("123456789102345");
                for(i=0;i<20;i++)        //200ms
                {
   	 	__delay_ms(10);
                }
                LCD1602_SET_CURSOR(3,0);
                LCD1602_WRITE_STRING("I LOVE YOU");
                for(i=0;i<20;i++)        //200ms
                {
   	 	__delay_ms(10);
                }
                LCD1602_SET_CURSOR(4,0);
                LCD1602_WRITE_STRING("123456789102345");
                for(i=0;i<300;i++)        //3000ms
                {
   	 	__delay_ms(10);
                }
         }
         LCD1602_CLEAR();
         RB7=0;
         ///
         LCD_EnableGraphics();
         //LCD_ClearGraphics();
         for(j=0;j<1;j++)
         {
            {
            for(i=0;i<20;i++)        //200ms
            {
            	__delay_ms(10);
            }
           LCD_FillScreenGraphics(logo1);
            for(i=0;i<300;i++)        //3000ms
            {
                __delay_ms(10);
            }
            LCD_FillScreenGraphics(logo2);
            for(i=0;i<300;i++)        //3000ms
            {
                __delay_ms(10);
            }
            LCD_ClearGraphics();
           }
         }
         //////////////////
         RB7=1;
         LCD_GraphicsDisplayString(0, "   MAIN MENU    ");
         LCD_GraphicsDisplayString(1, "OPTIONS                      ");
         LCD_GraphicsDisplayString(2, "SETTING                      ");
         LCD_GraphicsDisplayString(3, "123456789<>:!()+");
         LCD_GraphicsDisplayString(4, "ABCDEFGHIJKLMNOP");
         LCD_GraphicsDisplayString(5, "ABCDEFGHIJKLMNOP");
         LCD_GraphicsDisplayString(6, "ABCDEFGHIJKLMNOP");
         LCD_GraphicsDisplayString(7, "ABCDEFGHIJKLMNOP");
            for(i=0;i<300;i++)        //3000ms
            {
                __delay_ms(10);
            }
     }
      LCD_ClearGraphics();
      LCD_DisableGraphics();
}


