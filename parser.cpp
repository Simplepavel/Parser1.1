#include "parser.hpp"

Parser_Tr::Parser_Tr() : size(0), url("https://malosolka.org"), name("")
{
}

bool Parser_Tr::parse(const std::string &argv)
{
    int count_arrow = 0;
    std::string str_size;
    int i = 0;
    double k = 1024.0;
    for (; i < argv.size(); ++i)
    {
        if (argv[i] == '>' || argv[i] == '<')
        {
            ++count_arrow;
        }
        else if (count_arrow == 10 && argv[i] != 'G' && argv[i] != 'M')
        {
            str_size.push_back(argv[i]);
        }
        else if (count_arrow == 10 && argv[i] == 'G')
        {
            size = std::atof(str_size.c_str());
            break;
        }
        else if (count_arrow == 10 && argv[i] == 'M')
        {
            size = std::atof(str_size.c_str());
            size /= k;
            break;
        }
    }
    int start = argv.find("href", i) + 6;
    int end = argv.find('>', start) - 1;
    if (end == std::string::npos || start == std::string::npos){return false;}
    if (end < start){return false;}
    url.append(argv, start, end - start);
    return true;
}
