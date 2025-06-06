/*
 * config_gui.c - Interface principale avec CAN et configuration satellites
 * Contrôle via joystick et boutons
 */

#ifdef __USE_CMSIS
#include "LPC17xx.h"
#endif
#include "config_gui.h"
#include "lcd.h"
#include <stdio.h>
#include <string.h>

// Énumération des pages
typedef enum {
    PAGE_HOME_CAN = 0,
    PAGE_CONFIG_SATELLITES = 1
} PageType;

// Variables globales
static SatelliteConfig satellites[6] = {
    {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}, {0, 0}
};

// Variables pour la page CAN
static int aiguillages[15] = {0}; // 0 ou 1 pour chaque aiguillage
static int vitesse = 50;          // Vitesse par défaut
static int current_aiguillage = 0; // Aiguillage actuellement sélectionné
static int vitesse_mode = 0;      // 0 = aiguillages, 1 = vitesse

// Variables pour la page satellites
static int current_satellite = 0;  // Satellite actuellement sélectionné (0-5)
static int current_axis = 0;       // 0 = X, 1 = Y
static int config_mode = 0;        // 0 = navigation, 1 = modification

// Variable globale pour la page actuelle
static PageType current_page = PAGE_HOME_CAN;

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
    if (current_page == PAGE_HOME_CAN) {
        draw_can_screen();
    } else {
        draw_config_screen();
    }
}

// Dessiner l'écran CAN (page d'accueil)
void draw_can_screen(void) {
    char buffer[50];

    // Effacer l'écran (fond noir)
    lcd_draw_background(0, 0, 0);

    // Titre
    lcd_draw_str("Controle CAN", 1, 10, 10, 255, 255, 255);

    // Afficher les aiguillages (3 colonnes de 5)
    for (int i = 0; i < 15; i++) {
        int col = i / 5;
        int row = i % 5;
        int x_pos = 10 + col * 70;
        int y_pos = 40 + row * 25;

        sprintf(buffer, "A%d:%d", i + 1, aiguillages[i]);

        // Couleur selon la sélection
        if (i == current_aiguillage && !vitesse_mode) {
            lcd_draw_str(buffer, 1, x_pos, y_pos, 0, 255, 0); // Vert si sélectionné
        } else {
            lcd_draw_str(buffer, 1, x_pos, y_pos, 255, 255, 255); // Blanc sinon
        }
    }

    // Afficher la vitesse
    sprintf(buffer, "Vitesse: %d", vitesse);
    if (vitesse_mode) {
        lcd_draw_str(buffer, 1, 10, 170, 255, 255, 0); // Jaune si sélectionné
    } else {
        lcd_draw_str(buffer, 1, 10, 170, 255, 255, 255);
    }

    // Boutons d'action
    lcd_draw_str("Bouton A: Envoyer CAN", 1, 10, 200, 0, 255, 255);
    lcd_draw_str("Bouton B: Config Satellites", 1, 10, 215, 0, 255, 255);

    // Instructions
    if (vitesse_mode) {
        lcd_draw_str("Mode: Vitesse", 1, 10, 230, 255, 255, 0);
        lcd_draw_str("Joystick: +/- | Centre: Aiguillages", 1, 10, 245, 200, 200, 200);
    } else {
        lcd_draw_str("Mode: Aiguillages", 1, 10, 230, 0, 255, 255);
        lcd_draw_str("Joy: Navigation | Centre: Vitesse", 1, 10, 245, 200, 200, 200);
    }
}

// Dessiner l'écran de configuration satellites
void draw_config_screen(void) {
    char buffer[50];

    // Effacer l'écran (fond noir)
    lcd_draw_background(0, 0, 0);

    // Titre
    lcd_draw_str("Configuration Satellites", 1, 10, 10, 255, 255, 255);

    // Afficher les 6 satellites
    for (int i = 0; i < 6; i++) {
        int y_pos = 50 + i * 35;

        // Nom du satellite
        sprintf(buffer, "Sat %d:", i + 1);

        // Couleur selon la sélection
        if (i == current_satellite) {
            lcd_draw_str(buffer, 1, 10, y_pos, 0, 255, 0); // Vert si sélectionné
        } else {
            lcd_draw_str(buffer, 1, 10, y_pos, 255, 255, 255); // Blanc sinon
        }

        // Coordonnées X
        sprintf(buffer, "X:%d", satellites[i].x);
        if (i == current_satellite && current_axis == 0 && config_mode) {
            lcd_draw_str(buffer, 1, 100, y_pos, 255, 255, 0); // Jaune si en cours de modification
        } else {
            lcd_draw_str(buffer, 1, 100, y_pos, 255, 255, 255);
        }

        // Coordonnées Y
        sprintf(buffer, "Y:%d", satellites[i].y);
        if (i == current_satellite && current_axis == 1 && config_mode) {
            lcd_draw_str(buffer, 1, 150, y_pos, 255, 255, 0); // Jaune si en cours de modification
        } else {
            lcd_draw_str(buffer, 1, 150, y_pos, 255, 255, 255);
        }
    }

    // Bouton pour retourner à l'accueil
    lcd_draw_str("Bouton B: Retour Accueil", 1, 10, 260, 0, 255, 255);

    // Instructions en bas
    if (config_mode) {
        lcd_draw_str("Mode: Modification", 1, 10, 280, 255, 255, 0);
        lcd_draw_str("Joystick: +/- | Centre: Valider", 1, 10, 295, 200, 200, 200);
    } else {
        lcd_draw_str("Mode: Navigation", 1, 10, 280, 0, 255, 255);
        lcd_draw_str("Joystick: Navigation | Centre: Modifier", 1, 10, 295, 200, 200, 200);
    }
}

// Traitement de la navigation pour la page CAN
void handle_can_navigation(void) {
    static int last_joy_x = 0, last_joy_y = 0, last_joy_center = 0;

    int joy_x = read_joystick_x();
    int joy_y = read_joystick_y();
    int joy_center = read_joystick_center();

    if (vitesse_mode) {
        // Mode vitesse
        if (joy_y == 1 && last_joy_y != 1) {
            vitesse = (vitesse < 100) ? vitesse + 5 : 100;
            draw_can_screen();
        }
        if (joy_y == -1 && last_joy_y != -1) {
            vitesse = (vitesse > 0) ? vitesse - 5 : 0;
            draw_can_screen();
        }
    } else {
        // Mode aiguillages
        if (joy_y == 1 && last_joy_y != 1) {
            current_aiguillage = (current_aiguillage > 0) ? current_aiguillage - 1 : 14;
            draw_can_screen();
        }
        if (joy_y == -1 && last_joy_y != -1) {
            current_aiguillage = (current_aiguillage < 14) ? current_aiguillage + 1 : 0;
            draw_can_screen();
        }
        if (joy_x != 0 && last_joy_x == 0) {
            // Basculer l'état de l'aiguillage sélectionné
            aiguillages[current_aiguillage] = !aiguillages[current_aiguillage];
            draw_can_screen();
        }
    }

    if (joy_center == 1 && last_joy_center != 1) {
        // Basculer entre mode aiguillages et vitesse
        vitesse_mode = !vitesse_mode;
        draw_can_screen();
    }

    last_joy_x = joy_x;
    last_joy_y = joy_y;
    last_joy_center = joy_center;
}

// Traitement de la navigation pour la page satellites
void handle_satellite_navigation(void) {
    static int last_joy_x = 0, last_joy_y = 0, last_joy_center = 0;

    int joy_x = read_joystick_x();
    int joy_y = read_joystick_y();
    int joy_center = read_joystick_center();

    if (joy_y == 1 && last_joy_y != 1) {
        if (!config_mode) {
            // Navigation entre satellites
            current_satellite = (current_satellite > 0) ? current_satellite - 1 : 5;
            draw_config_screen();
        } else {
            // Modification de la valeur
            if (current_axis == 0) {
                satellites[current_satellite].x++;
            } else {
                satellites[current_satellite].y++;
            }
            draw_config_screen();
        }
    }

    if (joy_y == -1 && last_joy_y != -1) {
        if (!config_mode) {
            // Navigation entre satellites
            current_satellite = (current_satellite < 5) ? current_satellite + 1 : 0;
            draw_config_screen();
        } else {
            // Modification de la valeur
            if (current_axis == 0) {
                satellites[current_satellite].x--;
            } else {
                satellites[current_satellite].y--;
            }
            draw_config_screen();
        }
    }

    if (joy_x != 0 && last_joy_x == 0) {
        if (config_mode) {
            // Basculer entre X et Y
            current_axis = (current_axis == 0) ? 1 : 0;
            draw_config_screen();
        }
    }

    if (joy_center == 1 && last_joy_center != 1) {
        // Basculer entre mode navigation et modification
        config_mode = !config_mode;
        if (!config_mode) {
            current_axis = 0; // Remettre à X par défaut
        }
        draw_config_screen();
    }

    last_joy_x = joy_x;
    last_joy_y = joy_y;
    last_joy_center = joy_center;
}

// Traitement général de la navigation
void handle_navigation(void) {
    if (current_page == PAGE_HOME_CAN) {
        handle_can_navigation();
    } else {
        handle_satellite_navigation();
    }
}

// Gestionnaire d'interruptions pour les boutons
void EINT3_IRQHandler(void) {
    if(LPC_GPIOINT->IO0IntStatR & BTN_B_PIN) {
        LPC_GPIOINT->IO0IntClr = BTN_B_PIN;

        if (current_page == PAGE_HOME_CAN) {
            // Bouton B sur page CAN : Aller à la config satellites
            current_page = PAGE_CONFIG_SATELLITES;
            config_mode = 0; // Reset du mode config
            current_axis = 0;
            draw_current_screen();
        } else {
            // Bouton B sur page satellites : Retour accueil
            current_page = PAGE_HOME_CAN;
            draw_current_screen();
        }
    }
    else if(LPC_GPIOINT->IO2IntStatR & BTN_A_PIN) {
        LPC_GPIOINT->IO2IntClr = BTN_A_PIN;

        if (current_page == PAGE_HOME_CAN) {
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
    // Afficher un message de confirmation
    lcd_draw_rectangle(0, 100, 0, 50, 190, 100, 150); // Rectangle vert de fond
    lcd_draw_str("Message CAN", 1, 60, 110, 255, 255, 255);
    lcd_draw_str("Envoye!", 1, 80, 125, 255, 255, 255);

    // Ici vous ajouterez le code pour envoyer le message CAN
    // avec les valeurs des aiguillages[] et vitesse

    // Attendre un peu puis redessiner l'écran
    for(volatile int i = 0; i < 1000000; i++);
    draw_current_screen();
}

// Sauvegarder la configuration
void save_configuration(void) {
    // Afficher un message de confirmation
    lcd_draw_rectangle(50, 50, 50, 60, 180, 100, 150); // Rectangle de fond
    lcd_draw_str("Configuration", 1, 70, 110, 255, 255, 255);
    lcd_draw_str("Sauvegardee!", 1, 80, 125, 0, 255, 0);

    // Ici vous pourriez ajouter le code pour sauvegarder en EEPROM

    // Attendre un peu puis redessiner l'écran
    for(volatile int i = 0; i < 1000000; i++);
    draw_current_screen();
}

// Fonction pour obtenir les coordonnées d'un satellite
SatelliteConfig get_satellite_config(int satellite_index) {
    if (satellite_index >= 0 && satellite_index < 6) {
        return satellites[satellite_index];
    }
    SatelliteConfig empty = {0, 0};
    return empty;
}

// Fonction pour obtenir l'état d'un aiguillage
int get_aiguillage_state(int aiguillage_index) {
    if (aiguillage_index >= 0 && aiguillage_index < 15) {
        return aiguillages[aiguillage_index];
    }
    return 0;
}

// Fonction pour obtenir la vitesse
int get_vitesse(void) {
    return vitesse;
}

// Boucle principale du GUI
void gui_main_loop(void) {
    while(1) {
        handle_navigation();
        // Petit délai pour éviter les lectures trop rapides
        for(volatile int i = 0; i < 50000; i++);
    }
}
