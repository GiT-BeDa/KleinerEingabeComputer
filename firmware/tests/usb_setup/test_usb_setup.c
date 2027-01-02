/* Beantwortet KEC Steueranfragen des PCs auch nach Bus-Reset und Selbstheilung (usb_heal.c), wenn gerade eine Anfrage wartet?
   Bis 0.825 blieb KEC nach einem Bus-Reset stumm, die Korrektur aus 0.81 allein nach der Selbstheilung (Zähler in usbd.c). */
#include "tusb.h"
#include "device/dcd.h"
#include <stdio.h>
static int adr;
bool dcd_init(uint8_t r,const tusb_rhport_init_t*i){return true;} bool dcd_deinit(uint8_t r){return true;} void dcd_int_enable(uint8_t r){} void dcd_int_disable(uint8_t r){} void dcd_int_handler(uint8_t r){}
void dcd_set_address(uint8_t r,uint8_t a){adr++;} void dcd_remote_wakeup(uint8_t r){} void dcd_connect(uint8_t r){} void dcd_disconnect(uint8_t r){} void dcd_sof_enable(uint8_t r,bool e){}
bool dcd_edpt_open(uint8_t r,tusb_desc_endpoint_t const*d){return true;} void dcd_edpt_close(uint8_t r,uint8_t e){} void dcd_edpt_close_all(uint8_t r){}
bool dcd_edpt_xfer(uint8_t r,uint8_t e,uint8_t*b,uint16_t n,bool i){return true;} void dcd_edpt_stall(uint8_t r,uint8_t e){} void dcd_edpt_clear_stall(uint8_t r,uint8_t e){}
bool dcd_edpt_iso_alloc(uint8_t r,uint8_t e,uint16_t n){return true;} bool dcd_edpt_iso_activate(uint8_t r,tusb_desc_endpoint_t const*d){return true;} uint32_t tusb_time_millis_api(void){return 0;}
uint8_t const*tud_descriptor_device_cb(void){return 0;} uint8_t const*tud_descriptor_configuration_cb(uint8_t i){return 0;} uint16_t const*tud_descriptor_string_cb(uint8_t i,uint16_t l){return 0;}
static uint8_t const sa[8]={0,5,7,0,0,0,0,0};
static int fehler;
static void probe(const char *n) {
    int ok = 0;
    for (int i = 0; i < 20; i++) { adr = 0; dcd_event_setup_received(0, sa, true); tud_task(); ok += adr; }
    printf("  %-44s %2d von 20 beantwortet  %s\n", n, ok, ok == 20 ? "ok" : "FEHLER");
    fehler += ok != 20;
}
static void reset(void) { dcd_event_bus_reset(0, TUSB_SPEED_FULL, true); }
static void heilen(void) { tud_deinit(0); tud_init(0); }
int main(void) {
    tud_init(0); probe("normal");
    reset(); dcd_event_setup_received(0, sa, true); tud_task(); probe("Bus-Reset, danach wartende Anfrage");
    dcd_event_setup_received(0, sa, true); reset(); tud_task(); probe("wartende Anfrage, danach Bus-Reset");
    dcd_event_setup_received(0, sa, true); heilen(); probe("Selbstheilung mit wartender Anfrage");
    for (int i = 0; i < 3; i++) dcd_event_setup_received(0, sa, true);
    heilen(); reset(); tud_task(); probe("Selbstheilung mit drei Anfragen, Bus-Reset");
    printf("%d Fehler\n", fehler);
    return fehler != 0;
}
