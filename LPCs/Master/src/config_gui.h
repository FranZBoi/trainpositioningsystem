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
#define COLOR_ORANGE    0xFC00
#define COLOR_CYAN      0x07FF
#define COLOR_MAGENTA   0xF81F

// Dimensions de l'écran
#define SCREEN_WIDTH    240
#define SCREEN_HEIGHT   320

// Layout principal
#define MARGIN_LEFT     10
#define MARGIN_RIGHT    10
#define MARGIN_TOP      10
#define MARGIN_BOTTOM   10
#define LINE_HEIGHT     20
#define SECTION_SPACING 10

// Zones de texte principales
#define TITLE_Y         MARGIN_TOP
#define CONTENT_START_Y (TITLE_Y + LINE_HEIGHT + SECTION_SPACING)

// Zone d'état (mode actuel)
#define STATUS_ZONE_X   MARGIN_LEFT
#define STATUS_ZONE_Y   (SCREEN_HEIGHT - 80)
#define STATUS_ZONE_W   (SCREEN_WIDTH - MARGIN_LEFT - MARGIN_RIGHT)
#define STATUS_ZONE_H   20

// Page CAN - Layout
#define CAN_AIGUILLAGE_COLS        3
#define CAN_AIGUILLAGE_ROWS        5
#define CAN_AIGUILLAGE_START_X     MARGIN_LEFT
#define CAN_AIGUILLAGE_START_Y     CONTENT_START_Y
#define CAN_AIGUILLAGE_COL_WIDTH   70
#define CAN_AIGUILLAGE_ROW_HEIGHT  25
#define CAN_VITESSE_Y              (CAN_AIGUILLAGE_START_Y + (CAN_AIGUILLAGE_ROWS * CAN_AIGUILLAGE_ROW_HEIGHT) + SECTION_SPACING)
#define CAN_BUTTONS_Y              (CAN_VITESSE_Y + LINE_HEIGHT + SECTION_SPACING)

// Page Satellites - Layout
#define SAT_INCREMENT_Y            (CONTENT_START_Y + LINE_HEIGHT)
#define SAT_LIST_START_Y           (SAT_INCREMENT_Y + LINE_HEIGHT + SECTION_SPACING)
#define SAT_ROW_HEIGHT             30
#define SAT_NAME_X                 MARGIN_LEFT
#define SAT_COORD_X_X              80
#define SAT_COORD_Y_X              150
#define SAT_BUTTONS_Y              (SAT_LIST_START_Y + (MAX_SATELLITES * SAT_ROW_HEIGHT) + SECTION_SPACING)

// Macros pour les positions utilisées dans draw_mode_status()
#define STATUS_MODE_X              STATUS_ZONE_X
#define STATUS_MODE_Y_SELECTED     STATUS_ZONE_Y
#define STATUS_MODE_Y_NORMAL       (STATUS_ZONE_Y + LINE_HEIGHT)

// Macros pour les positions utilisées dans les messages de confirmation
#define CONFIRM_RECT_R             50
#define CONFIRM_RECT_G             100
#define CONFIRM_RECT_B             50
#define CONFIRM_RECT_X1            60
#define CONFIRM_RECT_X2            180
#define CONFIRM_RECT_Y1            100
#define CONFIRM_RECT_Y2            150
#define CONFIRM_TEXT_X             70
#define CONFIRM_TEXT_Y1            110
#define CONFIRM_TEXT_Y2            125

// Macros pour les positions utilisées dans save_configuration()
#define SAVE_RECT_R                50
#define SAVE_RECT_G                50
#define SAVE_RECT_B                50
#define SAVE_RECT_X1               60
#define SAVE_RECT_X2               180
#define SAVE_RECT_Y1               100
#define SAVE_RECT_Y2               150
#define SAVE_TEXT_X1               70
#define SAVE_TEXT_X2               80
#define SAVE_TEXT_Y1               110
#define SAVE_TEXT_Y2               125

// Macros pour les couleurs des textes
#define TEXT_COLOR_WHITE_R         255
#define TEXT_COLOR_WHITE_G         255
#define TEXT_COLOR_WHITE_B         255
#define TEXT_COLOR_YELLOW_R        255
#define TEXT_COLOR_YELLOW_G        255
#define TEXT_COLOR_YELLOW_B        0
#define TEXT_COLOR_CYAN_R          0
#define TEXT_COLOR_CYAN_G          255
#define TEXT_COLOR_CYAN_B          255
#define TEXT_COLOR_GREEN_R         0
#define TEXT_COLOR_GREEN_G         255
#define TEXT_COLOR_GREEN_B         0
#define TEXT_COLOR_RED_R           255
#define TEXT_COLOR_RED_G           0
#define TEXT_COLOR_RED_B           0
#define TEXT_COLOR_MAGENTA_R       255
#define TEXT_COLOR_MAGENTA_G       0
#define TEXT_COLOR_MAGENTA_B       255

// Macros pour les couleurs de fond (clear_status_zone)
#define BACKGROUND_COLOR_R         0
#define BACKGROUND_COLOR_G         0
#define BACKGROUND_COLOR_B         0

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

// Switch bit positions (MyLab2 HESGE)
#define SW0_BIT (1 << 0)
#define SW1_BIT (1 << 1)
#define SW2_BIT (1 << 2)
#define SW3_BIT (1 << 3)

// Macros for switch inputs
#define IS_SW_ZERO()    ((LPC_GPIO2->FIOPIN) & SW0_BIT)
#define IS_SW_ONE()     ((LPC_GPIO2->FIOPIN) & SW1_BIT)
#define IS_SW_TWO()     ((LPC_GPIO2->FIOPIN) & SW2_BIT)
#define IS_SW_THREE()   ((LPC_GPIO2->FIOPIN) & SW3_BIT)

// Constantes
#define MAX_SATELLITES      6
#define MAX_AIGUILLAGES     15
#define DEFAULT_VITESSE     50
#define MIN_VITESSE         0
#define MAX_VITESSE         100
#define VITESSE_STEP        5

// Délais d'affichage
#define CONFIRMATION_DELAY  1000000

// Énumération des pages
typedef enum {
    PAGE_HOME_CAN = 0,
    PAGE_CONFIG_SATELLITES = 1
} PageType;

// États des aiguillages
typedef enum {
    AIGUILLAGE_FERME = 0,
    AIGUILLAGE_OUVERT = 1
} AiguillageState;

// Énumération des id des incréments pour les satellites
typedef enum {
	DEFAULT_INCREMENT = 0,
    INCREMENT_1,
    INCREMENT_5,
    INCREMENT_10,
    INCREMENT_100,
    INCREMENT_COUNT // Pour avoir la taille
} IncrementType;

// Tableau des valeurs associées
static const float increment_values[INCREMENT_COUNT] = {
    [DEFAULT_INCREMENT] = 0.5f,
    [INCREMENT_1]   = 1.0f,
    [INCREMENT_5]   = 5.0f,
    [INCREMENT_10]  = 10.0f,
    [INCREMENT_100] = 100.0f
};

// Structure pour les coordonnées des satellites (en float pour 0.5)
typedef struct {
    float x;
    float y;
} SatelliteConfig;

// Structure pour l'état de la page CAN
typedef struct {
    AiguillageState aiguillages[MAX_AIGUILLAGES];
    int vitesse;
    int current_aiguillage;
    int vitesse_mode;  // 0 = aiguillages, 1 = vitesse
    int vitesse_modified; // 1 si vitesse modifiée depuis dernier envoi
} CanPageState;

// Structure pour l'état de la page satellites
typedef struct {
    SatelliteConfig satellites[MAX_SATELLITES];
    int current_satellite;
    int current_axis;      // 0 = X, 1 = Y
    int config_mode;       // 0 = navigation, 1 = modification
    IncrementType increment_type;
    int config_modified;   // 1 si configuration modifiée
} SatellitePageState;

// Structure globale de l'état du GUI
typedef struct {
    PageType current_page;
    CanPageState can_state;
    SatellitePageState satellite_state;
} GuiState;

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

// Fonctions pour les switchs
IncrementType read_increment_switches(void);
float get_increment_value(IncrementType type);

// Fonctions utilitaires d'affichage
void clear_status_zone(void);
void clear_instructions_zone(void);
void draw_mode_status(const char* mode, int is_selected);
void draw_instructions(const char* line1, const char* line2);
void draw_aiguillage_state(int aiguillage_num, AiguillageState state, int is_selected, int x, int y);

// Fonctions pour les boutons
void set_btn_interruption(void);
void EINT3_IRQHandler(void);

// Fonctions CAN
void send_can_message(void);
AiguillageState get_aiguillage_state(int aiguillage_index);
int get_vitesse(void);

// Fonctions de configuration satellites
void save_configuration(void);
SatelliteConfig get_satellite_config(int satellite_index);

// Fonctions utilitaires
const char* get_aiguillage_text(AiguillageState state);
void get_aiguillage_color(AiguillageState state, int is_selected, int* r, int* g, int* b);

#endif /* CONFIG_GUI_H_ */
