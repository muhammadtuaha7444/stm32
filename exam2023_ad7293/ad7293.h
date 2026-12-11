// Exam 2023 Q2-Q8: AD7293 calculations (12-bit ADC, Vref = 1.25 V)
unsigned short adc_sum10(unsigned short w[10]);     // Q2
unsigned short volts_x10(unsigned short sum);       // Q3: 10 x average voltage (0.1 V)
unsigned short millivolts(unsigned short sum);      // Q3: average voltage in mV
short temperature(short w);                         // Q4: degrees C
unsigned short dac_register(unsigned short s);      // Q5: value for register 0x30
void check_isense3_low(unsigned short reg15, void (*action1)(void), void (*action2)(void)); // Q8
