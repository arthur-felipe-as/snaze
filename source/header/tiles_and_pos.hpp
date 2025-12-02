/// Represents basic line, columm position
struct Position{
    short lin, col;
};


/// Represents basic tiles on a maze
enum Tile{
    BLANK,
    WALL,
    SPAWN,
    INVISIBLE_WALL,
    SNAKE_HEAD,
    SNAKE_BODY,
    SNAKE_TAIL,
};