#include "adc.h"
#include "can.h"
#include "ecu1_sensor.h"
#include "msg_id.h"
#include "matrix_keypad.h"
#include "clcd.h"
#define _XTAL_FREQ 8000000

char spd[3];//to store speed
char gear[9][3]={"ON", "GN" ,"G1", "G2", "G3", "G4", "G5", "GR", "C_"};
unsigned int gear_ind; //gear index
int main()
{
    //Call the functions
    init_adc(); //initialise adc
    //init_clcd();    //initialise clcd
    init_matrix_keypad();   //initialise matrix keypad
    init_can();         //initialise can
    uint16_t msg_id;
    uint8_t data[3],len;
    
        while(1)
        {   
            get_gear_pos();
            get_speed();  
            can_transmit(SPEED_MSG_ID,spd,2);//speed msg
            __delay_ms(80);
            can_transmit(GEAR_MSG_ID,gear[gear_ind],2);//gear msg
            __delay_ms(80);
//            clcd_print("Speed", LINE1(1)); 
//            clcd_print(spd,LINE2(1));
//            can_receive(&msg_id,data,&len);
//            data[2]='\0';
//            clcd_print("RX", LINE1(10));
//            clcd_print(data,LINE2(10));         
//            __delay_ms(1000);
//            CLEAR_DISP_SCREEN; 
//            clcd_print("Gear", LINE1(1));
//            clcd_print(gear[gear_ind], LINE2(1)); 
//            can_receive(&msg_id,data,&len);
//            data[2]='\0';
//            clcd_print("RX", LINE1(10));
//            clcd_print(data,LINE2(10));
//            __delay_ms(1000);
//            CLEAR_DISP_SCREEN;
        }
}
