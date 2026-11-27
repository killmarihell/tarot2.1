#pragma once
// Fonte bitmap 3x5 desenhada com retângulos (visual pixelado, zero assets).
// Aceita A-Z (minúsculas viram maiúsculas), 0-9, espaço, '-', '.', ':', '/', '!', '?', '+'
// e, em UTF-8, as maiúsculas acentuadas de PT/ES: Á À Â Ã É Ê Í Ó Ô Õ Ú Ñ Ç.
// Cada pixel da fonte = 'scale' pixels da tela. Avanço por letra = 4*scale.
// Acentos são desenhados até 3 pixels de fonte ACIMA de y; a cedilha, 2 abaixo da letra.
#include <3ds.h>

int  font_len(const char *s);                  // número de letras (não de bytes)
int  font_width(const char *s, int scale);
void font_draw(const char *s, float x, float y, int scale, u32 color);
void font_draw_shadow(const char *s, float x, float y, int scale, u32 color, u32 shadow);
void font_draw_centered(const char *s, float cx, float y, int scale, u32 color, u32 shadow);
