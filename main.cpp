#include <allegro5/allegro.h>
#include <allegro5/allegro_primitives.h>
#include <allegro5/allegro_image.h>
#include <allegro5/allegro_font.h>

#include <cstdlib>
#include <ctime>


const int LARGURA = 800;
const int ALTURA = 500;


int main()
{
    system("./upload");
    al_init();
    al_install_keyboard();

    al_init_primitives_addon();
    al_init_image_addon();
    al_init_font_addon();


    ALLEGRO_DISPLAY *janela =
        al_create_display(LARGURA, ALTURA);


    ALLEGRO_TIMER *timer =
        al_create_timer(1.0 / 60);


    ALLEGRO_EVENT_QUEUE *fila =
        al_create_event_queue();


    ALLEGRO_FONT *fonte =
        al_create_builtin_font();



    // Carregar imagens dos carros

    ALLEGRO_BITMAP *carroJogador =
        al_load_bitmap("play1.png");


    ALLEGRO_BITMAP *carroComputador =
        al_load_bitmap("play2.png");



    if(!carroJogador || !carroComputador)
    {
        return -1;
    }



    al_register_event_source(
        fila,
        al_get_keyboard_event_source()
    );


    al_register_event_source(
        fila,
        al_get_timer_event_source(timer)
    );


    al_register_event_source(
        fila,
        al_get_display_event_source(janela)
    );



    srand(time(NULL));



    int jogadorX = 50;
    int computadorX = 50;


    bool acelerando = false;
    bool rodando = true;



    al_start_timer(timer);



    while(rodando)
    {
        ALLEGRO_EVENT evento;

        al_wait_for_event(
            fila,
            &evento
        );



        if(evento.type == ALLEGRO_EVENT_DISPLAY_CLOSE)
        {
            rodando = false;
        }



        if(evento.type == ALLEGRO_EVENT_KEY_DOWN)
        {
            if(evento.keyboard.keycode == ALLEGRO_KEY_SPACE)
                acelerando = true;
        }



        if(evento.type == ALLEGRO_EVENT_KEY_UP)
        {
            if(evento.keyboard.keycode == ALLEGRO_KEY_SPACE)
                acelerando = false;
        }



        if(evento.type == ALLEGRO_EVENT_TIMER)
        {

            // Jogador

            if(acelerando)
                jogadorX += 5;



            // Computador (IA)

            computadorX += rand()%3 + 1;



            // Fundo

            al_clear_to_color(
                al_map_rgb(0,150,0)
            );



            // Pista

            al_draw_filled_rectangle(
                0,
                100,
                800,
                400,
                al_map_rgb(60,60,60)
            );



            // Linha de chegada

            al_draw_filled_rectangle(
                750,
                100,
                760,
                400,
                al_map_rgb(255,255,255)
            );



            // Carro jogador

            al_draw_scaled_bitmap(
                carroJogador,
                0,
                0,
                al_get_bitmap_width(carroJogador),
                al_get_bitmap_height(carroJogador),
                jogadorX,
                170,
                60,
                50,
                0
            );



            // Carro computador

            al_draw_scaled_bitmap(
                carroComputador,
                0,
                0,
                al_get_bitmap_width(carroComputador),
                al_get_bitmap_height(carroComputador),
                computadorX,
                300,
                60,
                50,
                0
            );



            al_flip_display();



            // Verifica vencedor

            if(jogadorX >= 750 ||
               computadorX >= 750)
            {
                rodando = false;
            }

        }

    }



    // Tela final

    al_clear_to_color(
        al_map_rgb(0,0,0)
    );


    if(jogadorX >= 750)
    {
        al_draw_text(
            fonte,
            al_map_rgb(255,255,0),
            300,
            200,
            0,
            "Voce venceu!"
        );
    }
    else
    {
        al_draw_text(
            fonte,
            al_map_rgb(255,255,0),
            300,
            200,
            0,
            "Computador venceu!"
        );
    }



    al_flip_display();


    al_rest(3);



    // liberar memória

    al_destroy_bitmap(carroJogador);
    al_destroy_bitmap(carroComputador);

    al_destroy_font(fonte);

    al_destroy_event_queue(fila);

    al_destroy_timer(timer);

    al_destroy_display(janela);


    return 0;
}
