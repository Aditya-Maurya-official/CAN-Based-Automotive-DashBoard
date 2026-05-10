#include "ecu3_sensor.h"
#include "can.h"
#include "msg_id.h"
#include "clcd.h"
#include "timer.h"

#define _XTAL_FREQ 8000000

uint8_t toggle = '0', blink = '0';
uint16_t led_status = 0;
uint8_t indicator[3][3]={" ","<-","->"};
void init_led()
{
    TRISB=TRISB & 0x3C;
    LEFT_IND_OFF();
    RIGHT_IND_OFF();
}
int main()
{
    // Enable Interrupts
    PEIE = 1;
    GIE = 1;
    
    //call the functions
    init_timer();
    init_led();
    init_can();
    init_clcd();
    uint16_t msg_id;
    uint8_t data[5],len;
	while(1)
	{
        can_receive(&msg_id,data,&len);
        clcd_print("Spd", LINE1(0));
        clcd_print("GR", LINE1(4));
        clcd_print("RPM", LINE1(7));
        clcd_print("IND", LINE1(11));
        process(msg_id,data,len);
        indicator_light();
	}
}

void process(uint16_t msg_id, uint8_t *data, uint8_t len)
{
    if(msg_id==SPEED_MSG_ID)
    { 
        data[2]='\0';
        clcd_print(data,LINE2(0));          
    }
    else if(msg_id==GEAR_MSG_ID)
    {   
        data[2]='\0';
        clcd_print(data,LINE2(4));
    }   
    else if(msg_id==RPM_MSG_ID)
    {   
        data[4]='\0';
        clcd_print(data,LINE2(7));
    }        
    else if(msg_id==INDICATOR_MSG_ID) 
    {   
        if(data[0]==e_ind_off )
        {
            clcd_print(indicator[e_ind_off],LINE2(12));
            led_status=0;blink='0';
        }
        else if(data[0]==e_ind_left )
        {
            clcd_print(indicator[e_ind_left],LINE2(12));                
            led_status=1;blink='1';
        }
        else if(data[0]==e_ind_right )
        {
            clcd_print(indicator[e_ind_right],LINE2(12));
            led_status=2;blink='1';
        }  
    }
}

void indicator_light(void)
{
    if(led_status == 0 || toggle == '0')
        PORTB = 0X00;
    else if(led_status == 1 && toggle == '1')
        PORTB = 0X03;
    else if(led_status == 2 && toggle == '1')
        PORTB = 0XC0;

}