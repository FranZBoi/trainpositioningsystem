#ifndef GUI_H_
#define GUI_H_

#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <lcd.h>

// GUI Configuration
#define BUTTON_WIDTH 30
#define BUTTON_HEIGHT 30
#define TRAIN_BUTTON_WIDTH 50
#define TRAIN_BUTTON_HEIGHT 40
#define START_STOP_WIDTH LCD_WIDTH
#define START_STOP_HEIGHT 40

// Colors (RGB565 format)
#define COLOR_WHITE     0xFFFF
#define COLOR_BLACK     0x0000
#define COLOR_GREEN     0x07E0
#define COLOR_RED       0xF800
#define COLOR_BLUE      0x001F
#define COLOR_GRAY      0x7BEF
#define COLOR_DARK_GRAY 0x39E7
#define COLOR_YELLOW    0xFFE0

// GUI State Structure
typedef struct {
    bool aiguillage_states[15];  // A1-A15 switch states (true = open, false = closed)
    uint8_t selected_train;      // 0, 1, or 2 for train selection
    uint8_t speed;               // 0-100 speed value
    bool system_running;         // true = green (running), false = red (stopped)
    bool speed_selector_active;  // true when speed selector is shown
} tps_gui_state_t;

// Global GUI state
extern tps_gui_state_t gui_state;

// Public API
void tps_gui_draw_full(void);
void tps_gui_draw_aiguillage_buttons(void);
void tps_gui_draw_control_buttons(void);
void tps_gui_draw_train_selection(void);
void tps_gui_draw_start_stop(void);
void tps_gui_draw_speed_selector(void);
void tps_gui_init(void);
void tps_gui_handle_touch(uint16_t x, uint16_t y);

// Utility setters/getters
void tps_gui_set_aiguillage_state(uint8_t aiguillage_num, bool state);
void tps_gui_set_system_state(bool running);
uint8_t tps_gui_get_selected_train(void);
uint8_t tps_gui_get_speed(void);
bool tps_gui_get_system_state(void);

// Callbacks
void on_aiguillage_clicked(uint8_t aiguillage_num);
void on_speed_clicked(void);
void on_train_selected(uint8_t train_num);
void on_speed_changed(uint8_t new_speed);
void on_start_stop_clicked(void);

#endif /* GUI_H_ */
