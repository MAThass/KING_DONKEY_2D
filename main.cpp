#define _CRT_SECURE_NO_DEPRECATE

#define _USE_MATH_DEFINES
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <stdbool.h>
#include "stale.h"
//#include "zmienne.h"

extern "C" {
#include"./SDL2-2.0.10/include/SDL.h"
#include"./SDL2-2.0.10/include/SDL_main.h"
}

	struct COLORS {
		Uint32 czarny;
		Uint32 zielony;
		Uint32 czerwony;
		Uint32 niebieski;
	};

	struct FPS_CONTROL
	{
		int fps_poczatek;
		int fps_koniec;
		int roznica;
		float delay;
		int tick1, tick2, quit, frames;
		double deltaTime, worldTime, fpsTimer, fps;
	};

	/*struct DRABINY
	{
		int posX;
		int posY;
	};*/

	struct PLAYER
	{
		double posX_player;
		double posY_player;
		double velX_player;
		double velY_player;
		bool on_platform;
		bool on_laderr;
		bool is_jumpiing;
		bool is_falling;
		bool is_moving;
		bool win_level;
		bool kontynuuje;
		direction direction;
		int jump_status;
		int hearts;
		int points;
		int  draw_points_value;
		int draw_points_time;
		int bonus;
	};

	struct BARREL
	{
		double posX;
		double posY;
		double velX;
		double velY;
		direction direction;
		bool on_platform;
		double spawn_timer;
		bool exist;
		bool under_player;
	};

	struct DONKEY
	{
		bool push = false;
	};

	struct TROPHY
	{
		int posX;
		int posY;
		bool exist;
	};

	struct DATA
	{
		struktury map[SCREEN_HEIGHT / 50][SCREEN_WIDTH / 50];
		COLORS colors;
		FPS_CONTROL fps_control;
		//DRABINY drabiny;

		PLAYER Player;
		BARREL Barrel[NUMBER_OF_BARRELS];
		DONKEY Donkey;
		TROPHY Trophy;

		SDL_Event event;
		SDL_Surface* screen, * charset;
		SDL_Surface* napis_menu;
		SDL_Surface* levelI, * levelII, * levelIII;
		SDL_Surface* donkey, * donkey_push;
		SDL_Surface* barrel1, * barrel2, * barrel3, * barrel4;
		SDL_Surface* player_run_right1, * player_run_right2, * player_run_left1, * player_run_left2;
		SDL_Surface* player_ladder1, * player_ladder2, * player_jumpiing;
		SDL_Surface* princess, * heart, *trophy;
		SDL_Texture* scrtex;
		SDL_Window* window;
		SDL_Renderer* renderer;
		Sceny scena;
	};
	//dane

void init_variables(DATA *Dane) {
	//player
	{
		Dane->Player.posX_player = PLAYER_LEVEL1_START_POSX;
		Dane->Player.posY_player = PLAYER_LEVEL1_START_POSY;
		Dane->Player.velX_player = 0;
		Dane->Player.velY_player = 0;
		Dane->Player.on_platform = false;
		Dane->Player.on_laderr = false;
		Dane->Player.is_jumpiing = false;
		Dane->Player.is_falling = false;
		Dane->Player.is_moving = false;
		Dane->Player.win_level = false;
		Dane->Player.kontynuuje = false;
		Dane->Player.direction = right;
		Dane->Player.jump_status = 0;
		Dane->Player.hearts = PLAYER_MAX_HEARTS;
		Dane->Player.points = 0;
		Dane->Player.draw_points_value = 0;
		Dane->Player.draw_points_time = 0;
		Dane->Player.bonus;
	}
	//barrels
	{
		for (int i = 0; i < NUMBER_OF_BARRELS; i++)
		{
			Dane->Barrel[i].posX = BARREL_LEVEL1_START_POSX;
			Dane->Barrel[i].posY = BARREL_LEVEL1_START_POSY;
			Dane->Barrel[i].velX = 0;
			Dane->Barrel[i].velY = 0;
			Dane->Barrel[i].direction = left;
			Dane->Barrel[i].on_platform = true;
			Dane->Barrel[i].spawn_timer = 0;
			Dane->Barrel[i].exist = false;
			Dane->Barrel[i].under_player = false;
		}
	}
	//donkey
	{
		Dane->Donkey.push = false;
	}
	//scena
	{
		Dane->scena = (Sceny)SCENA;
	}
	{
		Dane->fps_control.quit = 0;
	}
}

void SdlCheck()
{
	if (SDL_Init(SDL_INIT_EVERYTHING) != 0) {
		printf("SDL_Init error: %s\n", SDL_GetError());
		exit(1);
		//return 1;
	}
}
void stworzenie_i_ustawienia_okna(DATA *Dane)
{
	int rc;
	rc = SDL_CreateWindowAndRenderer(SCREEN_WIDTH, SCREEN_HEIGHT, 0, &Dane->window, &Dane->renderer);

	if (rc != 0) {
		SDL_Quit();
		printf("SDL_CreateWindowAndRenderer error: %s\n", SDL_GetError());
		exit(1);
	};

	SDL_SetHint(SDL_HINT_RENDER_SCALE_QUALITY, "linear");
	SDL_RenderSetLogicalSize(Dane->renderer, SCREEN_WIDTH, SCREEN_HEIGHT);
	SDL_SetRenderDrawColor(Dane->renderer, 0, 0, 0, 255);

	SDL_SetWindowTitle(Dane->window, "King Donkey,Mateusz Formela 198016");


	Dane->screen = SDL_CreateRGBSurface(0, SCREEN_WIDTH, SCREEN_HEIGHT, 32,
		0x00FF0000, 0x0000FF00, 0x000000FF, 0xFF000000);

	Dane->scrtex = SDL_CreateTexture(Dane->renderer, SDL_PIXELFORMAT_ARGB8888,
		SDL_TEXTUREACCESS_STREAMING,
		SCREEN_WIDTH, SCREEN_HEIGHT);
}

void blad_zaladowania_grafiki(DATA* Dane)
{
	SDL_FreeSurface(Dane->charset);
	SDL_FreeSurface(Dane->screen);
	SDL_DestroyTexture(Dane->scrtex);
	SDL_DestroyWindow(Dane->window);
	SDL_DestroyRenderer(Dane->renderer);
	SDL_Quit();
	exit(1);
}
void ladowanie_grafik(DATA *Dane)
{
	Dane->charset = SDL_LoadBMP("./grafiki/cs8x8.bmp");
	if (Dane->charset == NULL) {
		printf("SDL_LoadBMP(cs8x8.bmp) error: %s\n", SDL_GetError());
		blad_zaladowania_grafiki(Dane);
	};
	SDL_SetColorKey(Dane->charset, true, 0x000000);

	Dane->napis_menu = SDL_LoadBMP("./grafiki/MENU.bmp");
	if (Dane->napis_menu == NULL) {
		printf("SDL_LoadBMP(MENU.bmp) error: %s\n", SDL_GetError());
		blad_zaladowania_grafiki(Dane);
	};

	//player
	{
		Dane->player_run_right1 = SDL_LoadBMP("./grafiki/player_run_right1.bmp");
		if (Dane->player_run_right1 == NULL) {
			blad_zaladowania_grafiki(Dane);
		};
		Dane->player_run_right2 = SDL_LoadBMP("./grafiki/player_run_right2.bmp");
		if (Dane->player_run_right2 == NULL) {
			printf("SDL_LoadBMP(player_run_right2.bmp) error: %s\n", SDL_GetError());
			blad_zaladowania_grafiki(Dane);
		};
		Dane->player_run_left1 = SDL_LoadBMP("./grafiki/player_run_left1.bmp");
		if (Dane->player_run_left1 == NULL) {
			printf("SDL_LoadBMP(player_run_left1.bmp) error: %s\n", SDL_GetError());
			blad_zaladowania_grafiki(Dane);
		};
		Dane->player_run_left2 = SDL_LoadBMP("./grafiki/player_run_left2.bmp");
		if (Dane->player_run_left2 == NULL) {
			printf("SDL_LoadBMP(player_run_left2.bmp) error: %s\n", SDL_GetError());
			blad_zaladowania_grafiki(Dane);
		};
		Dane->player_ladder1 = SDL_LoadBMP("./grafiki/player_ladder1.bmp");
		if (Dane->player_ladder1 == NULL) {
			printf("SDL_LoadBMP(player_ladder1.bmp) error: %s\n", SDL_GetError());
			blad_zaladowania_grafiki(Dane);
		};
		Dane->player_ladder2 = SDL_LoadBMP("./grafiki/player_ladder2.bmp");
		if (Dane->player_ladder2 == NULL) {
			printf("SDL_LoadBMP(player_ladder2.bmp) error: %s\n", SDL_GetError());
			blad_zaladowania_grafiki(Dane);
		};
		Dane->player_jumpiing = SDL_LoadBMP("./grafiki/player_jumpiing.bmp");
		if (Dane->player_jumpiing == NULL) {
			printf("SDL_LoadBMP(player_jumpiing.bmp) error: %s\n", SDL_GetError());
			blad_zaladowania_grafiki(Dane);
		};
	}

	//levels
	{
		Dane->levelI = SDL_LoadBMP("./grafiki/level1.bmp");
		if (Dane->levelI == NULL) {
			//printf("SDL_LoadBMP(level1_map.bmp) error: %s\n", SDL_GetError());
			printf("SDL_LoadBMP(level1.bmp) error: %s\n", SDL_GetError());
			blad_zaladowania_grafiki(Dane);
		};
		Dane->levelII = SDL_LoadBMP("./grafiki/level2.bmp");
		if (Dane->levelII == NULL) {
			//printf("SDL_LoadBMP(level1_map.bmp) error: %s\n", SDL_GetError());
			printf("SDL_LoadBMP(level2.bmp) error: %s\n", SDL_GetError());
			blad_zaladowania_grafiki(Dane);
		};
		Dane->levelIII = SDL_LoadBMP("./grafiki/level3.bmp");
		if (Dane->levelIII == NULL) {
			//printf("SDL_LoadBMP(level1_map.bmp) error: %s\n", SDL_GetError());
			printf("SDL_LoadBMP(level3.bmp) error: %s\n", SDL_GetError());
			blad_zaladowania_grafiki(Dane);
		};
	}

	Dane->princess = SDL_LoadBMP("./grafiki/princess.bmp");
	if (Dane->princess == NULL) {
		printf("SDL_LoadBMP(princess.bmp) error: %s\n", SDL_GetError());
		blad_zaladowania_grafiki(Dane);
	};

	///ddonkey
	{
		Dane->donkey = SDL_LoadBMP("./grafiki/donkey.bmp");
		if (Dane->donkey == NULL) {
			printf("SDL_LoadBMP(donkey.bmp) error: %s\n", SDL_GetError());
			blad_zaladowania_grafiki(Dane);
		};
		Dane->donkey_push = SDL_LoadBMP("./grafiki/donkey_push.bmp");
		if (Dane->donkey_push == NULL) {
			printf("SDL_LoadBMP(donkey_push.bmp) error: %s\n", SDL_GetError());
			blad_zaladowania_grafiki(Dane);
		};
	}

	//barrels
	{
		Dane->barrel1 = SDL_LoadBMP("./grafiki/barrel1.bmp");
		if (Dane->barrel1 == NULL) {
			printf("SDL_LoadBMP(barrel1.bmp) error: %s\n", SDL_GetError());
			blad_zaladowania_grafiki(Dane);
		};
		Dane->barrel2 = SDL_LoadBMP("./grafiki/barrel2.bmp");
		if (Dane->barrel2 == NULL) {
			printf("SDL_LoadBMP(barrel2.bmp) error: %s\n", SDL_GetError());
			blad_zaladowania_grafiki(Dane);
		};
		Dane->barrel3 = SDL_LoadBMP("./grafiki/barrel3.bmp");
		if (Dane->barrel3 == NULL) {
			printf("SDL_LoadBMP(barrel3.bmp) error: %s\n", SDL_GetError());
			blad_zaladowania_grafiki(Dane);
		};
		Dane->barrel4 = SDL_LoadBMP("./grafiki/barrel4.bmp");
		if (Dane->barrel4 == NULL) {
			printf("SDL_LoadBMP(barrel4.bmp) error: %s\n", SDL_GetError());
			blad_zaladowania_grafiki(Dane);
		};

		Dane->trophy = SDL_LoadBMP("./grafiki/trophy.bmp");
		if (Dane->trophy == NULL) {
			printf("SDL_LoadBMP(trophy.bmp) error: %s\n", SDL_GetError());
			blad_zaladowania_grafiki(Dane);
		};
	}

	Dane->heart = SDL_LoadBMP("./grafiki/heart.bmp");
	if (Dane->heart == NULL) {
		printf("SDL_LoadBMP(heart.bmp) error: %s\n", SDL_GetError());
		blad_zaladowania_grafiki(Dane);
	};
}

void refresh_screen(DATA *Dane) {
	SDL_UpdateTexture(Dane->scrtex, NULL, Dane->screen->pixels, Dane->screen->pitch);
	//		SDL_RenderClear(renderer);
	SDL_RenderCopy(Dane->renderer, Dane->scrtex, NULL, NULL);
	SDL_RenderPresent(Dane->renderer);
}
void set_colors(DATA *Dane) {
	Dane->colors.czarny = SDL_MapRGB(Dane->screen->format, 0x00, 0x00, 0x00);
	Dane->colors.zielony = SDL_MapRGB(Dane->screen->format, 0x00, 0xFF, 0x00);
	Dane->colors.czerwony = SDL_MapRGB(Dane->screen->format, 0xFF, 0x00, 0x00);
	Dane->colors.niebieski = SDL_MapRGB(Dane->screen->format, 0x11, 0x11, 0xCC);
	//colors.niebieski = SDL_MapRGB(screen->format, 0, 162, 232);
}


// obsluga stalych fps
void ticks_start(DATA *Dane) {
	Dane->fps_control.tick1 = SDL_GetTicks(); //tiki komputra zalezne od sprzetu
	Dane->fps_control.frames = 0; //klatki
	Dane->fps_control.fpsTimer = 0; // czas klatek na sekunde
	Dane->fps_control.fps = 0; //klatki na sekunde
	Dane->fps_control.quit = 0; //wyjscie
}
void fps_start(DATA *Dane)
{
	Dane->fps_control.fps_poczatek = clock();
	//printf("%f \n", 1);
	Dane->fps_control.tick2 = SDL_GetTicks();

	Dane->fps_control.deltaTime = (Dane->fps_control.tick2 - Dane->fps_control.tick1) * 0.001; // w tym momencie tick2-tick1 to czas w milisekundach,
	Dane->fps_control.tick1 = Dane->fps_control.tick2;				     // jaki uplyna≥ od ostatniego narysowania ekranu
	// deltaTime to ten sam czas w sekundach

	Dane->fps_control.worldTime += Dane->fps_control.deltaTime;

	Dane->fps_control.fpsTimer += Dane->fps_control.deltaTime;
	if (Dane->fps_control.fpsTimer > 0.5) {
		Dane->fps_control.fps = Dane->fps_control.frames * 2;
		Dane->fps_control.frames = 0;
		Dane->fps_control.fpsTimer -= 0.5;
	};

}
void fps_koniec(DATA *Dane)
{
	Dane->fps_control.frames++;

	Dane->fps_control.fps_koniec = clock();
	Dane->fps_control.roznica = Dane->fps_control.fps_poczatek - Dane->fps_control.fps_koniec;
	Dane->fps_control.delay = (1000.0 / FPS)- Dane->fps_control.roznica;
	if (Dane->fps_control.delay > 0)
	{
		SDL_Delay(Dane->fps_control.delay);
	}
}

void tworzenie_mapy(DATA *Dane,Sceny level)
{
	FILE* stan_mapy;
	int znak;
	if (level == Level1)
		if ((stan_mapy = fopen("maps/level1_map.txt", "r")) == NULL) {
			printf("fail to load         ");
			exit(2);
		}
	if (level == Level2)
		if ((stan_mapy = fopen("maps/level2_map.txt", "r")) == NULL) {
			printf("fail to load         ");
			exit(2);
		}
	if (level == Level3)
		if ((stan_mapy = fopen("maps/level3_map.txt", "r")) == NULL) {
			printf("fail to load         ");
			exit(2);
		}
	for (int wiersze = 0; wiersze < SCREEN_HEIGHT / PODZIAL_MAPY; wiersze++)
	{
		for (int kolumny = 0; kolumny < SCREEN_WIDTH / PODZIAL_MAPY; kolumny++)
		{
			znak = fgetc(stan_mapy) - '0';
			Dane->map[wiersze][kolumny] = (struktury)znak;
		}
		znak = fgetc(stan_mapy) - '0';
	}

	fclose(stan_mapy);
}

// narysowanie napisu txt na powierzchni screen, zaczynajπc od punktu (x, y)
// charset to bitmapa 128x128 zawierajπca znaki
// draw a text txt on surface screen, starting from the point (x, y)
// charset is a 128x128 bitmap containing character images
void DrawString(SDL_Surface *screen, int x, int y, const char *text,
                SDL_Surface *charset) {
	int px, py, c;
	SDL_Rect s, d;
	s.w = 8;
	s.h = 8;
	d.w = 8;
	d.h = 8;
	while(*text) {
		c = *text & 255;
		px = (c % 16) * 8;
		py = (c / 16) * 8;
		s.x = px;
		s.y = py;
		d.x = x;
		d.y = y;
		SDL_BlitSurface(charset, &s, screen, &d);
		x += 8;
		text++;
		};
	};
// narysowanie na ekranie screen powierzchni sprite w punkcie (x, y)
// (x, y) to punkt úrodka obrazka sprite na ekranie
// draw a surface sprite on a surface screen in point (x, y)
// (x, y) is the center of sprite on screen
void DrawSurface(SDL_Surface *screen, SDL_Surface *sprite, int x, int y) {
	SDL_Rect dest;
	dest.x = x - sprite->w / 2;
	dest.y = y - sprite->h / 2;
	dest.w = sprite->w;
	dest.h = sprite->h;
	SDL_BlitSurface(sprite, NULL, screen, &dest);
	};
// rysowanie pojedynczego pixela
// draw a single pixel
void DrawPixel(SDL_Surface *surface, int x, int y, Uint32 color) {
	int bpp = surface->format->BytesPerPixel;
	Uint8 *p = (Uint8 *)surface->pixels + y * surface->pitch + x * bpp;
	*(Uint32 *)p = color;
	};
// rysowanie linii o d≥ugoúci l w pionie (gdy dx = 0, dy = 1) 
// bπdü poziomie (gdy dx = 1, dy = 0)
// draw a vertical (when dx = 0, dy = 1) or horizontal (when dx = 1, dy = 0) line
void DrawLine(SDL_Surface *screen, int x, int y, int l, int dx, int dy, Uint32 color) {
	for(int i = 0; i < l; i++) {
		DrawPixel(screen, x, y, color);
		x += dx;
		y += dy;
		};
	};
// rysowanie prostokπta o d≥ugoúci bokÛw l i k
// draw a rectangle of size l by k
void DrawRectangle(SDL_Surface* screen, int x, int y, int l, int k,
	Uint32 outlineColor, Uint32 fillColor) {
	int i;
	DrawLine(screen, x, y, k, 0, 1, outlineColor);
	DrawLine(screen, x + l - 1, y, k, 0, 1, outlineColor);
	DrawLine(screen, x, y, l, 1, 0, outlineColor);
	DrawLine(screen, x, y + k - 1, l, 1, 0, outlineColor);
	for (i = y + 1; i < y + k - 1; i++)
		DrawLine(screen, x + 1, i, l - 2, 1, 0, fillColor);
};

void new_game(DATA *Dane)
{
	for (int i = 0; i < NUMBER_OF_BARRELS; i++)
	{
		Dane->Barrel[i].spawn_timer = 0;
		Dane->Barrel[i].posX = BARREL_LEVEL1_START_POSX;
		Dane->Barrel[i].posY = BARREL_LEVEL1_START_POSY;
		Dane->Barrel[i].velX = 0;
		Dane->Barrel[i].velY = 0;
		Dane->Barrel[i].direction = left;
		Dane->Barrel[i].exist = false;
		Dane->Barrel[i].on_platform = true;
	}
	Dane->fps_control.worldTime = 0;
	Dane->Player.hearts = PLAYER_MAX_HEARTS;
	Dane->Player.direction = right;
	Dane->Player.points = 0;
	Dane->Player.draw_points_time = 0;
	Dane->Player.draw_points_value = 0;
	Dane->Player.bonus = 0;
	Dane->Player.posX_player = PLAYER_LEVEL1_START_POSX;
	Dane->Player.posY_player = PLAYER_LEVEL1_START_POSY;
}
void wyjscie(DATA *Dane)
{
	SDL_FreeSurface(Dane->charset);
	SDL_FreeSurface(Dane->screen);
	SDL_DestroyTexture(Dane->scrtex);
	SDL_DestroyRenderer(Dane->renderer);
	SDL_DestroyWindow(Dane->window);

	SDL_Quit();
	exit(0);
}


void zapis_do_pliku(DATA *Dane, char* nick)
{
	FILE* wyniki;
	int znak;
	if ((wyniki = fopen("lista_wynikow.txt", "a")) == NULL) {
		printf("fail to load         ");
		exit(2);
	}
	fprintf(wyniki, "%s;%d\n", nick, Dane->Player.points);
	fclose(wyniki);
}
void draw_zapisz_wynik(DATA* Dane, char *nick)
{
	char text[DLUGOSC_TEKSTU];
	DrawRectangle(Dane->screen, 20, SCREEN_HEIGHT / 2, SCREEN_WIDTH - 40, WYSOKOSC_RAMKI, Dane->colors.czerwony, Dane->colors.niebieski);
	sprintf(text, "Podaj swoj nick (male i duze litery oraz cyfry): ");
	DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + 12, text, Dane->charset);
	sprintf(text, "%s", nick);
	DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + 29, text, Dane->charset);
	sprintf(text, "Zatwierdz i wyjdz do menu - ENTER");
	DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + 46, text, Dane->charset);
	sprintf(text, "Punkty: %d", Dane->Player.points);
	DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + 63, text, Dane->charset);
	sprintf(text, "Powrot do menu - SPACE");
	DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + 80, text, Dane->charset);
	refresh_screen(Dane);
}
void put_numbers(DATA* Dane, char* nick, bool* big_character)
{
	for (int i = SDLK_0; i <= SDLK_9; i++)
	{
		if (Dane->event.key.keysym.sym == i)
		{
			nick[strlen(nick)] = (char)(i - SDLK_0 + '0');
		}
	}
}
void put_letter(DATA* Dane, char* nick, bool* big_character)
{
	for (int i = SDLK_a; i <= SDLK_z; i++)
	{
		if (Dane->event.key.keysym.sym == i)
		{
			//printf("%s", nick);
			if (*big_character)
				nick[strlen(nick)] = (char)(i - SDLK_a + 'A');
			else
				nick[strlen(nick)] = (char)(i - SDLK_a + 'a');
			//nick[strlen(nick) + 1] = '\0';
		}							//Dane->scena = Menu;
		//return;
	}
}
void put_shift(DATA* Dane, bool* big_character)
{
	if (Dane->event.key.keysym.sym == SDLK_LSHIFT
		|| Dane->event.key.keysym.sym == SDLK_RSHIFT
		|| Dane->event.key.keysym.sym == SDLK_CAPSLOCK)
		*big_character = true;
}
void put_backspace(DATA* Dane, char* nick, bool* big_character)
{
	if (Dane->event.key.keysym.sym == SDLK_BACKSPACE) {
		if (strlen(nick) > 0) {
			nick[strlen(nick) - 1] = '\0';
		}
	}
}
void key_up_zapisz_wynik(DATA * Dane, bool* big_character)
{
	if (Dane->event.key.keysym.sym == SDLK_LSHIFT
		|| Dane->event.key.keysym.sym == SDLK_RSHIFT
		|| Dane->event.key.keysym.sym == SDLK_CAPSLOCK)
		*big_character = false;
}
bool obsluga_zdarzen_zapisz_wynik(DATA* Dane, char* nick, bool *big_character)
{
	while (SDL_PollEvent(&Dane->event))
	{
		switch (Dane->event.type) {
		case SDL_KEYDOWN:
			if (Dane->event.key.keysym.sym == SDLK_ESCAPE){
				Dane->fps_control.quit = 1; wyjscie(Dane);
			}
			if (Dane->event.key.keysym.sym == SDLK_SPACE){
				Dane->scena = Menu;
				return false;
			}
			if (Dane->event.key.keysym.sym == SDLK_RETURN){ //enter
				//zapisz
				zapis_do_pliku(Dane, nick);
				Dane->scena = Menu;
				return false;
			}
			put_backspace(Dane, nick, big_character);
			put_shift(Dane, big_character);
			if (strlen(nick) < NAME_LENGHT){
				put_letter(Dane, nick, big_character);
				put_numbers(Dane, nick, big_character);
			}
			break;
		case SDL_KEYUP:
			key_up_zapisz_wynik(Dane, big_character);
			break;
		case SDL_QUIT:
			Dane->fps_control.quit = 1;
			wyjscie(Dane);
			break;
		};
	}
	return true;
}
void zapisz_wynik(DATA *Dane) 
{
	char nick[NAME_LENGHT+1] = "Gracz";
	bool big_character = false;
	while (!Dane->fps_control.quit)
	{
		draw_zapisz_wynik(Dane, nick);
		
		if (!obsluga_zdarzen_zapisz_wynik(Dane, nick, &big_character)) // false wyjscie   true pozostanie w petli
			return;
	}
}

void draw_wygrana_wynik(DATA* Dane)
{
	char text[DLUGOSC_TEKSTU];
	DrawRectangle(Dane->screen, 20, SCREEN_HEIGHT / 2, SCREEN_WIDTH - 40, WYSOKOSC_RAMKI, Dane->colors.czerwony, Dane->colors.niebieski);

	sprintf(text, "\52\52\52\52\52\52\52\52\52\52\52\52\52\52 WYGRALES! \52\52\52\52\52\52\52\52\52\52\52\52\52\52");
	DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + 20, text, Dane->charset);
	sprintf(text, "Punkty: %d", Dane->Player.points);
	DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + 40, text, Dane->charset);
	sprintf(text, "Zapisz wynik - Z ");
	DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + 60, text, Dane->charset);
	sprintf(text, "Powrot do menu - SPACE lub M");
	DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + 80, text, Dane->charset);

	refresh_screen(Dane);
}
void wygrana_wynik(DATA* Dane)
{
	while (!Dane->fps_control.quit)
	{
		draw_wygrana_wynik(Dane);
		while (SDL_PollEvent(&Dane->event))
		{
			switch (Dane->event.type) {

			case SDL_KEYDOWN:
				if (Dane->event.key.keysym.sym == SDLK_ESCAPE){
					Dane->fps_control.quit = 1; wyjscie(Dane);
				}
				if (Dane->event.key.keysym.sym == SDLK_SPACE){
					Dane->scena = Menu;
					return ;
				}
				if (Dane->event.key.keysym.sym == SDLK_z){
					zapisz_wynik(Dane);
					return ;
				}
				if (Dane->event.key.keysym.sym == SDLK_m){
					Dane->scena = Menu;
					return ;
				}
				break;
			case SDL_KEYUP:
				break;
			case SDL_QUIT:
				Dane->fps_control.quit = 1;
				wyjscie(Dane);
				break;
			};
		}
	}
}


void graviti(DATA *Dane)
{
	//PLAYER GRAVITY
	if (Dane->Player.is_jumpiing == false && Dane->Player.is_falling == false)
	{
		if (Dane->Player.on_platform == false && Dane->Player.on_laderr == false)
		{
			Dane->Player.velY_player = SPEED;
		}
		else
			Dane->Player.velY_player = 0;
	}

	//BARREL GRAVITY
	for (int i = 0; i < NUMBER_OF_BARRELS; i++)
	{
		if (Dane->Barrel[i].exist)
		{
			if (Dane->Barrel[i].on_platform == false)
			{
				Dane->Barrel[i].velY = BARREL_SPEED;
				Dane->Barrel[i].velX = 0;
			}
			else {
				Dane->Barrel[i].velY = 0;
				if (Dane->Barrel[i].direction == left)
					Dane->Barrel[i].velX = -BARREL_SPEED;
				if (Dane->Barrel[i].direction == right)
					Dane->Barrel[i].velX = BARREL_SPEED;
			}
		}
	}	
}

void ruch_gracza(DATA *Dane) {
	Dane->Player.posX_player += Dane->Player.velX_player;
	Dane->Player.posY_player += Dane->Player.velY_player;
}
void player_jump(DATA *Dane) 
{
	if (Dane->Player.is_jumpiing == true)
	{
		if (Dane->Player.jump_status <= JUMP_HEIGHT / JUMP_SPEED && Dane->Player.is_falling == false)
		{
			Dane->Player.velY_player = -JUMP_SPEED;
			Dane->Player.jump_status++;
		}
		else if(Dane->Player.jump_status > JUMP_HEIGHT / JUMP_SPEED)
		{
			Dane->Player.is_falling = true;
		}
		if (Dane->Player.jump_status > 1 && Dane->Player.is_falling == true)
		{
			Dane->Player.velY_player = JUMP_SPEED;
			Dane->Player.jump_status--;
		}
		else if(Dane->Player.jump_status <= 1 && Dane->Player.is_falling == true)
		{
			Dane->Player.is_jumpiing = false;
			Dane->Player.is_falling = false;
			Dane->Player.jump_status = 0;
		}
	}
}
bool wygral_level(DATA* Dane)
{
	if (Dane->Player.win_level)
	{
		Dane->Player.direction = right;
		Dane->Player.posX_player = PLAYER_LEVEL1_START_POSX;
		Dane->Player.posY_player = PLAYER_LEVEL1_START_POSY;
		Dane->Player.draw_points_time = 0;
		Dane->Player.draw_points_value = 0;
		Dane->Player.bonus = 0;
		Dane->Player.points += BONUS_LEVEL_VALUE;


		for (int i = 0; i < NUMBER_OF_BARRELS; i++)
		{
			Dane->Barrel[i].spawn_timer = 0;
			Dane->Barrel[i].posX = BARREL_LEVEL1_START_POSX;
			Dane->Barrel[i].posY = BARREL_LEVEL1_START_POSY;
			Dane->Barrel[i].velX = 0;
			Dane->Barrel[i].velY = 0;
			Dane->Barrel[i].direction = left;
			Dane->Barrel[i].exist = false;
			Dane->Barrel[i].on_platform = true;
		}
		if (Dane->scena == Level1)
			Dane->scena = Level2;
		else if (Dane->scena == Level2)
			Dane->scena = Level3;
		else {
			wygrana_wynik(Dane);
			Dane->scena = Menu;
			return true;
			//wygrana
			;
		}
		return true;
	}
	return false;
}
void czy_wygral_level(DATA *Dane)
{
	for (int wiersze = 0; wiersze < SCREEN_HEIGHT / PODZIAL_MAPY; wiersze++)
	{
		for (int kolumny = 0; kolumny < SCREEN_WIDTH / PODZIAL_MAPY; kolumny++)
		{
			if (Dane->map[wiersze][kolumny] == obszar_zwyciestwa
				&& Dane->Player.posY_player <= (wiersze + 1) * PODZIAL_MAPY + 2 
				&& Dane->Player.posY_player >= (wiersze - 1) * PODZIAL_MAPY - PLAYER_HEIGHT / 2
				&& Dane->Player.posX_player >= kolumny * PODZIAL_MAPY
				&& Dane->Player.posX_player <= kolumny * PODZIAL_MAPY + PODZIAL_MAPY
				)
			{
				Dane->Player.win_level = true;
				return;
			}
		}
	}
	Dane->Player.win_level = false;
}
void czy_gracz_na_platformie(DATA *Dane)
{
	for (int wiersze = 0; wiersze < SCREEN_HEIGHT / PODZIAL_MAPY; wiersze++)
	{
		for (int kolumny = 0; kolumny < SCREEN_WIDTH / PODZIAL_MAPY; kolumny++)
		{
			if ((Dane->map[wiersze][kolumny] == platforma || Dane->map[wiersze][kolumny] == platforma_nie_dla_beczek)  /// 3 nie widzialne dla beczek
				&& Dane->Player.posY_player <= wiersze * PODZIAL_MAPY +2 - PLAYER_HEIGHT / 2
				&& Dane->Player.posY_player >= wiersze * PODZIAL_MAPY  - PLAYER_HEIGHT / 2
				&& Dane->Player.posX_player >= kolumny * PODZIAL_MAPY - PLAYER_WIDTH/2
				&& Dane->Player.posX_player <= kolumny * PODZIAL_MAPY + PODZIAL_MAPY + PLAYER_WIDTH / 2
				)
			{
				Dane->Player.posY_player = wiersze * PODZIAL_MAPY  - PLAYER_HEIGHT / 2;
				Dane->Player.on_platform = true;
				return;
			}
		}
	}
	Dane->Player.on_platform = false;
}
void czy_na_drabina(DATA *Dane)
{
	for (int wiersze = 0; wiersze < SCREEN_HEIGHT / PODZIAL_MAPY; wiersze++)
	{
		for (int kolumny = 0; kolumny < SCREEN_WIDTH / PODZIAL_MAPY; kolumny++)
		{
			if (Dane->map[wiersze][kolumny] == drabina
				&& Dane->Player.posY_player <= (wiersze+1) * PODZIAL_MAPY +2 
				&& Dane->Player.posY_player >= (wiersze-1) * PODZIAL_MAPY  - PLAYER_HEIGHT / 2
				&& Dane->Player.posX_player >= kolumny * PODZIAL_MAPY
				&& Dane->Player.posX_player <= kolumny * PODZIAL_MAPY + PODZIAL_MAPY
				)
			{
				Dane->Player.on_laderr= true;
				return;
			}
		}
	}
	Dane->Player.on_laderr = false;
}
void czy_poza_plansza(DATA *Dane)
{
	if  (Dane->Player.posY_player >= START_BORDERY)
	{
		if (Dane->Player.posX_player < START_BORDERX )
			Dane->Player.posX_player = START_BORDERX;
	}
	if (Dane->Player.posY_player > SCREEN_HEIGHT - PODZIAL_MAPY - PLAYER_HEIGHT / 2)
		Dane->Player.posY_player = SCREEN_HEIGHT - PODZIAL_MAPY - PLAYER_HEIGHT / 2;

	if (Dane->Player.posY_player < WYSOKOSC_RAMKI+10)
		Dane->Player.posY_player = WYSOKOSC_RAMKI + 10;

	if (Dane->Player.posX_player < PODZIAL_MAPY + PLAYER_WIDTH/2)
		Dane->Player.posX_player = PODZIAL_MAPY + PLAYER_WIDTH/2;

	if (Dane->Player.posX_player > SCREEN_WIDTH - PODZIAL_MAPY - PLAYER_WIDTH/2 )
		Dane->Player.posX_player = SCREEN_WIDTH - PODZIAL_MAPY - PLAYER_WIDTH/2 ;
}

void ruch_beczki(DATA *Dane) {
	for (int i = 0; i < NUMBER_OF_BARRELS; i++)
	{
		Dane->Barrel[i].posX += Dane->Barrel[i].velX;
		Dane->Barrel[i].posY += Dane->Barrel[i].velY;
	}
}
void czy_beczka_na_platformie(DATA *Dane, int num_of_barel)
{
	for (int wiersze = 0; wiersze < SCREEN_HEIGHT / PODZIAL_MAPY; wiersze++)
	{
		for (int kolumny = 0; kolumny < SCREEN_WIDTH / PODZIAL_MAPY; kolumny++)
		{
			if ((Dane->map[wiersze][kolumny] == platforma)
				&& Dane->Barrel[num_of_barel].posY <= wiersze * PODZIAL_MAPY + 2 - BARREL_WIDTH_HEIHGT / 2
				&& Dane->Barrel[num_of_barel].posY >= wiersze * PODZIAL_MAPY - BARREL_WIDTH_HEIHGT / 2
				&& Dane->Barrel[num_of_barel].posX >= kolumny * PODZIAL_MAPY - BARREL_WIDTH_HEIHGT / 2
				&& Dane->Barrel[num_of_barel].posX <= kolumny * PODZIAL_MAPY + PODZIAL_MAPY + BARREL_WIDTH_HEIHGT / 2
				)
			{
				Dane->Barrel[num_of_barel].posY = wiersze * PODZIAL_MAPY + 2 - BARREL_WIDTH_HEIHGT / 2;
				Dane->Barrel[num_of_barel].on_platform = true;
				return;
			}
		}
	}
	Dane->Barrel[num_of_barel].on_platform = false;
}
void draw_barel(DATA *Dane, int num_of_barrel)
{
	int anim = (int)((int)(Dane->fps_control.worldTime*1000 / BARREL_ANIMATION_SPEED) % BARREL_FRAMES);
	//int anim = (int)((SDL_GetTicks()/ BARREL_ANIMATION_SPEED) % BARREL_FRAMES);
	if(anim ==0)
		DrawSurface(Dane->screen, Dane->barrel1, Dane->Barrel[num_of_barrel].posX, Dane->Barrel[num_of_barrel].posY);
	if (anim == 1)
		DrawSurface(Dane->screen, Dane->barrel2, Dane->Barrel[num_of_barrel].posX, Dane->Barrel[num_of_barrel].posY);
	if (anim == 2)
		DrawSurface(Dane->screen, Dane->barrel3, Dane->Barrel[num_of_barrel].posX, Dane->Barrel[num_of_barrel].posY);
	if (anim == 3)
		DrawSurface(Dane->screen, Dane->barrel4, Dane->Barrel[num_of_barrel].posX, Dane->Barrel[num_of_barrel].posY);
}
void barrel(DATA *Dane)
{
	for (int i = 0; i < NUMBER_OF_BARRELS; i++)
	{
		if(!Dane->Barrel[i].exist)
			Dane->Barrel[i].spawn_timer += Dane->fps_control.deltaTime; //odliczanie do powstania
		if (Dane->Barrel[i].spawn_timer > BARREL_SPAWN_TIME*i) // pojawienie sie beczki
		{
			Dane->Barrel[i].spawn_timer = 0;
			Dane->Barrel[i].exist = true;
		}

		if (Dane->Barrel[i].exist)
		{
			draw_barel(Dane, i);
			//zasady ruchu beczki
			if (Dane->Barrel[i].on_platform == false) 
			{
				if (Dane->Barrel[i].direction == left && Dane->Barrel[i].posX < SCREEN_WIDTH / 2)
				{
					Dane->Barrel[i].direction = right;
				}
				else if (Dane->Barrel[i].direction == right && Dane->Barrel[i].posX > SCREEN_WIDTH / 2)
				{
					Dane->Barrel[i].direction = left;
				}
			} //zasady ruchu beczki 
			if (Dane->Barrel[i].posX < START_BORDERX && Dane->Barrel[i].posY>START_BORDERY) //beczka dojechala do konca
			{
				Dane->Barrel[i].posX = BARREL_LEVEL1_START_POSX;
				Dane->Barrel[i].posY = BARREL_LEVEL1_START_POSY;
				Dane->Barrel[i].direction = left;
			}
		}
	}
	ruch_beczki(Dane);
}

void draw_kontynuacja(DATA* Dane)
{
	char text[DLUGOSC_TEKSTU];
	DrawRectangle(Dane->screen, 20, SCREEN_HEIGHT / 2, SCREEN_WIDTH - 40, WYSOKOSC_RAMKI, Dane->colors.czerwony, Dane->colors.niebieski);
	if (Dane->Player.hearts == 0)
	{
		sprintf(text, "Powrot do menu - SPACE");
		DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + 20, text, Dane->charset);
		sprintf(text, "Zapisz wynik - Z ");
		DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + 40, text, Dane->charset);
		sprintf(text, "\52\52\52\52\52\52\52\52\52\52\52\52\52\52 PRZEGRALES \52\52\52\52\52\52\52\52\52\52\52\52\52\52");
		DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + 80, text, Dane->charset);
		refresh_screen(Dane);
	}
	else
	{
		sprintf(text, "Kontynuuj - SPACE");
		DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + 20, text, Dane->charset);
		sprintf(text, "Wyjdz do menu - M");
		DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + 40, text, Dane->charset);

	}

	sprintf(text, "Punkty: %d", Dane->Player.points);
	DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + 60, text, Dane->charset);
	refresh_screen(Dane);
}
bool kontynuacja(DATA *Dane)
{
	draw_kontynuacja(Dane);
	while(!Dane->fps_control.quit)
	{
		Dane->fps_control.tick1 = SDL_GetTicks(); //zatrzymanie czasu 
		Dane->fps_control.tick2 = SDL_GetTicks();

		while (SDL_PollEvent(&Dane->event))
		{
			switch (Dane->event.type) {

			case SDL_KEYDOWN:
				if (Dane->event.key.keysym.sym == SDLK_ESCAPE){
					Dane->fps_control.quit = 1; 
					wyjscie(Dane);
				}
				if (Dane->event.key.keysym.sym == SDLK_SPACE){
					//kontynuuowanie gry
					return true;
				}
				if (Dane->event.key.keysym.sym == SDLK_z && Dane->Player.hearts == 0){ //jesli przegra
					zapisz_wynik(Dane);
					return true;
				}
				if (Dane->event.key.keysym.sym == SDLK_m){
					Dane->scena = Menu;
					return false;
				}
				break;
			case SDL_KEYUP:
				break;
			case SDL_QUIT:
				Dane->fps_control.quit = 1;
				wyjscie(Dane);
				break;
			};
		}
	}
}
void player_is_hit(DATA *Dane) 
{
	refresh_screen(Dane); // pokazanie uerzenia
	Dane->Player.hearts--;
	Dane->Player.posX_player = PLAYER_LEVEL1_START_POSX;
	Dane->Player.posY_player = PLAYER_LEVEL1_START_POSY;
	if(kontynuacja(Dane))
	{
		for (int i = 0; i < NUMBER_OF_BARRELS; i++)
		{
			Dane->Barrel[i].spawn_timer = 0;
			Dane->Barrel[i].posX = BARREL_LEVEL1_START_POSX;
			Dane->Barrel[i].posY = BARREL_LEVEL1_START_POSY;
			Dane->Barrel[i].velX = 0;
			Dane->Barrel[i].velY = 0;
			Dane->Barrel[i].direction = left;
			Dane->Barrel[i].exist = false;
			Dane->Barrel[i].on_platform = true;
		}
		Dane->Player.kontynuuje = true;
	}
	else
	{
		return;
	}
}
bool czy_dotkniecie_beczki(DATA* Dane, int num_of_barel)
{
	int dystans_X = abs(int(Dane->Barrel[num_of_barel].posX - Dane->Player.posX_player));
	int dystans_Y = abs(int(Dane->Barrel[num_of_barel].posY - Dane->Player.posY_player));

	if (dystans_X > (PLAYER_WIDTH / 2 + BARREL_WIDTH_HEIHGT / 2))
		return false;
	if (dystans_Y > (PLAYER_HEIGHT / 2 + BARREL_WIDTH_HEIHGT / 2))
		return false;

	if (dystans_X <= (PLAYER_WIDTH / 4))
		return true;
	if (dystans_Y <= (PLAYER_HEIGHT / 2))
		return true;

	double Barell_center_to_Player_center = ((dystans_X - PLAYER_WIDTH / 2) ^ 2 + (dystans_Y - PLAYER_WIDTH / 2) ^ 2);
	int kwadrat_promienia = (BARREL_WIDTH_HEIHGT / 2) ^ 2;
	return(Barell_center_to_Player_center <= kwadrat_promienia);
}

void find_trophy(DATA* Dane)
{
	for (int wiersze = 0; wiersze < SCREEN_HEIGHT / PODZIAL_MAPY; wiersze++)
	{
		for (int kolumny = 0; kolumny < SCREEN_WIDTH / PODZIAL_MAPY; kolumny++)
		{
			if (Dane->map[wiersze][kolumny] == puchar)
			{
				Dane->Trophy.posX= kolumny * PODZIAL_MAPY + TROPHY_WIDTH_HEIGHT;
				Dane->Trophy.posY= (wiersze+1 ) * PODZIAL_MAPY - TROPHY_WIDTH_HEIGHT;
				Dane->Trophy.exist = true;
				return;
			}
		}
	}
}

void tropy_points(DATA* Dane)
{
	if (Dane->Trophy.exist == true
		&& abs((int)(Dane->Player.posY_player - Dane->Trophy.posY)) < TROPHY_WIDTH_HEIGHT
		&& abs((int)(Dane->Player.posX_player - Dane->Trophy.posX)) < TROPHY_WIDTH_HEIGHT
		//&& Player.posX_player==Dane->Barrel[i].posX
		)
	{
		Dane->Player.bonus += BONUS_TROPHY_VALUE;
		Dane->Player.draw_points_value = Dane->Player.bonus;
		Dane->Trophy.exist = false;
	}
}
void barrel_points(DATA* Dane)
{
	if (Dane->Player.is_jumpiing)
	{
		for (int i = 0; i < NUMBER_OF_BARRELS; i++)
		{
			if (Dane->Player.posY_player < Dane->Barrel[i].posY
				&& (Dane->Barrel[i].posY - Dane->Player.posY_player) < PLAYER_HEIGHT * 2
				//&& Player.posX_player==Dane->Barrel[i].posX
				)
			{
				if (abs(int(Dane->Barrel[i].posX - Dane->Player.posX_player)) < PLAYER_WIDTH
					&& ((Dane->Barrel[i].direction == left && Dane->Player.posX_player > Dane->Barrel[i].posX)
						|| (Dane->Barrel[i].direction == right && Dane->Player.posX_player < Dane->Barrel[i].posX)))
				{

					Dane->Barrel[i].under_player = true;
				}
			}
		}
	}
	if (Dane->Player.is_jumpiing == false)
	{
		for (int i = 0; i < NUMBER_OF_BARRELS; i++)
		{
			if (Dane->Barrel[i].under_player == true)
			{
				Dane->Barrel[i].under_player = false;
				Dane->Player.bonus += BONUS_BARREL_VALUE;
				Dane->Player.draw_points_value = Dane->Player.bonus;
			}
		}
	}
}
void points(DATA* Dane)
{

	barrel_points(Dane);
	tropy_points(Dane);
	Dane->Player.points += Dane->Player.bonus;

	Dane->Player.bonus = 0;
}

void draw_trophy(DATA* Dane)
{
	if (Dane->Trophy.exist)
		DrawSurface(Dane->screen, Dane->trophy, Dane->Trophy.posX, Dane->Trophy.posY);
}
void draw_still_figures(DATA *Dane)
{
	for (int i = 0; i < NUMBER_OF_BARRELS; i++)
	{
		if (Dane->Barrel[i].spawn_timer > (BARREL_SPAWN_TIME - DONKEY_PUSH_DELAY) * i)
		{
			Dane->Donkey.push = true;
			break;
		}
		else
			Dane->Donkey.push = false;
	}
	for (int i = 0; i < NUMBER_OF_BARRELS; i++)
	{
		if (Dane->Barrel[i].exist)
		{
			if (Dane->Barrel[i].posX < START_BORDERX + (DONKEY_PUSH_DELAY*BARREL_SPEED* DELAY_FACTOR)
				&& Dane->Barrel[i].posY>START_BORDERY)
			{
				Dane->Donkey.push = true;
				break;
			}
		}
	}
	if (Dane->Donkey.push==false)
		DrawSurface(Dane->screen, Dane->donkey, DONKEY_LEVEL1_START_POSX, DONKEY_LEVEL1_START_POSY);
	else 
		DrawSurface(Dane->screen, Dane->donkey_push, DONKEY_LEVEL1_START_POSX, DONKEY_LEVEL1_START_POSY);
			
	DrawSurface(Dane->screen, Dane->princess, PRINCESS_LEVEL1_START_POSX, PRINCESS_LEVEL1_START_POSY);
}
void draw_points(DATA* Dane)
{
	if (Dane->Player.draw_points_value > 0)
	{
		Dane->Player.draw_points_time += Dane->fps_control.deltaTime * 1000;
		char text[5];
		sprintf(text, "%d", Dane->Player.draw_points_value);
		DrawString(Dane->screen, Dane->Player.posX_player + PLAYER_WIDTH / 2, Dane->Player.posY_player - PLAYER_HEIGHT / 2 - 5, text, Dane->charset);
		if (Dane->Player.draw_points_time > BONUS_DIPLAY_TIME * 1000)
		{
			Dane->Player.draw_points_time = 0;
			Dane->Player.draw_points_value = 0;
		}
	}
}
void draw_level_background(DATA *Dane, Sceny level)
{
	if (level == Level1)
	{
		DrawSurface(Dane->screen, Dane->levelI, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + WYSOKOSC_RAMKI/2 );
	}
	if (level == Level2)
	{
		DrawSurface(Dane->screen, Dane->levelII, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + WYSOKOSC_RAMKI/2 );
	}
	if (level == Level3)
	{
		DrawSurface(Dane->screen, Dane->levelIII, SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 + WYSOKOSC_RAMKI/2 );
	}
}
void draw_player(DATA *Dane)
{
	if (Dane->Player.is_jumpiing == true)
	{
		DrawSurface(Dane->screen, Dane->player_jumpiing, Dane->Player.posX_player, Dane->Player.posY_player);
	}
	else if (Dane->Player.is_moving)
	{
		int anim = (int)((int)(Dane->fps_control.worldTime * 1000 / PLAYER_ANIMATION_SPEED) % PLAYER_FRAMES);
		if (Dane->Player.on_laderr == true && Dane->Player.on_platform == false)
		{
			int anim_on_ladder = (int)((int)(Dane->fps_control.worldTime * 1000 / PLAYER_ANIMATION_ON_LADDER_SPEED) % PLAYER_FRAMES);
			if (anim == 0)
				DrawSurface(Dane->screen, Dane->player_ladder1, Dane->Player.posX_player, Dane->Player.posY_player);
			if (anim == 1)
				DrawSurface(Dane->screen, Dane->player_ladder2, Dane->Player.posX_player, Dane->Player.posY_player);
		}
		else
		{
			if (Dane->Player.direction == right)
			{
				if (anim == 0)
					DrawSurface(Dane->screen, Dane->player_run_right1, Dane->Player.posX_player, Dane->Player.posY_player);
				if (anim == 1)
					DrawSurface(Dane->screen, Dane->player_run_right2, Dane->Player.posX_player, Dane->Player.posY_player);
			}
			else
			{
				if (anim == 0)
					DrawSurface(Dane->screen, Dane->player_run_left1, Dane->Player.posX_player, Dane->Player.posY_player);
				if (anim == 1)
					DrawSurface(Dane->screen, Dane->player_run_left2, Dane->Player.posX_player, Dane->Player.posY_player);
			}
		}
	}
	else
	{
		if (Dane->Player.on_laderr == true && Dane->Player.on_platform==false)
			DrawSurface(Dane->screen, Dane->player_ladder1, Dane->Player.posX_player, Dane->Player.posY_player);
		else if (Dane->Player.direction == right)
			DrawSurface(Dane->screen, Dane->player_run_right1, Dane->Player.posX_player, Dane->Player.posY_player);
		else
			DrawSurface(Dane->screen, Dane->player_run_left1, Dane->Player.posX_player, Dane->Player.posY_player);
	}
}
void draw_game(DATA* Dane, Sceny level)
{
	char text[DLUGOSC_TEKSTU];
	SDL_FillRect(Dane->screen, NULL, Dane->colors.czarny);
	draw_level_background(Dane, level);
	for (int i = 0; i < Dane->Player.hearts; i++)
	{
		DrawSurface(Dane->screen, Dane->heart, HEARTS_POSX + i * 2 * HEARTS_WIDTH, HEARTS_POSY);
	}
	draw_still_figures(Dane);
	draw_player(Dane);

	DrawRectangle(Dane->screen, 1, 1, SCREEN_WIDTH - 1, WYSOKOSC_RAMKI, Dane->colors.czerwony, Dane->colors.niebieski);
	sprintf(text, "Menu - M, nowa gra - N , czas trwania = %.1lf s  %.0lf klatek / s", Dane->fps_control.worldTime, Dane->fps_control.fps);
	DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, 10, text, Dane->charset);
	sprintf(text, "Esc - wyjscie, roch: \32 lewo, \33 prawo, \030 gora, \031 dol, SPACE skok");
	DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, 26, text, Dane->charset);
	sprintf(text, "Level: %d", Dane->scena);
	DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, 46, text, Dane->charset);
	sprintf(text, "Punkty: %d", Dane->Player.points);
	DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, 66, text, Dane->charset);
	sprintf(text, "Wymagania podstawowe, A, B, C, D, E2, F, G");
	DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, 85, text, Dane->charset);
	
	draw_trophy(Dane);
	draw_points(Dane);
}

void tap_SDLK_UP(DATA* Dane)
{
	if (Dane->Player.on_laderr)
	{
		Dane->Player.velY_player = -SPEED;
		Dane->Player.is_moving = true;
	}
}
void tap_SDLK_DOWN(DATA* Dane)
{
	if (Dane->Player.on_laderr)
	{
		Dane->Player.velY_player = SPEED;
		Dane->Player.is_moving = true;
	}
}
void tap_SDLK_RIGHT(DATA* Dane)
{
	Dane->Player.velX_player = SPEED;
	Dane->Player.is_moving = true;
	Dane->Player.direction = right;
}
void tap_SDLK_LEFT(DATA* Dane)
{
	Dane->Player.velX_player = -SPEED;
	Dane->Player.is_moving = true;
	Dane->Player.direction = left;
}
void tap_SDLK_SPACE(DATA* Dane)
{
	if (Dane->Player.is_jumpiing == false && Dane->Player.on_platform == true)// && Player.on_laderr == false)
		Dane->Player.is_jumpiing = true;
}
void key_up(DATA* Dane)
{
	Dane->Player.velX_player = 0;
	Dane->Player.velY_player = 0;
	Dane->Player.is_moving = false;
}
bool obsluga_zdarzen_game(DATA* Dane)
{
	while (SDL_PollEvent(&Dane->event)) {

		switch (Dane->event.type) 
		{
		case SDL_KEYDOWN:
			switch (Dane->event.key.keysym.sym)
			{
				case SDLK_ESCAPE:
					Dane->fps_control.quit = 1;
					wyjscie(Dane);
					break;
				case SDLK_n:
					new_game(Dane);
					Dane->scena = Level1;
					return false;
					break ;
				case SDLK_m:
					Dane->scena = Menu;
					return false;
					break;
				case SDLK_0:
					Dane->scena = Menu;
					return false;
					break;
				case SDLK_UP:
				case SDLK_w:
					tap_SDLK_UP(Dane);
					break;
				case SDLK_DOWN:
				case SDLK_s:
					tap_SDLK_DOWN(Dane);
					break;
				case SDLK_RIGHT:
				case SDLK_d:
					tap_SDLK_RIGHT(Dane);
					break;
				case SDLK_LEFT:
				case SDLK_a:
					tap_SDLK_LEFT(Dane);
					break;
				case SDLK_SPACE:
					tap_SDLK_SPACE(Dane);
					break;
				default:
					break;
			}
			break;
		case SDL_KEYUP:
			key_up(Dane);
			break;
		case SDL_QUIT:
			Dane->fps_control.quit = 1;
			wyjscie(Dane);
			break;
		};
	};
	return true;
}
void game(DATA *Dane, Sceny level)
{
	find_trophy(Dane);
	char text[DLUGOSC_TEKSTU];
	ticks_start(Dane);
	while (!Dane->fps_control.quit) {
		if(Dane->Player.kontynuuje)
		{
			Dane->fps_control.tick2 = SDL_GetTicks(); //zatrzymanie liczenia czasu
			Dane->fps_control.tick1 = SDL_GetTicks();
			Dane->fps_control.fps_poczatek = clock(); //zatrzymanie opoznienia
			Dane->fps_control.fps_koniec = clock();
			Dane->Player.kontynuuje = false;
		}
		fps_start(Dane);
		draw_game(Dane, level);
		barrel(Dane);
		refresh_screen(Dane);
		if (!obsluga_zdarzen_game(Dane)) // false wyjscie   true pozostanie w petli
			return;
		points(Dane);
		czy_na_drabina(Dane);
		player_jump(Dane);
		ruch_gracza(Dane);
		for (int num_of_bar = 0; num_of_bar < NUMBER_OF_BARRELS; num_of_bar++){
			czy_beczka_na_platformie(Dane, num_of_bar);
			if (Dane->Barrel[num_of_bar].exist && czy_dotkniecie_beczki(Dane, num_of_bar))
				player_is_hit(Dane);
		}
		if (Dane->Player.hearts == 0){
			new_game(Dane);
			Dane->scena = Menu;
			return;
		}
		czy_gracz_na_platformie(Dane);
		czy_wygral_level(Dane);
		if (wygral_level(Dane))
			return;
		if(GRAWITACJA)
			graviti(Dane);
		czy_poza_plansza(Dane);
		if (Dane->scena != level)
			return;
		if (!Dane->Player.kontynuuje) //zatrzymanie czasu gdy wyswietlana jest ramka mi. po uerzeniu
			fps_koniec(Dane);
		else
			Dane->Player.kontynuuje = false;
	};
}

//menu
void draw_menu(DATA* Dane)
{
	char text[DLUGOSC_TEKSTU];
	SDL_FillRect(Dane->screen, NULL, Dane->colors.czarny);

	DrawSurface(Dane->screen, Dane->napis_menu, SCREEN_WIDTH / 2, MENU_TITLE_HEIGHT);

	DrawRectangle(Dane->screen, 20, SCREEN_HEIGHT / 2, SCREEN_WIDTH - 40, WYSOKOSC_RAMKI * 2, Dane->colors.czerwony, Dane->colors.niebieski);

	sprintf(text, "Nacisni SPACE aby rozpoczac nowa gre");
	DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + 40, text, Dane->charset);

	sprintf(text, "Wybierz etap: 1)level 1 | 2)level 2 | 3)level 3");
	DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + 80, text, Dane->charset);

	sprintf(text, "Sprawdzenie wynikow: W");
	DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + 120, text, Dane->charset);

	sprintf(text, "Esc - wyjscie,");
	DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, SCREEN_HEIGHT / 2 + 160, text, Dane->charset);

	refresh_screen(Dane);
}
bool obsluga_zdarzen_menu(DATA* Dane)
{
	while (SDL_PollEvent(&Dane->event)) {
		switch (Dane->event.type) {
		case SDL_KEYDOWN:
			if (Dane->event.key.keysym.sym == SDLK_ESCAPE){
				Dane->fps_control.quit = 1;
				wyjscie(Dane);
			}
			if (Dane->event.key.keysym.sym == SDLK_1){
				Dane->scena = Level1;
				new_game(Dane);
				return false;
			}
			if (Dane->event.key.keysym.sym == SDLK_2){
				Dane->scena = Level2;
				new_game(Dane);
				return false;
			}
			if (Dane->event.key.keysym.sym == SDLK_3){
				Dane->scena = Level3;
				new_game(Dane);
				return false;}
			if (Dane->event.key.keysym.sym == SDLK_w){
				Dane->scena = Lista_wynikow;
				return false;
			}
			if (Dane->event.key.keysym.sym == SDLK_SPACE){
				Dane->scena = Level1;
				new_game(Dane);
				return false;
			}
			break;
		case SDL_KEYUP:
			break;
		case SDL_QUIT:
			Dane->fps_control.quit = 1;
			wyjscie(Dane);
			break;
		};
	};
	return true;
}
void menu(DATA* Dane)
{
	while (!Dane->fps_control.quit) {
		fps_start(Dane);
		draw_menu(Dane);
		if (!obsluga_zdarzen_menu(Dane)) // false wyjscie   true pozostanie w petli
			return;
		fps_koniec(Dane);
	}
}

// lista wynikow
struct LISTA_WYN_DANE {
	char** players_nicks = NULL;
	int* players_points = NULL;
	int num_of_players = 0;
	int display_position = 0;
};
	int policz_ilosc_graczy_w_pliku(FILE * wynik)
	{
		int num_of_players = 0;
		char character = fgetc(wynik);
		while (character != EOF)
		{
			if (character == '\n')
				num_of_players++;
			character = fgetc(wynik);
		}

		return num_of_players;
	}
	void zwolnienie_pamieci(LISTA_WYN_DANE * Wyn_dane)
	{
		for (int i = 0; i < Wyn_dane->num_of_players; i++)
			free(Wyn_dane->players_nicks[i]);
		free(Wyn_dane->players_nicks);
		free(Wyn_dane->players_points);
	}
	void przydzielenie_pamieci(LISTA_WYN_DANE * Wyn_dane)
	{
		Wyn_dane->players_nicks = (char**)malloc(Wyn_dane->num_of_players * sizeof(char*));
		if (Wyn_dane->players_nicks == NULL) {
			printf("nie przydzielono pamieci\n");
			exit(3);
		}
		for (int i = 0; i < Wyn_dane->num_of_players; i++)
		{
			Wyn_dane->players_nicks[i] = (char*)malloc((NAME_LENGHT + 1) * sizeof(char));
			if (Wyn_dane->players_nicks[i] == NULL) {
				printf("nie przydzielono pamieci\n");
				exit(3);
			}
		}
		Wyn_dane->players_points = (int*)malloc(Wyn_dane->num_of_players * sizeof(int));
		if (Wyn_dane->players_points == NULL) {
			printf("nie przydzielono pamieci\n");
			exit(3);
		}
	}
	void wczytaj_wyniki(LISTA_WYN_DANE * Wyn_dane)
	{
		FILE* wyniki;
		int znak;
		if ((wyniki = fopen("lista_wynikow.txt", "r")) == NULL) {
			printf("fail to load         ");
			exit(2);
		}
		Wyn_dane->num_of_players = policz_ilosc_graczy_w_pliku(wyniki);
		przydzielenie_pamieci(Wyn_dane);
		rewind(wyniki);

		for (int i = 0; i < Wyn_dane->num_of_players; i++)
		{
			char character = fgetc(wyniki);
			int position = 0;
			while (character != ';')
			{
				Wyn_dane->players_nicks[i][position] = character;
				position++;
				character = fgetc(wyniki);
			}
			for (; position <= NAME_LENGHT; position++)
				Wyn_dane->players_nicks[i][position] = '\0';

			char liczba_punktow[10] = ""; //10 cyfrowa liczba
			position = 0;
			Wyn_dane->players_points[i] = 0;
			character = fgetc(wyniki);
			while (character != '\n')
			{
				liczba_punktow[position] = character;
				position++;
				character = fgetc(wyniki);
			}
			int mnoznik_dziesietny = 1;
			for (int j = strlen(liczba_punktow) - 1; j >= 0; j--)
			{
				Wyn_dane->players_points[i] += (int)(liczba_punktow[j] - '0') * mnoznik_dziesietny;
				mnoznik_dziesietny *= 10;
			}
		}
	}
	void posortuj_wyniki(LISTA_WYN_DANE * Wyn_dane)
	{
		//sortowanie babelkowe
		for (int i = 0; i < Wyn_dane->num_of_players - 1; i++)
		{
			for (int j = 0; j < Wyn_dane->num_of_players - i - 1; j++)
			{
				if (Wyn_dane->players_points[j] < Wyn_dane->players_points[j + 1])  // < rosnaco    > malejaco
				{
					char* to_swapS = Wyn_dane->players_nicks[j];
					Wyn_dane->players_nicks[j] = Wyn_dane->players_nicks[j + 1];
					Wyn_dane->players_nicks[j + 1] = to_swapS;

					int to_spapI = Wyn_dane->players_points[j];
					Wyn_dane->players_points[j] = Wyn_dane->players_points[j + 1];
					Wyn_dane->players_points[j + 1] = to_spapI;
				}
			}
		}
	}
	void draw_pleyers_results(LISTA_WYN_DANE * Wyn_dane, DATA * Dane)
	{
		char text[DLUGOSC_TEKSTU];
		for (int i = Wyn_dane->display_position; i < Wyn_dane->display_position + NUM_OF_PLAYERS_ON_PAGE; i++)
		{
			if (i < Wyn_dane->num_of_players)
			{
				sprintf(text, "%d. %s: %d", i + 1, Wyn_dane->players_nicks[i], Wyn_dane->players_points[i]);
				DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, 150 + (i - Wyn_dane->display_position) * DISTANCE_PLAYERS_RESULTS, text, Dane->charset);
			}
		}
	}
	void wypisanie_listy_wyn(LISTA_WYN_DANE * Wyn_dane, DATA * Dane)
	{
		char text[DLUGOSC_TEKSTU];
		SDL_FillRect(Dane->screen, NULL, Dane->colors.czarny);

		DrawRectangle(Dane->screen, 20, 20, SCREEN_WIDTH - 40, WYSOKOSC_RAMKI, Dane->colors.czerwony, Dane->colors.niebieski);

		sprintf(text, "LISTA WYNIKOW");
		DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, 30, text, Dane->charset);

		sprintf(text, "Przewijanie stron: \32 lewo, prawo \33");
		DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, 50, text, Dane->charset);

		sprintf(text, "Powrot do menu: M");
		DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, 70, text, Dane->charset);

		sprintf(text, "Esc - wyjscie");
		DrawString(Dane->screen, Dane->screen->w / 2 - strlen(text) * 8 / 2, 90, text, Dane->charset);

		draw_pleyers_results(Wyn_dane, Dane);
	}
	bool obsluga_zdarzen_listy_wyn(LISTA_WYN_DANE * Wyn_dane, DATA * Dane)
	{
		while (SDL_PollEvent(&Dane->event)) {

			switch (Dane->event.type) {

			case SDL_KEYDOWN:
				if (Dane->event.key.keysym.sym == SDLK_ESCAPE) {
					Dane->fps_control.quit = 1;
					zwolnienie_pamieci(Wyn_dane);
					wyjscie(Dane);
				}
				if (Dane->event.key.keysym.sym == SDLK_m)
				{
					zwolnienie_pamieci(Wyn_dane);
					Dane->scena = Menu;
					return false;
				}
				if (Dane->event.key.keysym.sym == SDLK_RIGHT)
				{
					if (Wyn_dane->display_position + NUM_OF_PLAYERS_ON_PAGE < Wyn_dane->num_of_players)
						Wyn_dane->display_position += NUM_OF_PLAYERS_ON_PAGE;
				}
				if (Dane->event.key.keysym.sym == SDLK_LEFT)
				{
					if (Wyn_dane->display_position >= NUM_OF_PLAYERS_ON_PAGE)
						Wyn_dane->display_position -= NUM_OF_PLAYERS_ON_PAGE;
				}
				break;
			case SDL_KEYUP:

				break;
			case SDL_QUIT:
				Dane->fps_control.quit = 1;
				zwolnienie_pamieci(Wyn_dane);
				wyjscie(Dane);
				break;
			};
		};
		return true;
	}
	void lista_wynikow(DATA * Dane)
	{
		LISTA_WYN_DANE Wyn_dane;
		Wyn_dane.players_nicks = NULL;
		Wyn_dane.players_points = NULL;
		Wyn_dane.num_of_players = 0;

		wczytaj_wyniki(&Wyn_dane);
		posortuj_wyniki(&Wyn_dane);
		while (!Dane->fps_control.quit) {
			fps_start(Dane);

			wypisanie_listy_wyn(&Wyn_dane, Dane);
			refresh_screen(Dane);

			if (!obsluga_zdarzen_listy_wyn(&Wyn_dane, Dane)) // false wyjscie   true pozostanie w petli
				return;
			fps_koniec(Dane);
		}
	}

// main
#ifdef __cplusplus
extern "C"
#endif
int main(int argc, char **argv) 
{
	DATA Dane;
	init_variables(&Dane);
	// okno konsoli nie jest widoczne, jeøeli chcemy zobaczyÊ
	// komunikaty wypisywane printf-em trzeba w opcjach:
	// project -> szablon2 properties -> Linker -> System -> Subsystem
	// zmieniÊ na "Console"
	// console window is not visible, to see the printf output
	// the option:
	// project -> szablon2 properties -> Linker -> System -> Subsystem
	// must be changed to "Console"
	SDL_ShowCursor(SDL_DISABLE);
	SdlCheck();
	stworzenie_i_ustawienia_okna(&Dane);
	ladowanie_grafik(&Dane);
	set_colors(&Dane);
	
	while (true)
	{
		if (Dane.scena == Menu)
		{
			menu(&Dane);
		}
		if (Dane.scena == Level1)
		{
			tworzenie_mapy(&Dane, Level1);
			game(&Dane,Level1);
		}
		if (Dane.scena == Level2)
		{
			tworzenie_mapy(&Dane, Level2);
			game(&Dane, Level2);
		}
		if (Dane.scena == Level3)
		{
			tworzenie_mapy(&Dane, Level3);
			game(&Dane, Level3);
		}
		if (Dane.scena == Lista_wynikow)
		{
			lista_wynikow(&Dane);
		}
	}
	wyjscie(&Dane);
	return 0;
	};
