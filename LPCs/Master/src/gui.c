/*
 * config_gui.c - Interface principale avec CAN et configuration satellites
 * Contrôle via joystick et boutons
 */

#ifdef __USE_CMSIS
#include "LPC17xx.h"
#endif
#include "gui.h"
#include "lcd.h"
#include "obj_dict.h"
#include "cs3_packet.h"
#include "can.h"
#include "master_utils.h"
#include <stdio.h>
#include <string.h>

#define TRAIN_UID 72

extern master_config_t config;

// État global du GUI
static GuiState gui_state = {
    .current_page = PAGE_HOME_CAN,
    .can_state = {
        .aiguillages = {AIGUILLAGE_FERME}, // Initialise tous à fermé
        .vitesse = DEFAULT_VITESSE,
        .current_aiguillage = 0,
        .vitesse_mode = 0,
        .vitesse_modified = 0
    },
    .satellite_state = {
        .satellites = {{SAT0_POS_X, SAT0_POS_Y}, {SAT1_POS_X, SAT1_POS_Y}, {SAT2_POS_X, SAT2_POS_Y}, {SAT3_POS_X, SAT3_POS_Y}, {SAT4_POS_X, SAT4_POS_Y}, {SAT5_POS_X, SAT5_POS_Y}},
        .current_satellite = 0,
        .current_axis = 0,
        .config_mode = 0,
        .increment_type = DEFAULT_INCREMENT,
        .config_modified = 0
    }
};

// Fonctions de lecture du joystick
int read_joystick_x(void) {
    if (!(LPC_GPIO1->FIOPIN & JOYSTICK_mSW_E_PIN)) return 1;   // Est
    if (!(LPC_GPIO1->FIOPIN & JOYSTICK_mSW_O_PIN)) return -1;  // Ouest
    return 0;
}

int read_joystick_y(void) {
    if (!(LPC_GPIO1->FIOPIN & JOYSTICK_mSW_N_PIN)) return 1;   // Nord
    if (!(LPC_GPIO1->FIOPIN & JOYSTICK_mSW_S_PIN)) return -1;  // Sud
    return 0;
}

int read_joystick_center(void) {
    return !(LPC_GPIO1->FIOPIN & JOYSTICK_mSW_C_PIN);
}

// Lecture des switchs pour déterminer l'incrément
IncrementType read_increment_switches(void) {
    // Tous les switches à 0 => aucun appui
    if (!IS_SW_ZERO() && !IS_SW_ONE() && !IS_SW_TWO() && !IS_SW_THREE()) {
        return DEFAULT_INCREMENT;
    }

    // Sinon, on retourne le premier switch actif (logique directe : 1 = pressé)
    if (IS_SW_ZERO()) return INCREMENT_1;
    if (IS_SW_ONE()) return INCREMENT_5;
    if (IS_SW_TWO()) return INCREMENT_10;
    if (IS_SW_THREE()) return INCREMENT_100;

    // Par sécurité je renvoie l'ancienne valeur
    return gui_state.satellite_state.increment_type;
}

// Accès à la valeur flottante
float get_increment_value(IncrementType type) {
    if (type < 0 || type >= INCREMENT_COUNT) {
        return increment_values[DEFAULT_INCREMENT]; // Valeur par défaut
    }
    return increment_values[type];
}

// Fonctions utilitaires pour les aiguillages
const char* get_aiguillage_text(AiguillageState state) {
    return (state == AIGUILLAGE_OUVERT) ? "OUVERT" : "FERME";
}

void get_aiguillage_color(AiguillageState state, int is_selected, int* r, int* g, int* b) {
    if (is_selected) {
        // Couleur de sélection (jaune)
        *r = 255; *g = 255; *b = 0;
    } else if (state == AIGUILLAGE_OUVERT) {
        // Ouvert = vert
        *r = 0; *g = 255; *b = 0;
    } else {
        // Fermé = rouge
        *r = 255; *g = 0; *b = 0;
    }
}

// Fonctions utilitaires d'affichage
void clear_status_zone(void) {
    lcd_draw_rectangle(0, 0, 0, STATUS_ZONE_X, STATUS_ZONE_X + STATUS_ZONE_W,
                      STATUS_ZONE_Y, STATUS_ZONE_Y + STATUS_ZONE_H);
}
void draw_mode_status(const char* mode, int is_selected) {
    clear_status_zone();
    char buffer[50];
    sprintf(buffer, "Mode: %s", mode);

    if (is_selected) {
        lcd_draw_str(buffer, 1, STATUS_ZONE_X, STATUS_ZONE_Y, 255, 255, 0); // Jaune si sélectionné
    } else {
        lcd_draw_str(buffer, 1, STATUS_ZONE_X, STATUS_ZONE_Y + LINE_HEIGHT, 0, 255, 255); // Cyan sinon
    }
}

void draw_aiguillage_state(int aiguillage_num, AiguillageState state, int is_selected, int x, int y) {
    char buffer[20];
    int r, g, b;

    sprintf(buffer, "A%d:%s", aiguillage_num + 1, get_aiguillage_text(state));
    get_aiguillage_color(state, is_selected, &r, &g, &b);
    lcd_draw_str(buffer, 1, x, y, r, g, b);
}

// Initialisation du GUI
void gui_init(void) {
    // Configuration des pins du joystick comme GPIO
    LPC_PINCON->PINSEL3 &= ~JOYSTICK_ALL_AXES;
    LPC_PINCON->PINMODE3 &= ~JOYSTICK_ALL_AXES;

    // Configuration des boutons avec interruptions
    set_btn_interruption();

    // Initialisation de l'écran LCD
    lcd_init();

    // Affichage initial
    draw_current_screen();
}

// Dessiner l'écran selon la page courante
void draw_current_screen(void) {
    if (gui_state.current_page == PAGE_HOME_CAN) {
        draw_can_screen();
    } else {
        draw_config_screen();
    }
}

// Dessiner l'écran CAN (page d'accueil)
void draw_can_screen(void) {
    char buffer[50];
    CanPageState* can = &gui_state.can_state;

    // Effacer l'écran (fond noir)
    lcd_draw_background(0, 0, 0);

    // Titre
    lcd_draw_str("Controle CAN", 1, MARGIN_LEFT, TITLE_Y, 255, 255, 255);

    // Afficher les aiguillages (3 colonnes de 5)
    for (int i = 0; i < MAX_AIGUILLAGES; i++) {
        int col = i / CAN_AIGUILLAGE_ROWS;
        int row = i % CAN_AIGUILLAGE_ROWS;
        int x_pos = CAN_AIGUILLAGE_START_X + col * CAN_AIGUILLAGE_COL_WIDTH;
        int y_pos = CAN_AIGUILLAGE_START_Y + row * CAN_AIGUILLAGE_ROW_HEIGHT;

        int is_selected = (i == can->current_aiguillage && !can->vitesse_mode);
        draw_aiguillage_state(i, can->aiguillages[i], is_selected, x_pos, y_pos);
    }

    // Afficher la vitesse
    sprintf(buffer, "Vitesse: %d", can->vitesse);
    if (can->vitesse_mode) {
        lcd_draw_str(buffer, 1, MARGIN_LEFT, CAN_VITESSE_Y, 255, 255, 0); // Jaune si sélectionné
    } else {
        lcd_draw_str(buffer, 1, MARGIN_LEFT, CAN_VITESSE_Y, 255, 255, 255);
    }

    // Boutons d'action
    lcd_draw_str("Bouton A: Envoyer CAN", 1, MARGIN_LEFT, CAN_BUTTONS_Y, 0, 255, 255);
    lcd_draw_str("Bouton B: Config Satellites", 1, MARGIN_LEFT, CAN_BUTTONS_Y + LINE_HEIGHT, 0, 255, 255);

    // Instructions et mode
    if (can->vitesse_mode) {
        draw_mode_status("Vitesse", 1);
    } else {
        draw_mode_status("Aiguillages", 1);
    }
}

// Dessiner l'écran de configuration satellites
void draw_config_screen(void) {
    char buffer[80];
    SatellitePageState* sat = &gui_state.satellite_state;

    // Effacer l'écran (fond noir)
    lcd_draw_background(0, 0, 0);

    // Titre
    lcd_draw_str("Configuration Satellites", 1, MARGIN_LEFT, TITLE_Y, 255, 255, 255);

    // Mettre à jour le type d'incrément depuis les switchs
    sat->increment_type = read_increment_switches();

    // Afficher le type d'incrément actuel
    sprintf(buffer, "Increment: %.1f", get_increment_value(sat->increment_type));
    lcd_draw_str(buffer, 1, MARGIN_LEFT, SAT_INCREMENT_Y, 255, 0, 255);

    // Afficher les 6 satellites
    for (int i = 0; i < MAX_SATELLITES; i++) {
        int y_pos = SAT_LIST_START_Y + i * SAT_ROW_HEIGHT;

        // Nom du satellite
        sprintf(buffer, "Sat %d:", i + 1);

        // Couleur selon la sélection
        if (i == sat->current_satellite) {
            lcd_draw_str(buffer, 1, SAT_NAME_X, y_pos, 0, 255, 0); // Vert si sélectionné
        } else {
            lcd_draw_str(buffer, 1, SAT_NAME_X, y_pos, 255, 255, 255); // Blanc sinon
        }

        // Coordonnées X
        sprintf(buffer, "X:%.1f", sat->satellites[i].x);
        if (i == sat->current_satellite && sat->current_axis == 0 && sat->config_mode) {
            lcd_draw_str(buffer, 1, SAT_COORD_X_X, y_pos, 255, 255, 0); // Jaune si en cours de modification
        } else {
            lcd_draw_str(buffer, 1, SAT_COORD_X_X, y_pos, 255, 255, 255);
        }

        // Coordonnées Y
        sprintf(buffer, "Y:%.1f", sat->satellites[i].y);
        if (i == sat->current_satellite && sat->current_axis == 1 && sat->config_mode) {
            lcd_draw_str(buffer, 1, SAT_COORD_Y_X, y_pos, 255, 255, 0); // Jaune si en cours de modification
        } else {
            lcd_draw_str(buffer, 1, SAT_COORD_Y_X, y_pos, 255, 255, 255);
        }
    }
    // Instructions en bas selon le mode
    if (sat->config_mode) {
        draw_mode_status("Modification", 1);
    } else {
        draw_mode_status("Navigation", 1);
    }
}

// Traitement de la navigation pour la page CAN
void handle_can_navigation(void) {
    static int last_joy_x = 0, last_joy_y = 0, last_joy_center = 0;
    CanPageState* can = &gui_state.can_state;

    int joy_x = read_joystick_x();
    int joy_y = read_joystick_y();
    int joy_center = read_joystick_center();

    if (can->vitesse_mode) {
        // Mode vitesse
        if (joy_y == 1 && last_joy_y != 1) {
            can->vitesse = (can->vitesse < MAX_VITESSE) ? can->vitesse + VITESSE_STEP : MAX_VITESSE;
            can->vitesse_modified = 1;
            draw_can_screen();
        }
        if (joy_y == -1 && last_joy_y != -1) {
            can->vitesse = (can->vitesse > MIN_VITESSE) ? can->vitesse - VITESSE_STEP : MIN_VITESSE;
            can->vitesse_modified = 1;
            draw_can_screen();
        }
    } else {
        // Mode aiguillages
        if (joy_y == 1 && last_joy_y != 1) {
            can->current_aiguillage = (can->current_aiguillage > 0) ?
                                     can->current_aiguillage - 1 : MAX_AIGUILLAGES - 1;
            draw_can_screen();
        }
        if (joy_y == -1 && last_joy_y != -1) {
            can->current_aiguillage = (can->current_aiguillage < MAX_AIGUILLAGES - 1) ?
                                     can->current_aiguillage + 1 : 0;
            draw_can_screen();
        }
        if (joy_x != 0 && last_joy_x == 0) {
            // Basculer l'état de l'aiguillage sélectionné
            can->aiguillages[can->current_aiguillage] =
                (can->aiguillages[can->current_aiguillage] == AIGUILLAGE_FERME) ?
                AIGUILLAGE_OUVERT : AIGUILLAGE_FERME;
            draw_can_screen();
        }
    }

    if (joy_center == 1 && last_joy_center != 1) {
        // Basculer entre mode aiguillages et vitesse
        can->vitesse_mode = !can->vitesse_mode;
        draw_can_screen();
    }

    last_joy_x = joy_x;
    last_joy_y = joy_y;
    last_joy_center = joy_center;
}

// Traitement de la navigation pour la page satellites
void handle_satellite_navigation(void) {
    static int last_joy_x = 0, last_joy_y = 0, last_joy_center = 0;
    SatellitePageState* sat = &gui_state.satellite_state;

    int joy_x = read_joystick_x();
    int joy_y = read_joystick_y();
    int joy_center = read_joystick_center();

    // Mettre à jour l'incrément depuis les switchs
    IncrementType old_increment = sat->increment_type;
    sat->increment_type = read_increment_switches();

    // Redessiner si l'incrément a changé
    if (old_increment != sat->increment_type) {
        draw_config_screen();
    }

    float increment = get_increment_value(sat->increment_type);

    if (joy_y == 1 && last_joy_y != 1) {
        if (!sat->config_mode) {
            // Navigation entre satellites
            sat->current_satellite = (sat->current_satellite > 0) ?
                                    sat->current_satellite - 1 : MAX_SATELLITES - 1;
            draw_config_screen();
        } else {
            // Modification de la valeur
            if (sat->current_axis == 0) {
                sat->satellites[sat->current_satellite].x += increment;
            } else {
                sat->satellites[sat->current_satellite].y += increment;
            }
            sat->config_modified = 1;
            draw_config_screen();
        }
    }

    if (joy_y == -1 && last_joy_y != -1) {
        if (!sat->config_mode) {
            // Navigation entre satellites
            sat->current_satellite = (sat->current_satellite < MAX_SATELLITES - 1) ?
                                    sat->current_satellite + 1 : 0;
            draw_config_screen();
        } else {
            // Modification de la valeur
            if (sat->current_axis == 0) {
                sat->satellites[sat->current_satellite].x -= increment;
            } else {
                sat->satellites[sat->current_satellite].y -= increment;
            }
            sat->config_modified = 1;
            draw_config_screen();
        }
    }

    if (joy_x != 0 && last_joy_x == 0) {
        if (sat->config_mode) {
            // Basculer entre X et Y
            sat->current_axis = (sat->current_axis == 0) ? 1 : 0;
            draw_config_screen();
        }
    }

    if (joy_center == 1 && last_joy_center != 1) {
        // Basculer entre mode navigation et modification
        sat->config_mode = !sat->config_mode;
        if (!sat->config_mode) {
            sat->current_axis = 0; // Remettre à X par défaut
        }
        draw_config_screen();
    }

    last_joy_x = joy_x;
    last_joy_y = joy_y;
    last_joy_center = joy_center;
}

// Traitement général de la navigation
void handle_navigation(void) {
    if (gui_state.current_page == PAGE_HOME_CAN) {
        handle_can_navigation();
    } else {
        handle_satellite_navigation();
    }
}

// Gestionnaire d'interruptions pour les boutons
void EINT3_IRQHandler(void) {
    if(LPC_GPIOINT->IO0IntStatR & BTN_B_PIN) {
        LPC_GPIOINT->IO0IntClr = BTN_B_PIN;

        if (gui_state.current_page == PAGE_HOME_CAN) {
            // Bouton B sur page CAN : Aller à la config satellites
            gui_state.current_page = PAGE_CONFIG_SATELLITES;
            gui_state.satellite_state.config_mode = 0; // Reset du mode config
            gui_state.satellite_state.current_axis = 0;
            draw_current_screen();
        } else {
            // Bouton B sur page satellites : Retour accueil
            gui_state.current_page = PAGE_HOME_CAN;
            draw_current_screen();
        }
    }
    else if(LPC_GPIOINT->IO2IntStatR & BTN_A_PIN) {
        LPC_GPIOINT->IO2IntClr = BTN_A_PIN;

        if (gui_state.current_page == PAGE_HOME_CAN) {
            // Bouton A sur page CAN : Envoyer message CAN
            send_can_message();
        } else {
            // Bouton A sur page satellites : Sauvegarder config
            save_configuration();
        }
    }
}

// Configuration des interruptions pour les boutons
void set_btn_interruption(void) {
    LPC_GPIOINT->IO0IntEnR |= BTN_B_PIN;
    LPC_GPIOINT->IO2IntEnR |= BTN_A_PIN;
    NVIC_EnableIRQ(EINT3_IRQn);
}

// Envoyer le message CAN
void send_can_message(void) {
    CanPageState* can = &gui_state.can_state;
    char buffer[50];

    // Afficher un message de confirmation
    lcd_draw_rectangle(50, 100, 50, 60, 180, 100, 150); // Rectangle vert de fond

    if (can->vitesse_mode) {
        // Envoyer la vitesse
        sprintf(buffer, "Vitesse: %d", can->vitesse);
        lcd_draw_str("Envoi CAN:", 1, 70, 110, 255, 255, 255);
        lcd_draw_str(buffer, 1, 70, 125, 255, 255, 255);

        uint32_t args[2];
        args[0] = TRAIN_UID;
        args[1] = can->vitesse;
        cs3_packet_t packet = cs3_packet_create(COMMAND_SPEED, args);
        can_send_simple(LPC_CAN1, cs3_ids_to_id(packet.ids), 0, 1, packet.dlc, packet.data);

        can->vitesse_modified = 0; // Marquer comme envoyé
    } else {
        // Envoyer l'aiguillage sélectionné
        sprintf(buffer, "Aig%d: %s", can->current_aiguillage + 1,
                get_aiguillage_text(can->aiguillages[can->current_aiguillage]));
        lcd_draw_str("Envoi CAN:", 1, 70, 110, 255, 255, 255);
        lcd_draw_str(buffer, 1, 70, 125, 255, 255, 255);

        uint32_t args[3];
        args[0] = (can->current_aiguillage + 1);
        args[1] = (uint32_t)can->aiguillages[can->current_aiguillage];
        args[2] = 1;
        cs3_packet_t packet = cs3_packet_create(COMMAND_SWITCH, args);
        can_send_simple(LPC_CAN1, cs3_ids_to_id(packet.ids), 0, 1, packet.dlc, packet.data);
    }

    // Attendre un peu puis redessiner l'écran
    for(volatile int i = 0; i < CONFIRMATION_DELAY; i++);
    draw_current_screen();
}

// Sauvegarder la configuration
void save_configuration(void) {
    // Afficher un message de confirmation
    lcd_draw_rectangle(50, 50, 50, 60, 180, 100, 150); // Rectangle de fond
    lcd_draw_str("Configuration", 1, 70, 110, 255, 255, 255);
    lcd_draw_str("Sauvegardee!", 1, 80, 125, 0, 255, 0);

    for (config_state_t state = CONFIG_SAT0_X; state <= CONFIG_SAT5_ECHO; state++) {
    	send_next_sdo_config(config, state);
    }

    gui_state.satellite_state.config_modified = 0; // Marquer comme sauvegardé

    // Attendre un peu puis redessiner l'écran
    for(volatile int i = 0; i < CONFIRMATION_DELAY; i++);
    draw_current_screen();
}

// Fonction pour obtenir les coordonnées d'un satellite
SatelliteConfig get_satellite_config(int satellite_index) {
    if (satellite_index >= 0 && satellite_index < MAX_SATELLITES) {
        return gui_state.satellite_state.satellites[satellite_index];
    }
    SatelliteConfig empty = {0.0, 0.0};
    return empty;
}

// Fonction pour obtenir l'état d'un aiguillage
AiguillageState get_aiguillage_state(int aiguillage_index) {
    if (aiguillage_index >= 0 && aiguillage_index < MAX_AIGUILLAGES) {
        return gui_state.can_state.aiguillages[aiguillage_index];
    }
    return AIGUILLAGE_FERME;
}

// Fonction pour obtenir la vitesse
int get_vitesse(void) {
    return gui_state.can_state.vitesse;
}
