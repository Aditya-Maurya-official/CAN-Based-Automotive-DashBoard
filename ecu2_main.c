#include "ecu2_sensor.h"
#include "adc.h"
#include "can.h"
#include "msg_id.h"
#include "ssd.h"
#define _XTAL_FREQ 8000000

static unsigned char ssd[MAX_SSD_CNT];
static unsigned char digit[] = {ZERO, ONE, TWO, THREE, FOUR, FIVE, SIX, SEVEN, EIGHT, NINE};

uint16_t rpm;
int delay=0;
int main()
{
    //call the functions
    init_adc();
    init_digital_keypad();
    init_ssd_control();
    init_led();
    init_can();

    uint16_t msg_id;
    uint8_t data[4],len;
    uint8_t led_ind[1];
	while(1)
	{
		get_rpm();
//		ssd[0] = digit[(rpm/1000)];
//      ssd[1] = digit[(rpm/100)%10];
//		ssd[2] = digit[(rpm/10)%10];
//		ssd[3] = digit[(rpm%10)];
        
        ssd[0] = (rpm/1000)+'0';
        ssd[1] = (rpm/100)%10+'0';
		ssd[2] = (rpm/10)%10 +'0';
		ssd[3] = (rpm%10) + '0';
        
        led_ind[0]=process_indicator() +'0';

        can_transmit(RPM_MSG_ID,ssd,4);//speed msg
        __delay_ms(80);
//        can_receive(&msg_id,data,&len);
//        display(data);
        
//        uint16_t msg_id1;
//        uint8_t data1[1],len1;
        can_transmit(INDICATOR_MSG_ID,led_ind,1);//speed msg
        __delay_ms(80);
        //can_receive(&msg_id1,data,&len);
        
//        if(data1[0]==e_ind_left)
//		{   
//            if(delay<50)
//            LEFT_IND_ON();
//            else if(delay<100)
//            LEFT_IND_OFF(); 
//            delay++;
//        }
//		else if(data1[0]==e_ind_off)
//		{RIGHT_IND_OFF();
//		LEFT_IND_OFF();
//        delay=0;}
//		else if(data1[0]==e_ind_right)
//		{   
//            if(delay<50)
//            RIGHT_IND_ON();
//            else if(delay<100)
//            RIGHT_IND_OFF(); 
//            delay++;
//        }
	}
}
