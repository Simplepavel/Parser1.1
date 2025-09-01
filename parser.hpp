#include <string>
#include <cstdlib>
#include <iostream>
#include <vector>
#include <fstream>



class Parser_Tr
{
private:
    double size;
    std::string url;
    std::string name;

public:
    Parser_Tr();
    bool parse(const std::string &);
    double get_size() { return size; }
    std::string& get_url() { return url; }
    bool operator<(const Parser_Tr& arvg) { return size < arvg.size;}
};

Parser_Tr *get_minimum(const std::string &filename);