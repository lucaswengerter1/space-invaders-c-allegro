#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <allegro5/allegro.h>
#include <allegro5/allegro_font.h>
#include <allegro5/allegro_ttf.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>




const float FPS = 100;  

const int SCREEN_W = 960;
const int SCREEN_H = 540;

const int GRASS_H = 60;

const int NAVE_W = 100;
const int NAVE_H = 50;
const int NAVE_Y_BASE = (SCREEN_H - GRASS_H/2);
const int TIRO_W = 4;
const int TIRO_H = 12;

const int ALIEN_W = 50;
const int ALIEN_H = 25;
const int NUM_ALIENS= 20;
const int ALIENS_FILEIRA = 5;


typedef struct Nave {

    float x;
	float vel;
	int dir, esq;
    ALLEGRO_COLOR cor;

} Nave;

typedef struct Tiro {
    float x, y;
    float y_vel;
    int ativo;      
} Tiro;

typedef struct Alien {

	float x, y;
	float x_vel, y_vel;
	int vivo;
	ALLEGRO_COLOR cor;	

} Alien;

void initNave (Nave *nave){
    nave->x = SCREEN_W/2;
	nave->vel = 2;
	nave->dir = 0;
	nave->esq = 0;
    nave->cor = al_map_rgb(0, 0, 255);
}

void initAliens (Alien *aliens) {

	for(int i = 0; i < NUM_ALIENS; i++) {
    	
		aliens[i].x = 50 + (i % ALIENS_FILEIRA) * 80;
    	aliens[i].y = 40 + (i / ALIENS_FILEIRA) * 55;
		aliens[i].x_vel = 1;
		aliens[i].y_vel = ALIEN_H;
		aliens[i].vivo = 1;
		aliens[i].cor = al_map_rgb(rand()%256, rand()%256, rand()%256);

	}

}

void draw_alien(Alien alien) {
	
	al_draw_filled_rectangle(alien.x, alien.y, 
                             alien.x + ALIEN_W, alien.y + ALIEN_H,
                             alien.cor);
}

void update_aliens(Alien *aliens) {
    int bateu = 0;

    for(int i = 0; i < NUM_ALIENS; i++) {
        if(!aliens[i].vivo) continue;
        if(aliens[i].x + ALIEN_W + aliens[i].x_vel > SCREEN_W || aliens[i].x + aliens[i].x_vel < 0)
            bateu = 1;
    }

    if(bateu) {
        for(int i = 0; i < NUM_ALIENS; i++) {
            aliens[i].y += aliens[i].y_vel;
            aliens[i].x_vel *= -1;
        }
    }

    for(int i = 0; i < NUM_ALIENS; i++) {
        if(aliens[i].vivo)
            aliens[i].x += aliens[i].x_vel;
    }
}

int colisao_alien_solo(Alien aliens) {

	if(aliens.y + ALIEN_H > SCREEN_H - GRASS_H) {
		return 1;
	} else {
		return 0;
	}

}

int colisao_alien_nave(Alien alien, Nave nave) {
    float esq = nave.x - NAVE_W / 2;
    float topo = NAVE_Y_BASE - NAVE_H;

    return alien.x < esq + NAVE_W &&
           alien.x + ALIEN_W > esq &&
           alien.y < NAVE_Y_BASE &&
           alien.y + ALIEN_H > topo;
}

void draw_scenario() {

    al_clear_to_color (al_map_rgb(0, 0, 0));

    al_draw_filled_rectangle(0, SCREEN_H - GRASS_H, 
                             SCREEN_W, SCREEN_H,
                             al_map_rgb(0, 255, 0));

}

void draw_nave(Nave nave) {

    al_draw_filled_triangle(nave.x, NAVE_Y_BASE - NAVE_H, 
                            nave.x - NAVE_W/2, NAVE_Y_BASE,
                            nave.x + NAVE_W/2, NAVE_Y_BASE, 
                            nave.cor);
}
 
void update_nave(Nave *nave) {
    if(nave->dir && nave->x + NAVE_W/2 + nave->vel <= SCREEN_W) {
        nave->x += nave->vel;
    }
    if(nave->esq && nave->x - NAVE_W/2 - nave->vel >= 0) {
        nave->x -= nave->vel;
    }
}

void initTiro(Tiro *tiro) {
    tiro->x = 0;
    tiro->y = 0;
    tiro->y_vel = -5;     // negativo = sobe
    tiro->ativo = 0;
}

void atira(Tiro *tiro, Nave nave) {
    if(tiro->ativo) return;

    tiro->x = nave.x - TIRO_W / 2;
    tiro->y = NAVE_Y_BASE - NAVE_H - TIRO_H;
    tiro->ativo = 1;
}

void update_tiro(Tiro *tiro) {
    if(!tiro->ativo) return;

    tiro->y += tiro->y_vel;

    if(tiro->y + TIRO_H < 0)    
        tiro->ativo = 0;
}

void draw_tiro(Tiro tiro) {
    al_draw_filled_rectangle(tiro.x, tiro.y,
                             tiro.x + TIRO_W, tiro.y + TIRO_H,
                             al_map_rgb(255, 255, 255));
}

int colisao_tiro_alien(Tiro tiro, Alien alien) {
    return tiro.x < alien.x + ALIEN_W &&
           tiro.x + TIRO_W > alien.x &&
           tiro.y < alien.y + ALIEN_H &&
           tiro.y + TIRO_H > alien.y;
}

int le_recorde() {
    int recorde = 0;
    FILE *arq = fopen("recorde.txt", "r");
    if(arq != NULL) {
        fscanf(arq, "%d", &recorde);
        fclose(arq);
    }
    return recorde;
}

void salva_recorde(int recorde) {
    FILE *arq = fopen("recorde.txt", "w");
    if(arq != NULL) {
        fprintf(arq, "%d", recorde);
        fclose(arq);
    }
}


int main(int argc, char **argv){
	
	srand(time(NULL));

    setbuf(stdout, NULL);

	ALLEGRO_DISPLAY *display = NULL;
	ALLEGRO_EVENT_QUEUE *event_queue = NULL;
	ALLEGRO_TIMER *timer = NULL;
   
    
	if(!al_init()) {
	    fprintf(stderr, "failed to initialize allegro!\n");
	    return -1;
	}
	
    if(!al_init_primitives_addon()){
		fprintf(stderr, "failed to initialize primitives!\n");
        return -1;
    }	

	if(!al_init_image_addon()){
		fprintf(stderr, "failed to initialize image module!\n");
		return -1;
	}

    timer = al_create_timer(1.0 / FPS);
    if(!timer) {
		fprintf(stderr, "failed to create timer!\n");
		return -1;
	}

    al_set_new_display_flags(ALLEGRO_OPENGL);
	display = al_create_display(SCREEN_W, SCREEN_H);
	if(!display) {
		fprintf(stderr, "failed to create display!\n");
		al_destroy_timer(timer);
		return -1;
	}

	if(!al_install_keyboard()) {
		fprintf(stderr, "failed to install keyboard!\n");
		return -1;
	}
	
	if(!al_install_mouse()) {
		fprintf(stderr, "failed to initialize mouse!\n");
		return -1;
	}

	al_init_font_addon();

	if(!al_init_ttf_addon()) {
		fprintf(stderr, "failed to load tff font module!\n");
		return -1;
	}
	

    ALLEGRO_FONT *size_32 = al_load_font("arial.ttf", 32, 1);   
	if(size_32 == NULL) {
		fprintf(stderr, "font file does not exist or cannot be accessed!\n");
	}


	event_queue = al_create_event_queue();
	if(!event_queue) {
		fprintf(stderr, "failed to create event_queue!\n");
		al_destroy_display(display);
		return -1;
	}
   




	//registra na fila os eventos de tela (ex: clicar no X na janela)
	al_register_event_source(event_queue, al_get_display_event_source(display));
	//registra na fila os eventos de tempo: quando o tempo altera de t para t+1
	al_register_event_source(event_queue, al_get_timer_event_source(timer));
	//registra na fila os eventos de teclado (ex: pressionar uma tecla)
	al_register_event_source(event_queue, al_get_keyboard_event_source());
	//registra na fila os eventos de mouse (ex: clicar em um botao do mouse)
	al_register_event_source(event_queue, al_get_mouse_event_source());  	

    Nave nave;
    initNave(&nave);

	Tiro tiro;
	initTiro(&tiro);
	int pontos = 0;

	int recorde = le_recorde();
	int venceu = 0;

	Alien aliens[NUM_ALIENS];
	initAliens(aliens);



	al_start_timer(timer);

	int playing = 1;
	while(playing) {
		ALLEGRO_EVENT ev;

		al_wait_for_event(event_queue, &ev);


	
		if(ev.type == ALLEGRO_EVENT_TIMER) {


            draw_scenario();

			update_nave(&nave);

			update_aliens(aliens);
			
			update_tiro(&tiro);

			update_aliens(aliens);


            draw_nave(nave);




			if(tiro.ativo) {
    		for(int i = 0; i < NUM_ALIENS; i++) {
        		if(aliens[i].vivo && colisao_tiro_alien(tiro, aliens[i])) {
            		aliens[i].vivo = 0;     
            		tiro.ativo = 0;         
            		pontos += 10;
            		break;                 
        			}
    			}
			}
			

			for(int i = 0; i < NUM_ALIENS; i++) {	
				if(aliens[i].vivo) {
					draw_alien(aliens[i]);
				}
			}

			if(tiro.ativo)
        		draw_tiro(tiro);

			
			for(int i = 0; i < NUM_ALIENS; i++) {
    			if(aliens[i].vivo && colisao_alien_solo(aliens[i])) {
        			playing = 0;
        			break;
    			}
			}

			for(int i = 0; i < NUM_ALIENS; i++) {
				if(aliens[i].vivo && colisao_alien_nave(aliens[i], nave)) {
        			playing = 0;   
        			break;        
   				}
			}

			    int restantes = 0;
    			for(int i = 0; i < NUM_ALIENS; i++) {
        			if(aliens[i].vivo)
            			restantes++;
    			}

    			if(restantes == 0) {
        			venceu = 1;
        			playing = 0;
    			}

			al_draw_textf(size_32, al_map_rgb(255, 255, 255), 10, 10, 0,
                  "Pontos: %d", pontos);


			al_flip_display();
			
			if(al_get_timer_count(timer)%(int)FPS == 0)
				printf("\n%d segundos se passaram...", (int)(al_get_timer_count(timer)/FPS));
		}

		else if(ev.type == ALLEGRO_EVENT_DISPLAY_CLOSE) {
			playing = 0;
		}

		else if(ev.type == ALLEGRO_EVENT_MOUSE_BUTTON_DOWN) {
			printf("\nmouse clicado em: %d, %d", ev.mouse.x, ev.mouse.y);
		}

		else if(ev.type == ALLEGRO_EVENT_KEY_DOWN) {

			printf("\ncodigo tecla: %d", ev.keyboard.keycode);

			switch(ev.keyboard.keycode) {

				case ALLEGRO_KEY_A:
					nave.esq = 1;
				break;

				case ALLEGRO_KEY_D:
					nave.dir = 1;
				break;

				case ALLEGRO_KEY_SPACE:
            		atira(&tiro, nave);
        		break;

			}
		


		}

		else if(ev.type == ALLEGRO_EVENT_KEY_UP) {

			printf("\ncodigo tecla: %d", ev.keyboard.keycode);

			switch(ev.keyboard.keycode) {

				case ALLEGRO_KEY_A:
					nave.esq = 0;
				break;

				case ALLEGRO_KEY_D:
					nave.dir = 0;
				break;

			}
		


		}


	} 
     
	

	int novo_recorde = 0;

	if(pontos > recorde) {
    	recorde = pontos;
    	salva_recorde(recorde);
    	novo_recorde = 1;
	}

	al_clear_to_color(al_map_rgb(0, 0, 0));

	al_draw_text(size_32, al_map_rgb(255, 255, 255), SCREEN_W / 2, SCREEN_H / 2 - 80,
             ALLEGRO_ALIGN_CENTRE, venceu ? "Voce venceu!" : "Game over");

	al_draw_textf(size_32, al_map_rgb(255, 255, 255), SCREEN_W / 2, SCREEN_H / 2 - 30,
              ALLEGRO_ALIGN_CENTRE, "Pontos: %d", pontos);

	al_draw_textf(size_32, al_map_rgb(255, 255, 0), SCREEN_W / 2, SCREEN_H / 2 + 20,
              ALLEGRO_ALIGN_CENTRE, "Recorde: %d", recorde);

	if(novo_recorde) {
    	al_draw_text(size_32, al_map_rgb(0, 255, 0), SCREEN_W / 2, SCREEN_H / 2 + 70,
                 ALLEGRO_ALIGN_CENTRE, "NOVO RECORDE!");
	}

	al_flip_display();
	al_rest(4.0);
	
	al_destroy_font(size_32);
	al_destroy_timer(timer);
	al_destroy_display(display);
	al_destroy_event_queue(event_queue);
   
 
	return 0;
}