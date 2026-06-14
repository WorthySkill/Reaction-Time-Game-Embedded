// ----------------------------------------------------------------------------
// Project: Reaction Time Game (Final 4MHz Version)
// MCU: PIC16F877A @ 4.000000 MHz
// ----------------------------------------------------------------------------

// --- LCD Pinout Configuration (RC2-RC7) ---
sbit LCD_RS at RC2_bit;
sbit LCD_EN at RC3_bit;
sbit LCD_D4 at RC4_bit;
sbit LCD_D5 at RC5_bit;
sbit LCD_D6 at RC6_bit;
sbit LCD_D7 at RC7_bit;

sbit LCD_RS_Direction at TRISC2_bit;
sbit LCD_EN_Direction at TRISC3_bit;
sbit LCD_D4_Direction at TRISC4_bit;
sbit LCD_D5_Direction at TRISC5_bit;
sbit LCD_D6_Direction at TRISC6_bit;
sbit LCD_D7_Direction at TRISC7_bit;

// --- Hardware Connections ---
sbit LED_RED   at RB1_bit;  // Waiting LED (Red)
sbit LED_GREEN at RB0_bit;  // Go LED (Green)
sbit BTN_P1    at RD0_bit;  // Player 1 Button
sbit BTN_P2    at RD1_bit;  // Player 2 Button
sbit BTN_START at RD7_bit;  // Start/Reset Button

// --- Global Variables ---
// 'volatile' ensures the compiler checks this variable constantly
volatile unsigned int ms_counter = 0;

unsigned int high_score = 9999;
unsigned int rand_seed = 0;
char txt[10];

// --- Interrupt Service Routine (ISR) ---
// Fires exactly every 1 millisecond
void interrupt() {
    if (PIR1.TMR1IF) {
        // RESET TIMER1 FOR 4 MHz (1ms overflow)
        // Calculation: 65536 - 1000 = 64536 = 0xFC18
        TMR1H = 0xFC;
        TMR1L = 0x18;

        ms_counter++;    // Increment millisecond counter
        PIR1.TMR1IF = 0; // Clear the interrupt flag
    }
}

void main() {
    // --- 1. System Initialization ---
    ADCON1 = 0x07; // Configure all pins as Digital (Turn off ADC on PORTA/E)
    TRISE=0X00;
    // Set Port Directions
    TRISC = 0x00;  // LCD Port as Output
    TRISB = 0x00;  // LEDs Port as Output
    TRISD = 0xFF;  // Buttons Port as Input

    // Initial States
    PORTB = 0x00;  // All LEDs OFF

    // --- 2. Timer1 Setup (1ms Interrupt @ 4MHz) ---
    // T1CON: Prescaler 1:1, Internal Clock (Fosc/4), Timer OFF initially
    T1CON = 0x00;

    // Load initial values
    TMR1H = 0xFC;
    TMR1L = 0x18;

    // Enable Interrupts
    INTCON.GIE = 1;  // Global Interrupt Enable
    INTCON.PEIE = 1; // Peripheral Interrupt Enable
    PIE1.TMR1IE = 1; // Timer1 Interrupt Enable

    // --- 3. LCD Setup ---
    Delay_ms(20);
    Lcd_Init();
    Lcd_Cmd(_LCD_CLEAR);
    Delay_ms(10);
    Lcd_Cmd(_LCD_CURSOR_OFF);

    // Intro Screen
    Lcd_Out(1, 1, "Reaction Game");
    Lcd_Out(2, 1, "P1 vs P2");
    Delay_ms(2000);

    // --- 4. Main Game Loop ---
    while(1) {
        // --- STEP A: Waiting for Start ---
        T1CON.TMR1ON = 0; // Stop Timer
        LED_GREEN = 0;
        LED_RED = 0;      // Both LEDs OFF

        Lcd_Cmd(_LCD_CLEAR);
        Delay_ms(10);
        Lcd_Out(1, 1, "Press START(RD7)");

        // Show High Score on line 2
        if(high_score < 9999) {
             Lcd_Out(2, 1, "Best: ");
             WordToStr(high_score, txt);
             Ltrim(txt);
             Lcd_Out(2, 7, txt);
             Lcd_Out_Cp("ms");
        }

        // Wait here until RD7 is Pressed
        // We increment rand_seed to ensure the delay is different every time
        while (BTN_START == 0) {
            rand_seed++;
            Delay_ms(10);
        }

        // Wait here until RD7 is Released (Debounce)
        Delay_ms(50);
        while (BTN_START == 1);
        Delay_ms(50);

        // --- STEP B: Random Wait (Red LED ON) ---
        Lcd_Cmd(_LCD_CLEAR);
        Delay_ms(10);
        Lcd_Out(1, 1, "Get Ready...");
        LED_RED = 1;  // Waiting Signal ON

        // Create a random delay between approx 2 and 6 seconds
        srand(rand_seed);
        {
            unsigned int i;
            unsigned int wait_loops = 40 + (rand() % 80);

            for(i=0; i<wait_loops ; i++) {
                Delay_ms(50); // Small delay chunks to check for cheating

                // Cheat Detection: Did anyone press BEFORE green light?
                if (BTN_P1 == 1) {
                    Lcd_Cmd(_LCD_CLEAR);
                    Delay_ms(10);
                    Lcd_Out(1, 1, "P1 False Start!");
                        for (i = 0; i < 6; i++) {      // 6 * 500ms = 3s
                          LED_RED = 1;
                          Delay_ms(250);
                          LED_RED = 0;
                          Delay_ms(250);
                       }
                    goto reset_game; // Jump back to start
                }
                if (BTN_P2 == 1) {
                    Lcd_Cmd(_LCD_CLEAR);
                    Delay_ms(10);
                    Lcd_Out(1, 1, "P2 False Start!");
                        for (i = 0; i < 6; i++) {      // 6 * 500ms = 3s
                             LED_RED = 1;
                             Delay_ms(250);
                             LED_RED = 0;
                             Delay_ms(250);
                            }
                    goto reset_game; // Jump back to start
                }
            }
        }

        // --- STEP C: GO! (Green LED ON) ---
        LED_RED = 0;

        Lcd_Cmd(_LCD_CLEAR);
        Lcd_Out(1, 1, "GO !!!!!");
        Delay_ms(10);
        LED_GREEN = 1;    // GO Signal ON!

        // Reset and Start Timer
        ms_counter = 0;
        TMR1H = 0xFC;     // Load 4MHz specific values
        TMR1L = 0x18;
        PIR1.TMR1IF = 0;
        T1CON.TMR1ON = 1; // Timer ON - Counting starts now!


        // --- STEP D: Wait for Player Response ---
        // Loop until someone presses a button OR time runs out (5 sec)
        {
            unsigned short winner = 0; // 0=None, 1=P1, 2=P2, 3=Timeout

            while(winner == 0) {
                if (BTN_P1 == 1) winner = 1; // P1 Pressed
                if (BTN_P2 == 1) winner = 2; // P2 Pressed

                // Timeout check (5000 ms)
                if (ms_counter > 5000) winner = 3;
            }

            // Stop everything immediately
            T1CON.TMR1ON = 0; // Stop Timer
            LED_GREEN = 0;    // Turn off Green LED
            // --- STEP E: Display Results ---
            Lcd_Cmd(_LCD_CLEAR);
            Delay_ms(10);

            if (winner == 3) {
    unsigned int i;
    Lcd_Cmd(_LCD_CLEAR);
    Delay_ms(30);                  // small pause so LCD is ready
    Lcd_Out(1, 1, "Too Slow!");
    for (i = 0; i < 6; i++) {      // 6 * 500ms = 3s
        LED_RED = 1;
        Delay_ms(250);
        LED_RED = 0;
        Delay_ms(250);
    }

    goto reset_game;
}


            else {
            unsigned int i;
                // Show who won on Line 1
                if (winner == 1) Lcd_Out(1, 1, "P1 Wins!");
                if (winner == 2) Lcd_Out(1, 1, "P2 Wins!");
                // Show Time on Line 2
                WordToStr(ms_counter, txt);
                Ltrim(txt);
                Lcd_Out(2, 1, "Time:");
                Lcd_Out(2, 7, txt);
                Lcd_Out_Cp("ms");
                for (i = 0; i < 3; i++) {      // 3 * 500ms = 1.5s
                            LED_GREEN = 1;
                            Delay_ms(250);
                            LED_GREEN = 0;
                            Delay_ms(250);
                         }
                // Check for New High Score
                if (ms_counter < high_score) {
                    high_score = ms_counter;
                    Delay_ms(2000);
                    Lcd_Cmd(_LCD_CLEAR);
                    Delay_ms(10);
                    Lcd_Out(1, 1, "NEW HIGH SCORE!");
                    Lcd_Out(2, 1, txt);
                    Lcd_Out_Cp("ms");
                    for (i = 0; i < 10; i++) {      // 10 * 260ms = 2.6s
                            LED_GREEN = 1;
                            Delay_ms(50);
                            LED_RED = 1;
                            Delay_ms(80);
                            LED_GREEN = 0;
                            Delay_ms(80);
                            LED_RED = 0;
                            Delay_ms(50);
                         }
                }
            }
        }

        Delay_ms(1000); // Show results for 1 seconds before restarting
        reset_game:
        continue;
    }
}
