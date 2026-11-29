### ***MIDI Keyboard***

This is my MIDI Keyboard, as per the guide from Halflife! I gave myself a challenge, for each Hack Club hardware design I make, I'll try to incorporate the Undertale hearts somehow on my projects! (Maybe only for Halflife actually..)
I ran into huge problems routing for this project, but I really learned a lot more than I thought I would from it. Hopefully things work out. Basically what it is is a piano! With some different features utilizing the different parts for this design. I tried to make the touch pads look like a piano but I couldn't get it perfect so I just gave up and went with a really simple layout of 7 rectangular touchpads. But hey, they have undertale soul silkscreens above them!

Here's a picture of the schematic:
---
<img width="1919" height="1023" alt="Screenshot 2026-10-27 004212" src="https://github.com/user-attachments/assets/3cd9a0cb-3fc4-47af-88f0-c4e21dd9eea7" />
---

### **Here's what each part does!**

1. Waveshare ESP32-S3 Zero (Microcontroller)
   - This is just the microcontroller of the board, it processes the inputs and runs custom code.
   - Calculates active notes, updates the LED color states, and streams MIDI data over USB-C straight to my computer!
2. Kalih Choc Low-Profile Switches x3
   - These are the tactile mechanical keys for the MIDI!!
   - Toggle buttons for the 3 different types of instrument sounds. The three sounds are chiptune, clavinet, and harpsichord. Pressing one toggles its active state and updates the current instrument mode which lights up the LEDs based on whichever one is active
   - Pressing it again turns it off
3. SK6812MINI-E Addressable RGB LEDs x3
   - These are small smart lights, I'm going to solder these to the back of the PCB and they'll shine up through my board's custom cutout holes to provide glowing under the keys!
   - They illuminate in specific colors, red for chiptune, yellow for clavinet, and green for harpsichord whenever the instrument they're each assigned to is toggled on
4. EC11 Rotary Encoder
   - This is a dial knob that can also be pushed down like a button
   - it decreases of increases the transposeOffset value shifting the notes up or down by sharps and flats
5. Bourns Slide Potentiometer
   - This is a sliding fader knob, it connects to an analog pin to continuously measure its exact physical position making it perfect for smooth volume fades, which is exactly what it does! ..ish
   - It reads analog voltage value via the ESP32 - S3's ADC pin and maps the physical slider position into different musical scale modes
6. Custom 7-Pad Capacitive Touch Keys
   - This is my custom Undertale soul-heart touch interface. These copper touch pads register the electrical capacitance of my fingertips when I touch them, giving me extra touch-sensitive keys.
   - They are the musical keys, one scale on the piano (A-G), starting at C!

### **MIDI Keyboard Project Bill of Materials (BOM)**

| Part / Description | Qty | Unit Price | Total Price | Vendor | Link |
| --- | --- | --- | --- | --- | --- |
|**Custom MIDI Keypad PCB** (Microcontroller) | 1 | $4.10 | $4.10 | JLCPCB | https://cart.jlcpcb.com/quote?stencilLayer=2&stencilWidth=100&stencilLength=100&stencilCounts=5&plateType=1&spm=Jlcpcb.Homepage.1010
| **Waveshare ESP32 - S3 Zero** | 1 | $0.00 | $0.00 | Amazon | https://www.amazon.com/Waveshare-Development-ESP32-S3FH4R2-Multi-Function-3PCS/dp/B0CR2RH7PS/ref=sr_1_1?crid=3LI6FFEUW4YWQ&dib=eyJ2IjoiMSJ9.q0cyLMNeRW4FjU0KP3-Z6YVmvmC88jftc5k0JyOYcJdOqHGADN5KCTpQq3BmI8vQbn9cCZAPx0ErXP0dWvxO_0aS_ipNLK3whrAMckd8HD3G8_V7-9AlruT-uoLFz5WP2WgsNiOFWNIiOPTDNEGm67eVtyqyVa94YLe_Gap_7ocT2tdfXJjIEen1qT2GMRfs2befgYzoY3j4yaHNAJdS1k-ynaOVQryUXYh0WLuwUGM.YCUDIAuvLyQShv_RYxlyO5v4-eigjE8rqvoigKsDDwU&dib_tag=se&keywords=waveshare+esp32+s-3+zero&qid=1795916294&sprefix=waveshare+esp32+s-3+zero%2Caps%2C197&sr=8-1
| **Bourns PTA1543 Slide Potentiometer** | 1 | $1.58 | $1.58 | DigiKey | https://www.digikey.com/en/products/detail/bourns-inc/PTA1543-2015CPB103/3781165
| **SK6812MINI -E Reverse Mount RGB LEDS** | 1 | $2.55 | $2.55 | Aliexpress | https://www.aliexpress.us/item/3256805007401420.html?spm=a2g0o.cart.0.0.3cad38davFLPkm&mp=1&pdp_npi=6%40dis%21USD%21USD+2.55%21USD+2.11%21%21USD+2.11%21%21%21%40210311c217959058092891523e107e%2112000032072424633%21ct%21US%218467023535%21%211%210%21&_gl=1*138pgt7*_gcl_aw*R0NMLjE3OTU5MDQxNjcuQ2p3S0NBandvdHpXQmhCRkVpd0ExSmhQb1BGaWZxZ1FZVk1acjRxdVgyNlRHbDNEZkJ4RkxPbzZ1YnhYd0U0SlU5RUUyM1dmZkNIZUpSb0NJYXNRQXZEX0J3RQ..*_gcl_dc*R0NMLjE3OTU5MDQxNjcuQ2p3S0NBandvdHpXQmhCRkVpd0ExSmhQb1BGaWZxZ1FZVk1acjRxdVgyNlRHbDNEZkJ4RkxPbzZ1YnhYd0U0SlU5RUUyM1dmZkNIZUpSb0NJYXNRQXZEX0J3RQ..*_gcl_au*OTkxNzg4ODEzLjE3OTMzNDcyMjc.*_ga*MjE0MTc1MTQwMDA3MzA5OC4xNzkyNTUwOTMwNTUw*_ga_VED1YSGNC7*czE3OTU5MDQxMzYkbzE5JGcxJHQxNzk1OTA1ODA1JGo1NyRsMCRoMA..&gatewayAdapt=glo2usa
| **EC11 Rotary Encoder** | 1 | $1.52 | $1.52 | Aliexpress | https://www.aliexpress.us/item/3256807457768762.html?spm=a2g0o.cart.0.0.3cad38davFLPkm&mp=1&pdp_npi=6%40dis%21USD%21USD+1.52%21USD+1.31%21%21USD+1.31%21%21%21%40210311c217959058092891523e107e%2112000041630839409%21ct%21US%218467023535%21%211%210%21&_gl=1*9a7dzl*_gcl_aw*R0NMLjE3OTU5MDQxNjcuQ2p3S0NBandvdHpXQmhCRkVpd0ExSmhQb1BGaWZxZ1FZVk1acjRxdVgyNlRHbDNEZkJ4RkxPbzZ1YnhYd0U0SlU5RUUyM1dmZkNIZUpSb0NJYXNRQXZEX0J3RQ..*_gcl_dc*R0NMLjE3OTU5MDQxNjcuQ2p3S0NBandvdHpXQmhCRkVpd0ExSmhQb1BGaWZxZ1FZVk1acjRxdVgyNlRHbDNEZkJ4RkxPbzZ1YnhYd0U0SlU5RUUyM1dmZkNIZUpSb0NJYXNRQXZEX0J3RQ..*_gcl_au*OTkxNzg4ODEzLjE3OTMzNDcyMjc.*_ga*MjE0MTc1MTQwMDA3MzA5OC4xNzkyNTUwOTMwNTUw*_ga_VED1YSGNC7*czE3OTU5MTY2NTEkbzIwJGcxJHQxNzk1OTE2ODI3JGo1MyRsMCRoMA..&gatewayAdapt=glo2usa
| **Kalih Choc V1 Switches** | 1 | $4.72 | $4.72 | AliExpress | https://www.aliexpress.us/item/3256813268220702.html?spm=a2g0o.cart.0.0.3cad38davFLPkm&mp=1&pdp_npi=6%40dis%21USD%21USD+4.72%21USD+3.99%21%21USD+3.91%21%21%21%40210311c217959058092891523e107e%2112000061224088075%21ct%21US%218467023535%21%211%210%21&_gl=1*1pibhum*_gcl_aw*R0NMLjE3OTU5MDQxNjcuQ2p3S0NBandvdHpXQmhCRkVpd0ExSmhQb1BGaWZxZ1FZVk1acjRxdVgyNlRHbDNEZkJ4RkxPbzZ1YnhYd0U0SlU5RUUyM1dmZkNIZUpSb0NJYXNRQXZEX0J3RQ..*_gcl_dc*R0NMLjE3OTU5MDQxNjcuQ2p3S0NBandvdHpXQmhCRkVpd0ExSmhQb1BGaWZxZ1FZVk1acjRxdVgyNlRHbDNEZkJ4RkxPbzZ1YnhYd0U0SlU5RUUyM1dmZkNIZUpSb0NJYXNRQXZEX0J3RQ..*_gcl_au*OTkxNzg4ODEzLjE3OTMzNDcyMjc.*_ga*MjE0MTc1MTQwMDA3MzA5OC4xNzkyNTUwOTMwNTUw*_ga_VED1YSGNC7*czE3OTU5MTY2NTEkbzIwJGcxJHQxNzk1OTE2OTEzJGo2MCRsMCRoMA..&gatewayAdapt=glo2usa

*Total Tax calculated is based off the fact that items that share the same source are put into a cart and then the shipping tax used for those items is combined to minimize cost
*Choose Global Standard Direct Line when prompted with shipping
*I will buy the microcontroller
* **Total Tax & Shipping for the whole order:** $18.62

****Total For the whole order:**** $33

---
<img width="1919" height="1029" alt="Screenshot 2026-11-28 233025" src="https://github.com/user-attachments/assets/93b3bcfd-55d1-46bb-960d-7d4faa7370c0" />
---


