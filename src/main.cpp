#define MINIAUDIO_IMPLEMENTATION

#include <cmath>
#include <string>
#include <vector>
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
    std::vector<double> nums;
    std::vector<char> ops;
    
    Roots audio;
    audio.AUDIO_INIT();

    auto ui = MainWindow::create();
    ui->on_sfx([&audio]() {
        audio.PLAY("assets/click.wav");
    });

    ui->on_decimal([&ui]() {
        const std::string display = ui->get_DISPLAY().data();
        if (display.find('.') != std::string::npos) return;
        if (display == "0" || display == "Error") {
            ui->set_DISPLAY("0.");
        } else {
            ui->set_DISPLAY(display + ".");
        }
    });

    ui->on_operator([&] (slint::SharedString op_value) {
        const std::string op = op_value.data();
        const std::string disp = ui->get_DISPLAY().data();

        if (disp == "Error" && op != "c") return;

        double result;

        if (op == "c") {
            nums.clear();
            ops.clear();
            ui->set_DISPLAY("0");
        } 
        
        if (op == "+") {
            nums.push_back(std::stod(disp));
            ops.push_back('+');
            ui->set_DISPLAY("0");
        }

        if (op == "-") {
            nums.push_back(std::stod(disp));
            ops.push_back('-');
            ui->set_DISPLAY("0");
        }

        if (op == "m") {
            nums.push_back(std::stod(disp));
            ops.push_back('m');
            ui->set_DISPLAY("0");
        }


        if (op == "/") {
            nums.push_back(std::stod(disp));
            ops.push_back('/');
            ui->set_DISPLAY("0");
        }

        if (op == "r") {
            const double value = std::stod(disp);
            if (value < 0.0) {
                nums.clear();
                ops.clear();
                ui->set_DISPLAY("Error");
            } else {
                ui->set_DISPLAY(slint::SharedString::from_number(std::sqrt(value)));
            }
            return;
        }


        
        if (op == "=") {
            nums.push_back(std::stod(disp));

            double temp = nums.front();
            for (std::size_t i = 0; i < ops.size(); ++i) {
                const double next = nums[i + 1];
                switch (ops[i]) {
                    case '+': temp += next; break;
                    case '-': temp -= next; break;
                    case 'm': temp *= next; break;
                    case '/':
                        if (next == 0.0) {
                            nums.clear();
                            ops.clear();
                            ui->set_DISPLAY("Error");
                            return;
                        }
                        temp /= next;
                        break;
                    case 'r': temp = std::sqrt(nums[i]); break;
                }
            }
            ui->set_DISPLAY(slint::SharedString::from_number(temp));
            nums.clear();
            ops.clear();
        }
    });

    ui->run();
}
