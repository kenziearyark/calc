#define MINIAUDIO_IMPLEMENTATION

#include "miniaudio.h"
#include <iostream>
#include "main.h"

class Roots {
    private:
        ma_engine engine;
        bool init = false;

    public:
        bool AUDIO_INIT() {
            ma_result result;

            result = ma_engine_init(nullptr, &engine);
            if (result != MA_SUCCESS) {
                std::cerr << "CANNOT INIT AUDIO";
                return false;
            }
            init = true; return true;
        }
        void PLAY(const char* path) {
            if (init) {
                ma_engine_play_sound(&engine, path, nullptr);
            }
        }
        ~Roots() {
            if (init) {
                std::cout << "APP CLOSED";
                ma_engine_uninit(&engine);
            }
        }

};

int main() {
    Roots audio;
    audio.AUDIO_INIT();
    
    auto ui = MainWindow::create();
    ui->on_sfx([&audio]() {
        audio.PLAY("assets/click.wav");
    });

    ui->run();
}