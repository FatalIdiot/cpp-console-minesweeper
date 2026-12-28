#define STRINGIFY_IMPL(x) #x
#define STRINGIFY(x) STRINGIFY_IMPL(x)

#define CHAR_FLAG 213
#define CHAR_BLOCK 219
#define CHAR_MINE 233
#define CHAR_DOT 249

#define COLOR_BLACK 30
#define COLOR_RED 31
#define COLOR_GREEN 32
#define COLOR_YELLOW 33
#define COLOR_BLUE 34
#define COLOR_WHITE 37
#define COLOR_CURSOR 33;103
#define COLOR(color) "\033[" STRINGIFY(color) "m"
#define COLOR_RESET "\033[0;0m"