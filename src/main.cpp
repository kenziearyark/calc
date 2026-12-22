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

    ui->on_operator([&] (slint::SharedString op_value) {
        const std::string op = op_value.data();
        const std::string disp = ui->get_DISPLAY().data();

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
            nums.push_back(std::stod(disp));
            ops.push_back('r');
            ui->set_DISPLAY("0");
        }


        
        if (op == "=") {
            nums.push_back(std::stod(disp));

            double temp=nums[0];
            if (nums.size() > 0) {
                for (int i=0; i<nums.size(); i++) {
                    if (i == nums.size()-1) {
                        ui->set_DISPLAY(slint::SharedString::from_number(temp));
                        break;
                    } else {
                        for (int j=0; j<ops.size(); j++) {
                            switch (ops[j]) {
                                case '+':
                                    temp = temp+nums[i+1]; j++; break;
                                case '-':
                                    temp = temp-nums[i+1]; j++; break;
                                case 'm':
                                    temp = temp*nums[i+1]; j++; break;
                                case '/':
                                    temp = temp/nums[i+1]; j++; break;
                                case 'r':
                                    temp = std::sqrt(nums[i]); j++; break;
                            }
                        }
                    }
                }
                nums.clear();
                ops.clear();
            }
        }
    });

    ui->run();
}
