//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*USFULL LIBRARIES*/////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#include <xc.h>
//#include "CODE MPLABX/PICTURE.h"
//#include "CODE MPLABX/PICTURE2.h"
//#include "CODE MPLABX/PICTURE3.h"
#include "CODE MPLABX/PICTURE4.h"
#include "CODE MPLABX/24064fonts.h"
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
///////////////////////////////*DEFINED THE PINS OF LCD*//////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
#define LCM_CD RE0  // 0 - data, 1 - command
#define LCM_WR RE1
#define LCM_RD RE2

#define DataBus PORTD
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
void LcmInit( void );
void WriteCommand( unsigned char dat1,unsigned char  dat2,unsigned char  command, unsigned char  parameters_num );
void CheckBusy_S0S1();
void CheckBusy_S3();
void WriteData( unsigned char DataByte );
void Display_Str(unsigned char x,unsigned char y,unsigned char *ascll);
void Locatexy(unsigned char xa,unsigned char ya,unsigned char mode);
void LcmClear( void );
void DisplayBMP(unsigned char x,unsigned char y,unsigned char W,unsigned char H,  unsigned char *code_puts );
void Display_16_16(unsigned char x,unsigned char y,unsigned char *Chinese_character,unsigned char character);
void DisplayDots( unsigned char DotByte,unsigned char DotByte1 );
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////////////////////////
//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
void LcmInit( void )
{
        RB6=0;
        __delay_ms(50);
        RB6=1;
         __delay_ms(50);
        
	WriteCommand(0,0,0x40,2 );   //Set Text Home Address
	WriteCommand(30,0,0x41,2 );    //Set Text Area Width
	WriteCommand(0,0x08,0x42,2 );   //Set Graphic Home Address
	WriteCommand(30,0,0x43,2 );  	//Set Graphic Area Width
	WriteCommand(0,0,0xa7,0);		//Cursor Pattern Select
	WriteCommand(0,0,0x80,0);		//OR mode
	WriteCommand(0,0,0x9c,0);   	//Text on, graphic on
}
///////////////$$$$$$$$$$$$$$$$$$$$$
void WriteCommand( unsigned char dat1,unsigned char  dat2,unsigned char  command, unsigned char  parameters_num )
{
  if((parameters_num==1)|(parameters_num==2))
  	{CheckBusy_S0S1();
 	 WriteData(dat1);
	}
  if(parameters_num==2)
  	{CheckBusy_S0S1();
 	 WriteData(dat2);
	}

	CheckBusy_S3();
 	LCM_CD = 1;
 	DataBus = command;
 	LCM_WR = 0;
	__delay_ms(1);
 	LCM_WR  = 1;

}
///////////////$$$$$$$$$$$$$$$$$$$$$
void CheckBusy_S0S1()
{unsigned char  b;
	 do
	{DataBus=0xff;
	 LCM_CD=1;
	 LCM_RD=0;
	 b=DataBus;
	  LCM_RD=1;
	 }
	 while(b&0x03!=0x03);

 }
///////////////$$$$$$$$$$$$$$$$$$$$$
void CheckBusy_S3()
{unsigned char  b;
	 do
	{DataBus=0xff;
	 LCM_CD=1;
	 LCM_RD=0;
	 b=DataBus;
	 LCM_RD=1;
	 }
	 while(b&0x08!=0x08);
}
///////////////$$$$$$$$$$$$$$$$$$$$$
void WriteData( unsigned char DataByte )
{
	 LCM_CD = 0;
	 DataBus = DataByte;
	 LCM_WR = 0;
	__delay_ms(1);
	 LCM_WR  = 1;
}
///////////////$$$$$$$$$$$$$$$$$$$$$
void Display_Str(unsigned char x,unsigned char y,unsigned char *ascll)
{
	Locatexy(x,y,0);
	while(*ascll>0)
	{
		WriteCommand(*ascll-0x20,0,0xc0,1 );
		ascll++;
	}
}
///////////////$$$$$$$$$$$$$$$$$$$$$
void Locatexy(unsigned char xa,unsigned char ya,unsigned char mode)
{
    unsigned  int a=0;
	if(mode)				//Graphic mode   x=0-29  y=0-64    START ADDRESS £÷0800
		{
			a=ya*30+xa;
			WriteCommand((unsigned char)a,(unsigned char)(a>>8)+0x08,0x24,2);
		}

	else					//Character mode   x=0-29  y=0-7    START ADDRESS £÷0000
		{
			a=ya*30+xa;
			WriteCommand((unsigned char)(a),(unsigned char)(a>>8),0x24,2);
		}

}
///////////////$$$$$$$$$$$$$$$$$$$$$
void LcmClear( void )
{   unsigned int a;
	Locatexy(0,0,0);
	WriteCommand(0,0,0xb0,0 );
	for(a=0;a<8192;a++)
	{
		WriteData( 0 );
	}
	WriteCommand(0,0,0xb2,0 );
}
///////////////$$$$$$$$$$$$$$$$$$$$$
void DisplayBMP(unsigned char x,unsigned char y,unsigned char W,unsigned char H,  unsigned char *code_puts )
{  	unsigned char k,j;
	Locatexy(x,y,1);

	for(j=0;j<H;j++)
		{	WriteCommand(0,0,0xb0,0 );
		 	for(k=0;k<W/8;k++)
			{
				WriteData(*code_puts++);

			}
		WriteCommand(0,0,0xb2,0 );
			y+=1;
			Locatexy(x,y,1);
		}
}
///////////////$$$$$$$$$$$$$$$$$$$$$
void Display_16_16(unsigned char x,unsigned char y,unsigned char *Chinese_character,unsigned char character)
{	unsigned char k,j;
        unsigned int num=0;

 	num=character*0x20;
	Locatexy(x,y,1);
	for(j=0;j<16;j++)
		{ for(k=0;k<2;k++)
			{
				WriteCommand(*(Chinese_character+num),0,0xc0,1 );
				num++;
			}
			y+=1;
			Locatexy(x,y,1);
		}

}
///////////////$$$$$$$$$$$$$$$$$$$$$
void DisplayDots( unsigned char DotByte,unsigned char DotByte1 )
{ 	unsigned char k,j;
	Locatexy(0,0,1);
 	WriteCommand(0,0,0xb0,0 );
	 for(j=0;j<32;j++)
	 {
	  for(k=0;k<30;k++)   
		{
			WriteData(DotByte);

		}
	  for(k=0;k<30;k++)
		{
			WriteData(DotByte1);

		}
  	}
  	WriteCommand(0,0,0xb2,0 );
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

         ADCON1=0X0f; 				//MAKE ALL PORTS AS DIGITAL!!!

         LcmInit( );
         
     while(1)
     {
         LcmClear();
         DisplayBMP(0,0,240,64,BMP3);
                     for(i=0;i<100;i++)        //1000ms
            {
               __delay_ms(10);
           }
            /////////////
            LcmClear();
            Display_Str(0,0,"EAST RISING TOUCH TEST PROGRAM");//8 lines 30 chars!!!
            Display_Str(0,1,"EAST RISING TOUCH TEST PROGRAM");
            Display_Str(0,2,"EAST RISING TOUCH TEST PROGRAM");
            Display_Str(0,3,"EAST RISING TOUCH TEST PROGRAM");
            Display_Str(0,4,"EAST RISING TOUCH TEST PROGRAM");
            Display_Str(0,5,"EAST RISING TOUCH TEST PROGRAM");
            Display_Str(0,6,"EAST RISING TOUCH TEST PROGRAM");
            Display_Str(0,7,"EAST RISING TOUCH TEST PROGRAM");
            for(i=0;i<100;i++)        //3000ms
            {
               __delay_ms(10);
           }
            /////////////
         LcmClear();
         // ( X=>PLACE IN LINE ,Y=>LINE,    ,CHARACTER=>NO. OF CHARACTER FROM ARR )
         //PLACE IN LINE ( X ) => 0 / 2 / 4 / 6 / 8 / 10 / 12 / 14 / 16 / 18 / 20 / 22 / 24 / 26 / 28 =15 PLACES
         //LINE ( Y ) => 0 / 5 / 10 / 15 / 20 / 25 / 30 / 35 / 40 / 45 / 50 =11 LINES
          //CHARACTER  (BY USER)=>WHAT EVER YOU WANT!!! 
          Display_16_16(0,0,Chinese_character,0);
	 Display_16_16(2,0,Chinese_character,1);
         Display_16_16(4,0,Chinese_character,2);
	 Display_16_16(6,0,Chinese_character,3);
	 Display_16_16(8,0,Chinese_character,4);
	 Display_16_16(10,0,Chinese_character,5);
	 Display_16_16(12,0,Chinese_character,6);
	 Display_16_16(14,0,Chinese_character,7);
	 Display_16_16(16,0,Chinese_character,8);
	 Display_16_16(18,0,Chinese_character,9);

            for(i=0;i<100;i++)        //1000ms
            {
               __delay_ms(10);
           }

         for(j=0;j<10;j++)
         {
             Display_16_16(14,25,Chinese_character,j);
            for(i=0;i<100;i++)        //1000ms
            {
               __delay_ms(10);
           }
         }

                     /////////////
         LcmClear();
 DisplayDots(0x55,0xaa);
            for(i=0;i<100;i++)        //3000ms
            {
               __delay_ms(10);
           }
  DisplayDots(0xaa,0x55);
            for(i=0;i<100;i++)        //3000ms
            {
               __delay_ms(10);
           }

 DisplayDots(0x55,0x55);
            for(i=0;i<100;i++)        //3000ms
            {
               __delay_ms(10);
           }
  DisplayDots(0xaa,0xaa);
            for(i=0;i<100;i++)        //3000ms
            {
               __delay_ms(10);
           }

  DisplayDots(0xff,0x00);
            for(i=0;i<100;i++)        //3000ms
            {
               __delay_ms(10);
           }
  DisplayDots(0x00,0xff);
              for(i=0;i<100;i++)        //3000ms
            {
               __delay_ms(10);
           }
     }
}


