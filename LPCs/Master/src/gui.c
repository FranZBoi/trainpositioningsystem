/*
 * gui.c - Version corrigée
 *
 *  Created on: May 30, 2025
 *      Author: rofyrs
 */

#include "gui.h"

tps_gui_state_t gui_state = {0};


// Draw aiguillage buttons A1-A15
void tps_gui_draw_aiguillage_buttons(void) {
    char button_text[4];
    uint16_t x, y;
    uint8_t row, col;

    for (uint8_t i = 0; i < 15; i++) {
        row = i / 5;
        col = i % 5;
        x = 20 + col * 45;  // Plus d'espace entre boutons
        y = 50 + row * 35;  // Plus d'espace entre rangées

        // Choose color based on state
        uint8_t r, g, b;
        if (gui_state.aiguillage_states[i]) {
            // Open state - green
            r = 0; g = 200; b = 0;
        } else {
            // Closed state - red
            r = 200; g = 0; b = 0;
        }

        // Draw button background
        lcd_draw_color(r, g, b, x, x + BUTTON_WIDTH, y, y + BUTTON_HEIGHT);

        // Draw button border (noir)
        lcd_draw_rectangle(0, 0, 0, x, x + BUTTON_WIDTH, y, y + BUTTON_HEIGHT);

        // Draw button text (BLANC sur fond coloré)
        sprintf(button_text, "A%d", i + 1);
        lcd_draw_str(button_text, 1, x + 2, y + 8, 255, 255, 255);
    }
}

// Draw control buttons (Vi, x, x, x, x)
void tps_gui_draw_control_buttons(void) {
    uint16_t y = 190;

    // Vi (Speed) button
    if (gui_state.speed_selector_active) {
        lcd_draw_color(255, 255, 0, 20, 65, y, y + BUTTON_HEIGHT); // Yellow when active
    } else {
        lcd_draw_color(150, 150, 150, 20, 65, y, y + BUTTON_HEIGHT); // Gray when inactive
    }
    lcd_draw_rectangle(0, 0, 0, 20, 65, y, y + BUTTON_HEIGHT);
    lcd_draw_str("Vi", 1, 25, y + 8, 0, 0, 0);  // Texte NOIR

    // Speed value display (sur fond gris clair)
    lcd_draw_color(200, 200, 200, 70, 120, y, y + BUTTON_HEIGHT);
    lcd_draw_rectangle(0, 0, 0, 70, 120, y, y + BUTTON_HEIGHT);
    char speed_text[8];
    sprintf(speed_text, "%d%%", gui_state.speed);
    lcd_draw_str(speed_text, 1, 75, y + 8, 0, 0, 0);  // Texte NOIR

    // X buttons (placeholder for future functionality)
    for (uint8_t i = 1; i < 4; i++) {
        uint16_t x = 120 + i * 45;
        lcd_draw_color(200, 200, 200, x, x + BUTTON_WIDTH, y, y + BUTTON_HEIGHT);
        lcd_draw_rectangle(0, 0, 0, x, x + BUTTON_WIDTH, y, y + BUTTON_HEIGHT);
        lcd_draw_str("x", 1, x + 12, y + 8, 0, 0, 0);  // Texte NOIR
    }
}

// Draw train selection buttons
void tps_gui_draw_train_selection(void) {
    uint16_t y = 240;
    uint16_t base_x = 30;

    // Background for train selection area
    lcd_draw_color(100, 100, 100, 20, 220, y - 5, y + 50);
    lcd_draw_rectangle(0, 0, 0, 20, 220, y - 5, y + 50);

    // Label "TRAINS" en blanc
    lcd_draw_str("TRAINS:", 1, 25, y - 20, 255, 255, 255);

    for (uint8_t i = 0; i < 3; i++) {
        uint16_t x = base_x + i * 60;

        // Highlight selected train
        if (gui_state.selected_train == i) {
            lcd_draw_color(255, 255, 0, x, x + TRAIN_BUTTON_WIDTH, y, y + 35); // Jaune si sélectionné
        } else {
            lcd_draw_color(180, 180, 180, x, x + TRAIN_BUTTON_WIDTH, y, y + 35); // Gris sinon
        }

        // Draw border
        lcd_draw_rectangle(0, 0, 0, x, x + TRAIN_BUTTON_WIDTH, y, y + 35);

        // Draw train number (texte NOIR)
        char train_text[4];
        sprintf(train_text, "T%d", i + 1);
        lcd_draw_str(train_text, 1, x + 15, y + 10, 0, 0, 0);
    }
}

// Draw start/stop button
void tps_gui_draw_start_stop(void) {
    uint16_t y = 290;

    if (gui_state.system_running) {
        // Green for running
        lcd_draw_color(0, 200, 0, 20, 220, y, y + START_STOP_HEIGHT);
        lcd_draw_str("RUNNING", 2, 70, y + 10, 255, 255, 255);  // Texte BLANC
    } else {
        // Red for stopped
        lcd_draw_color(200, 0, 0, 20, 220, y, y + START_STOP_HEIGHT);
        lcd_draw_str("STOPPED", 2, 65, y + 10, 255, 255, 255);  // Texte BLANC
    }

    // Border
    lcd_draw_rectangle(0, 0, 0, 20, 220, y, y + START_STOP_HEIGHT);
}

// Draw speed selector (when active)
void tps_gui_draw_speed_selector(void) {
    if (!gui_state.speed_selector_active) return;

    // Draw speed selector background
    lcd_draw_color(240, 240, 240, 60, 180, 120, 200);
    lcd_draw_rectangle(0, 0, 0, 60, 180, 120, 200);

    // Title "SPEED"
    lcd_draw_str("SPEED", 1, 90, 125, 0, 0, 0);

    // Draw speed bar background (gris)
    lcd_draw_color(150, 150, 150, 70, 170, 140, 155);
    lcd_draw_rectangle(0, 0, 0, 70, 170, 140, 155);

    // Draw speed bar (bleu)
    uint16_t bar_width = (gui_state.speed * 95) / 100; // Scale to 95 pixels max
    if (bar_width > 0) {
        lcd_draw_color(0, 0, 255, 72, 72 + bar_width, 142, 153);
    }

    // Draw speed value
    char speed_text[8];
    sprintf(speed_text, "%d%%", gui_state.speed);
    lcd_draw_str(speed_text, 1, 105, 165, 0, 0, 0);  // Texte NOIR

    // Draw close button (X rouge)
    lcd_draw_color(200, 0, 0, 150, 170, 125, 140);
    lcd_draw_rectangle(0, 0, 0, 150, 170, 125, 140);
    lcd_draw_str("X", 1, 157, 130, 255, 255, 255);  // X en BLANC
}

// Handle touch input
void tps_gui_handle_touch(uint16_t x, uint16_t y) {
    // Check aiguillage buttons (A1-A15)
    if (y >= 50 && y <= 185) {  // Ajusté pour nouvelle taille
        for (uint8_t i = 0; i < 15; i++) {
            uint8_t row = i / 5;
            uint8_t col = i % 5;
            uint16_t btn_x = 20 + col * 45;  // Ajusté
            uint16_t btn_y = 50 + row * 35;  // Ajusté

            if (x >= btn_x && x <= btn_x + BUTTON_WIDTH &&
                y >= btn_y && y <= btn_y + BUTTON_HEIGHT) {
                on_aiguillage_clicked(i);
                return;
            }
        }
    }

    // Check speed button
    if (x >= 20 && x <= 65 && y >= 190 && y <= 220) {
        on_speed_clicked();
        return;
    }

    // Check train selection
    if (y >= 240 && y <= 275) {
        for (uint8_t i = 0; i < 3; i++) {
            uint16_t btn_x = 30 + i * 60;
            if (x >= btn_x && x <= btn_x + TRAIN_BUTTON_WIDTH) {
                on_train_selected(i);
                return;
            }
        }
    }

    // Check start/stop button
    if (x >= 20 && x <= 220 && y >= 290 && y <= 330) {
        on_start_stop_clicked();
        return;
    }

    // Check speed selector (if active)
    if (gui_state.speed_selector_active) {
        if (x >= 60 && x <= 180 && y >= 120 && y <= 200) {
            // Close button
            if (x >= 150 && x <= 170 && y >= 125 && y <= 140) {
                gui_state.speed_selector_active = false;
                tps_gui_draw_full();
                return;
            }
            // Speed bar
            if (x >= 70 && x <= 170 && y >= 140 && y <= 155) {
                uint8_t new_speed = ((x - 72) * 100) / 95;  // Ajusté pour nouvelle taille
                if (new_speed > 100) new_speed = 100;
                on_speed_changed(new_speed);
                return;
            }
        }
    }
}

// Callback implementations
void on_aiguillage_clicked(uint8_t aiguillage_num) {
    // Toggle aiguillage state
    gui_state.aiguillage_states[aiguillage_num] = !gui_state.aiguillage_states[aiguillage_num];

    // TODO: Send CAN message to CS3 for aiguillage control
    // Example: send_can_aiguillage_command(aiguillage_num + 1, gui_state.aiguillage_states[aiguillage_num]);

    // Redraw only the aiguillage buttons
    tps_gui_draw_aiguillage_buttons();
}

void on_train_selected(uint8_t train_num) {
    gui_state.selected_train = train_num;

    // TODO: Send CAN message for train selection
    // Example: send_can_train_select(train_num + 1);

    // Redraw train selection
    tps_gui_draw_train_selection();
}

void on_speed_changed(uint8_t new_speed) {
    gui_state.speed = new_speed;

    // TODO: Send CAN message for speed control
    // Example: send_can_speed_command(gui_state.selected_train + 1, new_speed);

    // Redraw speed selector and control buttons
    tps_gui_draw_speed_selector();
    tps_gui_draw_control_buttons();
}

void on_start_stop_clicked(void) {
    gui_state.system_running = !gui_state.system_running;

    // TODO: Send CAN message to start/stop CS3 system
    // Example: send_can_system_control(gui_state.system_running);

    // Redraw start/stop button
    tps_gui_draw_start_stop();
}

void on_speed_clicked(void) {
    gui_state.speed_selector_active = !gui_state.speed_selector_active;

    if (gui_state.speed_selector_active) {
        tps_gui_draw_speed_selector();
    } else {
        tps_gui_draw_full();
    }
}

// Utility functions for external control
void tps_gui_set_aiguillage_state(uint8_t aiguillage_num, bool state) {
    if (aiguillage_num < 15) {
        gui_state.aiguillage_states[aiguillage_num] = state;
        tps_gui_draw_aiguillage_buttons();
    }
}

void tps_gui_set_system_state(bool running) {
    gui_state.system_running = running;
    tps_gui_draw_start_stop();
}

uint8_t tps_gui_get_selected_train(void) {
    return gui_state.selected_train;
}

uint8_t tps_gui_get_speed(void) {
    return gui_state.speed;
}

bool tps_gui_get_system_state(void) {
    return gui_state.system_running;
}

// Draw the complete GUI
void tps_gui_draw_full(void) {
    // Clear background (gris clair)
    lcd_draw_background(220, 220, 220);

    // Draw TPS title (NOIR sur fond clair)
    lcd_draw_str("TPS - CS3 CONTROL", 2, 30, 10, 0, 0, 0);

    // Draw all components
    tps_gui_draw_aiguillage_buttons();
    tps_gui_draw_control_buttons();
    tps_gui_draw_train_selection();
    tps_gui_draw_start_stop();

    // Draw speed selector if active
    if (gui_state.speed_selector_active) {
        tps_gui_draw_speed_selector();
    }
}

// Initialize GUI
void tps_gui_init(void) {
    lcd_init();
    // Initialize default state
    memset(&gui_state, 0, sizeof(gui_state));
    gui_state.system_running = false;
    gui_state.speed = 0;
    gui_state.selected_train = 0;
    gui_state.speed_selector_active = false;

    // Draw initial interface
    tps_gui_draw_full();
}
