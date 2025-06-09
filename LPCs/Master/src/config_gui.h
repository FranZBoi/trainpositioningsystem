/*
 * config_gui.h
 *
 *  Created on: Jun 6, 2025
 *      Author: rofyrs
 */
#ifndef CONFIG_GUI_H_
#define CONFIG_GUI_H_

// Colors (RGB565 format)
#define COLOR_WHITE     0xFFFF
#define COLOR_BLACK     0x0000
#define COLOR_GREEN     0x07E0
#define COLOR_RED       0xF800
#define COLOR_BLUE      0x001F
#define COLOR_GRAY      0x7BEF
#define COLOR_DARK_GRAY 0x39E7
#define COLOR_YELLOW    0xFFE0

// Définitions pour le joystick (pins P1.19-P1.23)
// Pour PINSEL3 et PINMODE3
#define JOYSTICK_mSW_C_PINSEL (0b11 << 6)   // P1.19 -> bit 6-7 dans PINSEL3
#define JOYSTICK_mSW_N_PINSEL (0b11 << 8)   // P1.20 -> bit 8-9 dans PINSEL3
#define JOYSTICK_mSW_E_PINSEL (0b11 << 10)  // P1.21 -> bit 10-11 dans PINSEL3
#define JOYSTICK_mSW_S_PINSEL (0b11 << 12)  // P1.22 -> bit 12-13 dans PINSEL3
#define JOYSTICK_mSW_O_PINSEL (0b11 << 14)  // P1.23 -> bit 14-15 dans PINSEL3

#define JOYSTICK_ALL_AXES (JOYSTICK_mSW_C_PINSEL | JOYSTICK_mSW_N_PINSEL \
                          | JOYSTICK_mSW_E_PINSEL | JOYSTICK_mSW_S_PINSEL \
                          | JOYSTICK_mSW_O_PINSEL)

// Pour FIOPIN (lecture des pins)
#define JOYSTICK_mSW_C_PIN (0b1 << 19)  // P1.19
#define JOYSTICK_mSW_N_PIN (0b1 << 20)  // P1.20
#define JOYSTICK_mSW_E_PIN (0b1 << 21)  // P1.21
#define JOYSTICK_mSW_S_PIN (0b1 << 22)  // P1.22
#define JOYSTICK_mSW_O_PIN (0b1 << 23)  // P1.23

// Définitions pour les boutons
#define BTN_B_PIN (0b1 << 19)
#define BTN_A_PIN (0b1 << 10)

// Structure pour les coordonnées des satellites
typedef struct {
    int x;
    int y;
} SatelliteConfig;

// Prototypes des fonctions
void gui_init(void);
void draw_current_screen(void);
void draw_can_screen(void);
void draw_config_screen(void);
void handle_navigation(void);
void handle_can_navigation(void);
void handle_satellite_navigation(void);
void gui_main_loop(void);

// Fonctions pour le joystick
int read_joystick_x(void);
int read_joystick_y(void);
int read_joystick_center(void);

// Fonctions pour les boutons
void set_btn_interruption(void);
void EINT3_IRQHandler(void);

// Fonctions CAN
void send_can_message(void);
int get_aiguillage_state(int aiguillage_index);
int get_vitesse(void);

// Fonctions de configuration satellites
void save_configuration(void);
SatelliteConfig get_satellite_config(int satellite_index);

#endif /* CONFIG_GUI_H_ */
