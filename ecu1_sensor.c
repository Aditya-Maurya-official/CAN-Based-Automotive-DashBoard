
#include "ecu1_sensor.h"
#include "adc.h"
#include "can.h"
#include "msg_id.h"
#include"clcd.h"
#include"matrix_keypad.h"

extern char gear[9][3];
extern char spd[3];
extern unsigned int gear_ind;//gear index
uint16_t get_speed()    //  Vin?=512?×5/1023=2.5V
{   
    // Implement the speed function
    unsigned int count,speed;  //speed = 0-99 range
    count = read_adc(CHANNEL4);
//    unsigned short int volt=0.004882 *count;         
      
    if(gear_ind==0 || gear_ind==1)
    speed=0;
    else if(gear_ind==2)//G1
    speed=(count * 20)/ 1023;   //4*volt    (20/5)
    else if(gear_ind==3)//G2
    speed=(count * 40)/ 1023;   // 8*volt  (40/5)
    else if(gear_ind==4)//G3
    speed=(count * 60)/ 1023;   //) 12*volt  (60/5)
    else if(gear_ind==5)//G4
    speed=((unsigned long)count * 80)/ 1023;   // 16*volt  (80/5)
    else if(gear_ind==6)//G5
    speed=((unsigned long)count * 99)/ 1023;    // 19.8*volt   (99/5)
    itoa(spd,speed);//changing value to ascii
}

unsigned char get_gear_pos()
{
    // Implement the gear function
    unsigned char key;

	key = read_switches(STATE_CHANGE);
    if(key>0)
    {
        if(key==MK_SW1)
        {if(gear_ind<8)
        gear_ind++;}     //check the limit
        else if(key==MK_SW2)
        {if(gear_ind>0)
        gear_ind--;   }  //check limit
        else if(key==MK_SW3)
        gear_ind=8;
    }
}

void itoa(char spd[3],unsigned short int speed)
{
    spd[0]=(speed/10)+'0';
    spd[1]=(speed%10)+'0';
    spd[2]='\0';    
}