#include <stdio.h>
#include <string.h>

// Color codes for ANSI terminal
#define COLOR_BLACK   0
#define COLOR_RED     1
#define COLOR_GREEN   2
#define COLOR_YELLOW  3
#define COLOR_BLUE    4
#define COLOR_MAGENTA 5
#define COLOR_CYAN    6
#define COLOR_WHITE   7

// Symbol types
#define SYMBOL_DOT     0
#define SYMBOL_STAR    1
#define SYMBOL_HASH    2
#define SYMBOL_PLUS    3
#define SYMBOL_MINUS   4
#define SYMBOL_EQUAL   5
#define SYMBOL_SLASH   6
#define SYMBOL_BACK    7



typedef struct Pixel{
    unsigned char visible:1;
    unsigned char color:3;
    unsigned char background:1;
    unsigned char symbol:3;
} Pixel;



// 0111 1110
unsigned char board[24][24] = {

{0,0,0,0,0,0,0,0,0x4F,0x4F,0x4F,0x4F,0x4F,0x4F,0x4F,0x4F,0x4F,0x4F,0x4F,0,0,0,0,0},

{0,0,0,0,0,0,0x4F,0x4F,0x4F,0x4F,0x4F,0x4F,0x4F,0x4F,0x4F,0x4F,0x4F,0x4F,0x4F,0x4F,0,0,0,0},

{0,0,0,0,0xCF,0xCF,0xCF,0,0,0,0,0,0,0,0,0,0,0,0,0xAF,0xAF,0xAF,0,0},

{0},
{0},

{0,0,0,0,0,0x7D,0x7D,0x7D,0x7D,0x7D,0x7D,0x7D,0x7D,0x7D,0x7D,0x7D,0x7D,0x7D,0,0,0,0,0,0},

{0,0,0,0,0xAF,0,0,0,0,0,0,0,0,0,0,0,0,0,0xCF,0,0,0,0,0},

{0,0,0,0xAF,0,0,0,0,0,0x49,0x49,0x49,0x49,0x49,0,0,0,0,0,0xCF,0,0,0,0},

{0,0,0xAF,0,0,0,0,0,0x49,0,0,0,0,0,0x49,0,0,0,0,0,0xCF,0,0,0},

{0,0,0xAF,0,0,0,0,0x49,0,0,0x23,0x23,0,0,0,0x49,0,0,0,0,0xCF,0,0,0},

{0,0,0xAF,0,0,0,0,0x49,0,0,0,0,0,0,0,0x49,0,0,0,0,0xCF,0,0,0},

{0,0,0,0xAF,0,0,0,0,0x49,0x49,0x49,0x49,0x49,0x49,0x49,0,0,0,0,0xCF,0,0,0,0},

{0,0,0,0,0x7B,0,0,0,0,0,0,0,0,0,0,0,0,0,0x7B,0,0,0,0,0},

{0,0,0,0,0,0x7B,0x7B,0x7B,0x7B,0x7B,0x7B,0x7B,0x7B,0x7B,0x7B,0x7B,0x7B,0x7B,0,0,0,0,0,0},

{0},
{0},
{0},
{0},
{0},
{0},
{0},
{0},
{0},
{0}

};

const char* get_color_code(int color) {
    switch(color) {
        case COLOR_BLACK:   return "30";
        case COLOR_RED:     return "31";
        case COLOR_GREEN:   return "32";
        case COLOR_YELLOW:  return "33";
        case COLOR_BLUE:    return "34";
        case COLOR_MAGENTA: return "35";
        case COLOR_CYAN:    return "36";
        case COLOR_WHITE:   return "37";
        default:            return "37";
    }
}

// Function to get symbol character
char get_symbol(int symbol_type) {
    switch(symbol_type) {
        case SYMBOL_DOT:    return '.';
        case SYMBOL_STAR:   return '*';
        case SYMBOL_HASH:   return '#';
        case SYMBOL_PLUS:   return '+';
        case SYMBOL_MINUS:  return '-';
        case SYMBOL_EQUAL:  return '=';
        case SYMBOL_SLASH:  return '/';
        case SYMBOL_BACK:   return '\\';
        default:            return '?';
    }
}


void eye(){

    for(int i = 0; i < 24; i++){
        for(int j = 0;j < 24; j++){
            //unsigned char value = board[i][j];
            Pixel *p = (Pixel *)&board[i][j];

            if(p->visible == 0){
                printf(" ");
            } else{
                const char* color = get_color_code(p->color);
                char symbol = get_symbol(p->symbol);
                // background: 1 = 7 (reverse), 0 = normal (no code needed)
                if (p->background) {
                    printf("\033[7;%sm%c\033[0m", color, symbol);
                } else {
                    printf("\033[%sm%c\033[0m", color, symbol);
                }
            }   
        }
        printf("\n");
    }
}

int main(){

    eye();

    return 0;
}