#include "parser.hpp"

Parser_Tr::Parser_Tr() : size(0), url("https://malosolka.org"), name("")
{}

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



Parser_Tr *get_minimum(const std::string &filename) // получение торрента ѝ минимальным размерным файлов
{
    std::vector<Parser_Tr *> all;
    std::ifstream file(filename);
    file.seekg(0, std::ios::end);
    size_t size = file.tellg();
    if (size <= 1300)
    {
        file.close();
        return nullptr;
    }
    file.seekg(0, std::ios::beg);
    std::string contains;
    contains.reserve(size);
    char k;
    std::ofstream check("check.txt");
    while (file.peek() != EOF)
    {
        file >> k;
        contains.push_back(k);
    }
    int start = contains.find("<tbody>") + 7;
    int end = contains.find("</tbody>") - 1;

    int left = contains.find("<tr>", start);
    int right = contains.find("</tr>", start);

    std::string part(right - left - 4, '\0');

    while (right < end)
    {
        part = contains.substr(left + 4, right - left - 4);
        Parser_Tr *new_elem = new Parser_Tr;
        bool flag = new_elem->parse(part); // где
        if (1.0 <= new_elem->get_size() && new_elem->get_size() <= 2.5 && flag)
        {
            all.push_back(new_elem);
        }
        else
        {
            delete new_elem;
        }
        left = right + 5;
        right = contains.find("</tr>", left);
    }
    if (all.empty())
    {
        return nullptr;
    }
    Parser_Tr *lesser = all[0];
    for (int i = 1; i < all.size(); ++i)
    {
        if (*all[i] < *lesser)
        {
            lesser = all[i];
        }
    }

    for (auto i : all)
    {
        if (i != lesser)
        {
            delete i;
        }
    }
    file.close();
    return lesser;
}