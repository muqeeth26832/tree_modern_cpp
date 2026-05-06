#include <cstddef>
#include <filesystem>
#include <iostream>
#include <optional>
#include <span>
#include <string>
#include <variant>
#include <vector>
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

struct File{
    fs::path path;
};

struct Directory{
    fs::path path;
};

struct Root{
    fs::path path;
};

using PrintableFileObject = std::variant<File,Directory,Root>;



class FileObjectPrintor {
public:
    FileObjectPrintor(const PrintOptions& print_options): m_options(print_options){

    }

    void print(){
        std::visit(*this,PrintableFileObject{Root{m_options.dir_to_print}});
    }
    void operator()(const File& file){
        if(exceeds_depth())
            return;
        std::cout<<file.path.filename()<<"\n";
    }
    void operator()(const Directory& directory){
        if(exceeds_depth())
            return;
        std::cout<<directory.path.filename()<<"\n";
         print_children(directory.path);
    }
    void operator()(const Root& root){
        if(exceeds_depth())
            return;
        std::cout<<".\n";
         print_children(root.path);
    }
private:
    void print_prefix(bool is_last)
    {
        for (bool has_more_siblings : m_stack)
        {
            if (has_more_siblings)
            {
                std::cout << "│   ";
            }
            else
            {
                std::cout << "    ";
            }
        }

        std::cout << (is_last ? "└── " : "├── ");
    }
    void print_children(const fs::path& path){
        if(m_options.max_depth.has_value() && m_stack.size()>=*m_options.max_depth)
            return;
        std::vector<fs::path> children {};
        for(const auto& child: fs::directory_iterator(path)){
            children.push_back(child.path());
        }
        for(size_t i{};i<children.size();i++){
            bool is_last{i+1==children.size()};
            print_prefix(is_last);
            m_stack.push_back(!is_last);
            std::visit(*this,create_pritable(children[i]));
            m_stack.pop_back();
        }
    }


    bool exceeds_depth(){
        return m_options.max_depth.has_value() && m_stack.size()>*m_options.max_depth;
    }

    PrintableFileObject create_pritable(const fs::path& path){
        if(fs::is_directory(path))
            return Directory{path};
        return File{path};
    }

    std::vector<bool> m_stack{};
    PrintOptions m_options{};
};

int main(int argc,char** argv){
    auto print_options{create_print_options({argv,static_cast<size_t>(argc)})};

    // std::cout<<"---OPTIONS---\n";
    // std::cout<<"dir to print "<<print_options.dir_to_print<<"\n";
    // std::cout<<"max depth "<<(print_options.max_depth.has_value() ? std::to_string(*print_options.max_depth) : "infinite");

    FileObjectPrintor printor{print_options};
    printor.print();

    return 0;
}
