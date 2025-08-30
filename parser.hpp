#include <string>
#include <cstdlib>
#include <iostream>
class Parser_Tr
{
private:
    double size;
    std::string url;
    std::string name;

public:
    Parser_Tr();
    void parse(const std::string &);
    double get_size() { return size; }
    std::string& get_url() { return url; }
    bool operator<(const Parser_Tr& arvg) { return size < arvg.size;}
};