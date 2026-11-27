#include "lang.h"

static Lang current = LANG_PT;

static const char *const NAMES[LANG_COUNT] = {"PORTUGUÊS", "ENGLISH", "ESPAÑOL"};

static const char *const STR[STR_COUNT][LANG_COUNT] = {
    //                    PT                       EN                      ES
    [STR_DECK_MAJOR]  = {"MAIORES",              "MAJOR",                "MAYORES"},
    [STR_DECK_MINOR]  = {"MENORES",              "MINOR",                "MENORES"},
    [STR_HDR_MAJOR]   = {"ARCANOS MAIORES",      "MAJOR ARCANA",         "ARCANOS MAYORES"},
    [STR_HDR_MINOR]   = {"ARCANOS MENORES",      "MINOR ARCANA",         "ARCANOS MENORES"},
    [STR_BAR_SELECT]  = {"A SELECIONAR",         "A SELECT",             "A SELECCIONAR"},
    [STR_BAR_BACK]    = {"B/Y VOLTAR",           "B/Y BACK",             "B/Y VOLVER"},
    [STR_BAR_SECTION] = {"L/R SELEÇÃO",          "L/R SECTION",          "L/R SELECCIÓN"},
    [STR_AMBIENT]     = {"AMBIENTE",             "AMBIENT",              "AMBIENTE"},
    [STR_HARSH]       = {"HARSH NOISE",          "HARSH NOISE",          "HARSH NOISE"},
    [STR_STOPPED]     = {"PARADO",               "STOPPED",              "DETENIDO"},
    [STR_TAP_START]   = {"TOQUE OU PRESSIONE A", "TOUCH OR PRESS A",     "TOCA O PULSA A"},
    [STR_LANGUAGE]    = {"IDIOMA",               "LANGUAGE",             "IDIOMA"},
    [STR_HINT_SELECT] = {"SELECT: IDIOMA E VOLUME", "SELECT: LANGUAGE/VOLUME", "SELECT: IDIOMA Y VOLUMEN"},
    [STR_NO_AUDIO]    = {"SEM ÁUDIO: DSP FIRMWARE", "NO AUDIO: DSP FIRMWARE", "SIN AUDIO: DSP FIRMWARE"},
    [STR_VOLUME] = {"VOLUME", "VOLUME", "VOLUMEN"},
    [STR_VOL_NORMAL] = {"NORMAL", "NORMAL", "NORMAL"},
    [STR_VOL_HIGH] = {"ALTO", "HIGH", "ALTO"},
    [STR_VOL_MAX] = {"MÁXIMO", "MAX", "MÁXIMO"},
    [STR_CLOSE] = {"FECHAR", "CLOSE", "CERRAR"},
    [STR_NEXT] = {"MAIS", "MORE", "MÁS"},
    [STR_H_TABLE] = {"CONTROLES: MESA", "CONTROLS: TABLE", "CONTROLES: MESA"},
    [STR_H_CARDS] = {"MENU DE CARTAS", "CARD MENU", "MENÚ DE CARTAS"},
    [STR_H_TOUCH] = {"TOQUE", "TOUCH", "TOCAR"},
    [STR_H_DRAG] = {"ARRASTE", "DRAG", "DESLIZA"},
    [STR_H1] = {"DECKS E CARTAS", "DECKS AND CARDS", "MAZOS Y CARTAS"},
    [STR_H2] = {"ESCOLHER CARTA", "CHOOSE A CARD", "ELEGIR CARTA"},
    [STR_H3] = {"TOCAR / PARAR", "PLAY / STOP", "SONAR / PARAR"},
    [STR_H4] = {"PARAR O SOM", "STOP THE SOUND", "PARAR EL SONIDO"},
    [STR_H5] = {"DAR MAIORES / MENORES", "DEAL MAJOR / MINOR", "DAR MAYORES / MENORES"},
    [STR_H6] = {"TODAS AS CARTAS", "ALL THE CARDS", "TODAS LAS CARTAS"},
    [STR_H7] = {"RECOLHER TUDO", "RESET THE TABLE", "RECOGER TODO"},
    [STR_H8] = {"IDIOMA E VOLUME", "LANGUAGE AND VOLUME", "IDIOMA Y VOLUMEN"},
    [STR_H9] = {"SAIR", "EXIT", "SALIR"},
    [STR_M1] = {"NAVEGAR", "MOVE", "NAVEGAR"},
    [STR_M2] = {"TOCAR / PARAR", "PLAY / STOP", "SONAR / PARAR"},
    [STR_M3] = {"PULAR MAIORES / MENORES", "JUMP MAJOR / MINOR", "IR A MAYORES / MENORES"},
    [STR_M4] = {"VOLTAR PARA A MESA", "BACK TO THE TABLE", "VOLVER A LA MESA"},
    [STR_M5] = {"ROLAR A LISTA", "SCROLL THE LIST", "MOVER LA LISTA"},
};

void lang_set(Lang l) { if ((int)l >= 0 && l < LANG_COUNT) current = l; }
Lang lang_get(void) { return current; }
const char *lang_name(Lang l) { return ((int)l >= 0 && l < LANG_COUNT) ? NAMES[l] : ""; }
const char *tr(StrId id) { return ((int)id >= 0 && id < STR_COUNT) ? STR[id][current] : ""; }
