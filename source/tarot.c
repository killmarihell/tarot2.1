#include "tarot.h"
#include <stdio.h>
#include "lang.h"

static const char *const MAJOR[LANG_COUNT][N_MAJOR] = {
    [LANG_PT] = {
        "O LOUCO", "O MAGO", "A SACERDOTISA", "A IMPERATRIZ", "O IMPERADOR", "O HIEROFANTE",
        "OS ENAMORADOS", "O CARRO", "A FORÇA", "O EREMITA", "A RODA DA FORTUNA", "A JUSTIÇA",
        "O ENFORCADO", "A MORTE", "A TEMPERANÇA", "O DIABO", "A TORRE", "A ESTRELA",
        "A LUA", "O SOL", "O JULGAMENTO", "O MUNDO"},
    [LANG_EN] = {
        "THE FOOL", "THE MAGICIAN", "THE HIGH PRIESTESS", "THE EMPRESS", "THE EMPEROR", "THE HIEROPHANT",
        "THE LOVERS", "THE CHARIOT", "STRENGTH", "THE HERMIT", "WHEEL OF FORTUNE", "JUSTICE",
        "THE HANGED MAN", "DEATH", "TEMPERANCE", "THE DEVIL", "THE TOWER", "THE STAR",
        "THE MOON", "THE SUN", "JUDGEMENT", "THE WORLD"},
    [LANG_ES] = {
        "EL LOCO", "EL MAGO", "LA SACERDOTISA", "LA EMPERATRIZ", "EL EMPERADOR", "EL HIEROFANTE",
        "LOS ENAMORADOS", "EL CARRO", "LA FUERZA", "EL ERMITAÑO", "LA RUEDA DE LA FORTUNA", "LA JUSTICIA",
        "EL COLGADO", "LA MUERTE", "LA TEMPLANZA", "EL DIABLO", "LA TORRE", "LA ESTRELLA",
        "LA LUNA", "EL SOL", "EL JUICIO", "EL MUNDO"}};
static const char *const ROMAN[N_MAJOR] = {"0", "I", "II", "III", "IV", "V", "VI", "VII", "VIII", "IX", "X",
    "XI", "XII", "XIII", "XIV", "XV", "XVI", "XVII", "XVIII", "XIX", "XX", "XXI"};
static const char *const RANK[LANG_COUNT][14] = {
    [LANG_PT] = {"ÁS", "DOIS", "TRÊS", "QUATRO", "CINCO", "SEIS", "SETE", "OITO",
                 "NOVE", "DEZ", "PAJEM", "CAVALEIRO", "RAINHA", "REI"},
    [LANG_EN] = {"ACE", "TWO", "THREE", "FOUR", "FIVE", "SIX", "SEVEN", "EIGHT",
                 "NINE", "TEN", "PAGE", "KNIGHT", "QUEEN", "KING"},
    [LANG_ES] = {"AS", "DOS", "TRES", "CUATRO", "CINCO", "SEIS", "SIETE", "OCHO",
                 "NUEVE", "DIEZ", "SOTA", "CABALLERO", "REINA", "REY"}};
static const char *const RANK_SHORT[LANG_COUNT][14] = {
    [LANG_PT] = {"ÁS", "2", "3", "4", "5", "6", "7", "8", "9", "10", "PAJEM", "CAV.", "RAINHA", "REI"},
    [LANG_EN] = {"ACE", "2", "3", "4", "5", "6", "7", "8", "9", "10", "PAGE", "KNIGHT", "QUEEN", "KING"},
    [LANG_ES] = {"AS", "2", "3", "4", "5", "6", "7", "8", "9", "10", "SOTA", "CAB.", "REINA", "REY"}};
static const char *const SUIT[LANG_COUNT][4] = {
    [LANG_PT] = {"PAUS", "COPAS", "ESPADAS", "OUROS"},
    [LANG_EN] = {"WANDS", "CUPS", "SWORDS", "PENTACLES"},
    [LANG_ES] = {"BASTOS", "COPAS", "ESPADAS", "OROS"}};
static const char *const OF[LANG_COUNT] = {"DE", "OF", "DE"};

const char *tarot_name(int id) {
    static char buf[48];
    if (id < 0 || id >= N_CARDS) return "";
    Lang l = lang_get();
    if (id < N_MAJOR) return MAJOR[l][id];
    int c = id - N_MAJOR;
    snprintf(buf, sizeof buf, "%s %s %s", RANK[l][c % 14], OF[l], SUIT[l][c / 14]);
    return buf;
}

const char *tarot_number(int id) {
    if (id < 0 || id >= N_CARDS) return "";
    if (id < N_MAJOR) return ROMAN[id];
    return RANK_SHORT[lang_get()][(id - N_MAJOR) % 14];
}
