#pragma once
// Textos da interface em três idiomas. A troca é imediata: tudo é relido a cada quadro.
typedef enum { LANG_PT, LANG_EN, LANG_ES, LANG_COUNT } Lang;

typedef enum {
    STR_DECK_MAJOR, STR_DECK_MINOR,        // rótulos dos decks (e contador do menu)
    STR_HDR_MAJOR, STR_HDR_MINOR,          // cabeçalhos do menu de cartas
    STR_BAR_SELECT, STR_BAR_BACK, STR_BAR_SECTION,
    STR_AMBIENT, STR_HARSH, STR_STOPPED,
    STR_TAP_START, STR_LANGUAGE, STR_HINT_SELECT, STR_NO_AUDIO,
    STR_VOLUME, STR_VOL_NORMAL, STR_VOL_HIGH, STR_VOL_MAX, STR_CLOSE,
    STR_NEXT, STR_H_TABLE, STR_H_CARDS, STR_H_TOUCH, STR_H_DRAG,
    STR_H1, STR_H2, STR_H3, STR_H4, STR_H5,
    STR_H6, STR_H7, STR_H8, STR_H9, STR_M1,
    STR_M2, STR_M3, STR_M4, STR_M5,
    STR_COUNT
} StrId;

void        lang_set(Lang l);
Lang        lang_get(void);
const char *lang_name(Lang l);             // nome do idioma no próprio idioma
const char *tr(StrId id);                  // UTF-8, MAIÚSCULAS
