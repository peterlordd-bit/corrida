#include <gtkmm.h>
#include <iostream>
#include <fstream>


class Janela : public Gtk::Window
{
public:

    Janela()
    {
        set_title("Upload de duas imagens");
        set_default_size(400,300);


        botao.set_label("Enviar duas imagens");


        botao.signal_clicked().connect(
            sigc::mem_fun(
                *this,
                &Janela::upload
            )
        );


        add(botao);

        show_all();
    }


private:

    Gtk::Button botao;


    void copiar_imagem(std::string origem, std::string destino)
    {

        std::ifstream entrada(
            origem,
            std::ios::binary
        );


        std::ofstream saida(
            destino,
            std::ios::binary
        );


        if(entrada && saida)
        {
            saida << entrada.rdbuf();

            std::cout
            << "Imagem salva: "
            << destino
            << std::endl;
        }
        else
        {
            std::cout
            << "Erro ao copiar imagem"
            << std::endl;
        }

    }



    void upload()
    {

        // Primeira imagem

        Gtk::FileChooserDialog dialog1(
            "Escolha a primeira imagem",
            Gtk::FILE_CHOOSER_ACTION_OPEN
        );


        dialog1.add_button(
            "Cancelar",
            Gtk::RESPONSE_CANCEL
        );

        dialog1.add_button(
            "Abrir",
            Gtk::RESPONSE_OK
        );


        if(dialog1.run() == Gtk::RESPONSE_OK)
        {

            std::string imagem1 =
                dialog1.get_filename();


            copiar_imagem(
                imagem1,
                "play1.png"
            );

        }



        // Segunda imagem

        Gtk::FileChooserDialog dialog2(
            "Escolha a segunda imagem",
            Gtk::FILE_CHOOSER_ACTION_OPEN
        );


        dialog2.add_button(
            "Cancelar",
            Gtk::RESPONSE_CANCEL
        );

        dialog2.add_button(
            "Abrir",
            Gtk::RESPONSE_OK
        );


        if(dialog2.run() == Gtk::RESPONSE_OK)
        {

            std::string imagem2 =
                dialog2.get_filename();


            copiar_imagem(
                imagem2,
                "play2.png"
            );

        }

    }

};



int main(int argc, char *argv[])
{

    auto app =
        Gtk::Application::create(
            argc,
            argv,
            "com.exemplo.upload"
        );


    Janela janela;


    return app->run(janela);
}
