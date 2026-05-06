#include <cstddef>
#include <filesystem>
#include <iostream>
#include <optional>
#include <span>
#include <string>


namespace fs = std::filesystem;

struct PrintOptions{
    std::optional<size_t> max_depth{};
    fs::path dir_to_print{fs::current_path()};

};

static constexpr std::string_view PATH_ARGUMENT_BEGIN {"--path="};

PrintOptions create_print_options(std::span<char*> arguments){
    PrintOptions print_options{};
    size_t i{1};
    while(i<arguments.size()){
        std::string argument{ arguments[i] };
        i++;
        if(argument=="-L"){
            if(i==arguments.size()){
                std::cout<<"wrong usecase of -L. Need to specify a Number argument after -L <number arg>.\n";
                break;
            }
            std::string number_argument {arguments[i]};
            try {
                print_options.max_depth =  std::stoul(number_argument);
            }catch(...){
                std::cout<<"number argument should be an integer\n";
                break;
            }

            i++;
            continue;
        }
        else if(argument.starts_with(PATH_ARGUMENT_BEGIN)){
            print_options.dir_to_print = argument.substr(PATH_ARGUMENT_BEGIN.size());
            if(!fs::exists(print_options.dir_to_print)){
                std::cout<<"Please provide a valid path in --path=\n";
                print_options.dir_to_print = fs::current_path();
            }
        }
    }
    return print_options;
}

int main(int argc,char** argv){
    auto print_options{create_print_options({argv,static_cast<size_t>(argc)})};

    std::cout<<"---OPTIONS---\n";
    std::cout<<"dir to print "<<print_options.dir_to_print<<"\n";
    std::cout<<"max depth "<<(print_options.max_depth.has_value() ? std::to_string(*print_options.max_depth) : "infinite");
}
