/*
 * File:   main.c
 * Author: adhis
 *
 * Created on December 2, 2026, 8:04 AM
 */



#include "main.h"

void init_config()
{
    init_timer2();
    init_clcd();
    init_matrix_keypad();

    GIE = 1;
    PEIE = 1;
    TRISC1 = 0; //BUZZER
    TRISC2 = 0; //fan
    power_up();

    
}
void main(void) {
    init_config();
    unsigned char key;
    unsigned char mirc,gril,convec,strt;
    unsigned char control_flag = MENU_SCREEN,reset_flag = RESET_NOTHING;
    
    while(1)
    {
        key = read_matrix_keypad(STATE);
        if (control_flag == MENU_SCREEN && key != ALL_RELEASED)
        {
            if(key == 1)
            {
                control_flag = MICRO;
                clear_screen();
                clcd_print("Power = 900W", LINE2(2));
                __delay_ms(1000);
                clear_screen();
                reset_flag = RESET_MICRO;

            }

             else if(key == 2)
            {
                control_flag = GRILL;
                clear_screen();
                reset_flag = RESET_GRILL;
            }
            else if(key == 3)
            {
                control_flag = CONVECTION;
                clear_screen();
                reset_flag = RESET_CONVEC;
            }
            else if(key == 4)
            {
                control_flag = START;
                clear_screen();
                reset_flag = RESET_START;
            }
        }

        switch (control_flag)
        {
            case MENU_SCREEN:
            menu_screen();
            break;
            case MICRO:
                mirc = micro(key,reset_flag);
                if(mirc == RETURN_BACK)
                {
                    control_flag = MENU_SCREEN;
                    clear_screen();
                }
            break;
            case GRILL:
                gril = grill(key, reset_flag);
                
                if(gril == RETURN_BACK)
                {
                    control_flag = MENU_SCREEN;
                    clear_screen();
                }
                break;
            case CONVECTION:
                convec = convection(key, reset_flag);
            
                if(convec == RETURN_BACK)
                {
                    control_flag = MENU_SCREEN;
                    clear_screen();
                }
                break;
            case START:
            strt = start(key, reset_flag);
            
            if(strt == RETURN_BACK)
            {
                control_flag = MENU_SCREEN;
                clear_screen();
            }
            break;
                
        }  
        reset_flag = RESET_NOTHING; 
        
    }
    return;
}
