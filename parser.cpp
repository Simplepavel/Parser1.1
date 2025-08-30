#include "parser.hpp"

Parser_Tr::Parser_Tr() : size(0), url("https://malosolka.org"), name("")
{
}

void Parser_Tr::parse(const std::string &argv)
{
    int count_arrow = 0;
    std::string str_size;
    int i = 0;
    for (; i < argv.size(); ++i)
    {
        if (argv[i] == '>' || argv[i] == '<')
        {
            ++count_arrow;
        }
        else if (count_arrow == 10 && argv[i] != 'G')
        {
            str_size.push_back(argv[i]);
        }
        else if (argv[i] == 'G' && count_arrow == 10)
            break;
    }
    size = std::atof(str_size.c_str());
    // std::cout << "Size: " << size << " GB" <<'\n';
    int start = argv.find("href", i) + 6;
    int end = argv.find('>', start) - 1;
    url.reserve(end - start);
    url.append(argv, start, end - start);
}
