#include "font.h"
#include <citro2d.h>
#include <string.h>

// 5 linhas de 3 bits (bit 2 = coluna esquerda)
#define G(a, b, c, d, e) {a, b, c, d, e}
static const unsigned char GL_A[26][5] = {
    G(2,5,7,5,5), G(6,5,6,5,6), G(3,4,4,4,3), G(6,5,5,5,6), G(7,4,6,4,7), G(7,4,6,4,4),
    G(3,4,5,5,3), G(5,5,7,5,5), G(7,2,2,2,7), G(1,1,1,5,2), G(5,5,6,5,5), G(4,4,4,4,7),
    G(5,7,7,5,5), G(6,5,5,5,5), G(2,5,5,5,2), G(6,5,6,4,4), G(2,5,5,7,3), G(6,5,6,5,5),
    G(3,4,2,1,6), G(7,2,2,2,2), G(5,5,5,5,7), G(5,5,5,5,2), G(5,5,7,7,5), G(5,5,2,5,5),
    G(5,5,2,2,2), G(7,1,2,4,7)};
static const unsigned char GL_D[10][5] = {
    G(7,5,5,5,7), G(2,6,2,2,7), G(6,1,2,4,7), G(6,1,2,1,6), G(5,5,7,1,1),
    G(7,4,6,1,6), G(3,4,7,5,7), G(7,1,2,2,2), G(7,5,7,5,7), G(7,5,7,1,6)};

static const unsigned char *glyph(char ch, unsigned char *tmp) {
    if (ch >= 'a' && ch <= 'z') ch -= 32;
    if (ch >= 'A' && ch <= 'Z') return GL_A[ch - 'A'];
    if (ch >= '0' && ch <= '9') return GL_D[ch - '0'];
    memset(tmp, 0, 5);
    switch (ch) {
    case '-': tmp[2] = 7; return tmp;
    case '+': tmp[1] = 2; tmp[2] = 7; tmp[3] = 2; return tmp;
    case '.': tmp[4] = 2; return tmp;
    case ':': tmp[1] = 2; tmp[3] = 2; return tmp;
    case '!': tmp[0] = 2; tmp[1] = 2; tmp[2] = 2; tmp[4] = 2; return tmp;
    case '?': tmp[0] = 6; tmp[1] = 1; tmp[2] = 2; tmp[4] = 2; return tmp;
    case '/': tmp[0] = 1; tmp[1] = 1; tmp[2] = 2; tmp[3] = 4; tmp[4] = 4; return tmp;
    default:  return NULL;   // espaço e desconhecidos
    }
}

// marcas: linhas de 3 bits, mesmo formato das letras
enum { M_NONE, M_ACUTE, M_GRAVE, M_CIRC, M_TILDE, M_CEDILLA };
static const unsigned char MARKS[6][2] = {{0, 0}, {1, 2}, {4, 2}, {2, 5}, {3, 6}, {2, 6}};

// Lê a próxima letra (ASCII ou Latin-1 em UTF-8: 0xC3 xx) e devolve a letra base + a marca.
static char next_char(const char **ps, int *mark) {
    const unsigned char *s = (const unsigned char *)*ps;
    *mark = M_NONE;
    if (s[0] < 0x80) { *ps += 1; return (char)s[0]; }
    if (s[0] == 0xC3 && s[1]) {
        *ps += 2;
        unsigned char c = s[1];
        if (c >= 0xA0) c -= 0x20;                       // minúscula -> maiúscula
        switch (c) {
        case 0x80: *mark = M_GRAVE;   return 'A';
        case 0x81: *mark = M_ACUTE;   return 'A';
        case 0x82: *mark = M_CIRC;    return 'A';
        case 0x83: *mark = M_TILDE;   return 'A';
        case 0x87: *mark = M_CEDILLA; return 'C';
        case 0x89: *mark = M_ACUTE;   return 'E';
        case 0x8A: *mark = M_CIRC;    return 'E';
        case 0x8D: *mark = M_ACUTE;   return 'I';
        case 0x91: *mark = M_TILDE;   return 'N';
        case 0x93: *mark = M_ACUTE;   return 'O';
        case 0x94: *mark = M_CIRC;    return 'O';
        case 0x95: *mark = M_TILDE;   return 'O';
        case 0x9A: *mark = M_ACUTE;   return 'U';
        default:   return ' ';
        }
    }
    *ps += 1;
    while ((**ps & 0xC0) == 0x80) *ps += 1;             // pula o resto de uma sequência desconhecida
    return ' ';
}

int font_len(const char *s) {
    int n = 0, mark;
    while (*s) { next_char(&s, &mark); n++; }
    return n;
}

int font_width(const char *s, int scale) {
    int n = font_len(s);
    return n > 0 ? (n * 4 - 1) * scale : 0;
}

static void draw_rows(const unsigned char *g, int rows, float x, float y, int scale, u32 color) {
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < 3; c++)
            if (g[r] & (4 >> c))
                C2D_DrawRectSolid(x + c * scale, y + r * scale, 0.0f, (float)scale, (float)scale, color);
}

void font_draw(const char *s, float x, float y, int scale, u32 color) {
    unsigned char tmp[5];
    for (; *s; x += 4 * scale) {
        int mark;
        const unsigned char *g = glyph(next_char(&s, &mark), tmp);
        if (!g) continue;
        draw_rows(g, 5, x, y, scale, color);
        if (mark == M_CEDILLA)    draw_rows(MARKS[mark], 2, x, y + 5 * scale, scale, color);
        else if (mark != M_NONE)  draw_rows(MARKS[mark], 2, x, y - 3 * scale, scale, color);
    }
}

void font_draw_shadow(const char *s, float x, float y, int scale, u32 color, u32 shadow) {
    font_draw(s, x + scale, y + scale, scale, shadow);
    font_draw(s, x, y, scale, color);
}

void font_draw_centered(const char *s, float cx, float y, int scale, u32 color, u32 shadow) {
    font_draw_shadow(s, (float)(int)(cx - font_width(s, scale) * 0.5f), y, scale, color, shadow);
}
