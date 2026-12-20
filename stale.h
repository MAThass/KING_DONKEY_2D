
#define SCENA 0 //startowa 0-menu 1-level1 2-leve2 3-level3

#define SCREEN_WIDTH	800
#define SCREEN_HEIGHT	700
#define MENU_TITLE_HEIGHT 0.3*650//200
#define WYSOKOSC_RAMKI 100
#define DLUGOSC_TEKSTU 150

#define FPS 100
#define GRAWITACJA 1
#define GRAVITY_SPEED 5



#define GRUBOSC_PLATFORMY 20
#define PODZIAL_MAPY 50

#define START_BORDERX 125
#define START_BORDERY 550

#define SPEED 4
#define JUMP_SPEED 2
#define JUMP_HEIGHT 50 

#define BONUS_LEVEL_VALUE 5000
#define BONUS_TROPHY_VALUE 500
#define BONUS_BARREL_VALUE 100
#define BONUS_DIPLAY_TIME 1 //seconds
#define TROPHY_WIDTH_HEIGHT 25

#define HEARTS_POSX 25 
#define HEARTS_POSY 120
#define HEARTS_WIDTH 24

#define PLAYER_MAX_HEARTS 3

#define PLAYER_ANIMATION_SPEED 150
#define PLAYER_ANIMATION_ON_LADDER_SPEED 1000
#define PLAYER_FRAMES 2

#define PLAYER_WIDTH 34
#define PLAYER_HEIGHT 50
#define PLAYER_LEVEL1_START_POSX 160
#define PLAYER_LEVEL1_START_POSY 650-PLAYER_HEIGHT/2 //100 - pokazanie wygranej

#define DONKEY_PUSH_DELAY 0.2
#define DELAY_FACTOR 83

#define BARREL_ANIMATION_SPEED 150
#define BARREL_FRAMES 4

#define BARREL_SPEED 3
#define BARREL_SPAWN_TIME 3
#define NUMBER_OF_BARRELS 6 

#define BARREL_WIDTH_HEIHGT 24
#define BARREL_LEVEL1_START_POSX 610
#define BARREL_LEVEL1_START_POSY 250 - BARREL_WIDTH_HEIHGT /2


#define PRINCESS_LEVEL1_START_POSX 480
#define PRINCESS_LEVEL1_START_POSY 135


#define DONKEY_LEVEL1_START_POSX 630
#define DONKEY_LEVEL1_START_POSY 210

#define NAME_LENGHT 50
#define NUM_OF_PLAYERS_ON_PAGE 10
#define DISTANCE_PLAYERS_RESULTS 30

enum Sceny {
	Menu,
	Level1,
	Level2,
	Level3,
	Lista_wynikow
};

enum struktury
{
	pustka, //0
	platforma, //1
	drabina, //2
	platforma_nie_dla_beczek,//3
	obszar_zwyciestwa, //4
	puchar //5
};

enum direction
{
	left,
	right
};





