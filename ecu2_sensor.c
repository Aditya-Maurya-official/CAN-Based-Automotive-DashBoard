#include "ecu2_sensor.h"
#include "adc.h"
#include "can.h"
#include "msg_id.h"
extern uint16_t rpm;
uint16_t get_rpm()
{   
    uint16_t count;  //speed = 0-99 range
    count = read_adc(CHANNEL4);
    rpm=((unsigned long)count * 6000)/ 1023;    //(6000/5)   
}
IndicatorStatus process_indicator()
{
    //Implement the indicator function
    char key=read_digital_keypad(STATE_CHANGE);

    if(key==SWITCH1)
    return e_ind_left;
    else if(key==SWITCH2)
    return e_ind_off;
    else if(key==SWITCH3)
    return e_ind_right;
}
void init_led()
{
    TRISB=TRISB & 0x3C;
    LEFT_IND_OFF();
    RIGHT_IND_OFF();
}