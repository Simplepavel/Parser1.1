#include "parser.hpp"
#include <curl/curl.h>
#include <fstream>
#include <string>
#include <vector>
#include <windows.h>

#include <libtorrent/session.hpp>
#include <libtorrent/add_torrent_params.hpp>
#include <libtorrent/alert.hpp>
#include <libtorrent/torrent_handle.hpp>
#include <libtorrent/load_torrent.hpp>
#include <libtorrent/torrent_status.hpp>

size_t write_data(char *data, size_t size_chunk, size_t count_chunk, std::ofstream *buffer)
{
    if (buffer)
    {
        buffer->write(data, size_chunk * count_chunk);
        return size_chunk * count_chunk;
    }
    return 0;
}

bool is_valid(char t)
{
    return -127 <= t && t <= 128 && t != '\n' && t != '\t' && t != ' ';
}

bool post(std::ofstream &result, const std::string &url, std::string &fields)
{
    CURL *connection = curl_easy_init();
    curl_easy_setopt(connection, CURLOPT_POST, 1);
    curl_easy_setopt(connection, CURLOPT_POSTFIELDS, fields.c_str());
    curl_easy_setopt(connection, CURLOPT_URL, url.c_str());

    // curl_easy_setopt(connection, CURLOPT_HEADERDATA, &result);
    // curl_easy_setopt(connection, CURLOPT_HEADERFUNCTION, write_data);

    curl_easy_setopt(connection, CURLOPT_WRITEDATA, &result);
    curl_easy_setopt(connection, CURLOPT_WRITEFUNCTION, write_data);

    curl_easy_setopt(connection, CURLOPT_FOLLOWLOCATION, 1);
    CURLcode response = curl_easy_perform(connection);
    curl_easy_cleanup(connection);
    bool flag = (response == CURLE_OK);
    if (!flag)
    {
        std::cout << curl_easy_strerror(response) << '\n';
    }
    result.close();
    return flag;
}

bool get(std::ofstream &result, const std::string &url) // делает запроѝ на ѝайт и запиѝывает его ответ в result параметр
{
    CURL *connection = curl_easy_init();
    curl_easy_setopt(connection, CURLOPT_URL, url.c_str());
    curl_easy_setopt(connection, CURLOPT_WRITEDATA, &result);
    curl_easy_setopt(connection, CURLOPT_WRITEFUNCTION, write_data);
    curl_easy_setopt(connection, CURLOPT_FOLLOWLOCATION, 1);
    CURLcode response = curl_easy_perform(connection);
    curl_easy_cleanup(connection);
    bool flag = (response == CURLE_OK);
    if (!flag)
    {
        std::cout << curl_easy_strerror(response) << '\n';
    }
    result.close();
    return flag;
}

bool download(lt::session &s1, const std::string &filename, const std::string &output_name)
{
    lt::add_torrent_params atp = lt::load_torrent_file(filename);
    atp.save_path = "ToSave/";
    lt::torrent_handle handle = s1.add_torrent(atp);
    handle.rename_file(0, output_name);
    lt::torrent_status status = handle.status();

    std::cout << "Name: " << status.name << std::endl;
    std::cout << "Size: " << status.total / (1024 * 1024) << "Mb\n";

    std::chrono::steady_clock::time_point start = std::chrono::steady_clock::now();
    std::chrono::duration duration = std::chrono::seconds(10);
    unsigned long long last_state = status.total_done;
    while (!status.is_finished)
    {
        std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
        if (end - start >= duration)
        {
            if (last_state == status.total_done)
            {
                break;
            }
            else
            {
                start = std::chrono::steady_clock::now();
                last_state = status.total_done;
            }
        }
        std::this_thread::sleep_for(std::chrono::seconds(2));
        status = handle.status();
    }
    if (status.is_finished)
    {
        std::cout << "Torrent " << output_name << " has been dowloaded!\n";
    }
    else
    {
        std::cout << "Torrent " << output_name << " has not been dowloaded! Something went wrong!\n";
    }
    return status.is_finished;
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
        if (new_elem->get_size() >= 1.0 && flag)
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

void func(const std::string &filename)
{
    std::ifstream movie_names(filename);
    std::string name;
    std::string fields = "fraza=&search_ok=go_search";
    std::string base_post_url = "https://malosolka.org/engine/modules/search-torrents/search.php";
    std::string base_get_url = "https://malosolka.org";

    std::string _html = "response_html";
    std::string _torrent = "response_torrent";

    std::ofstream response_html;
    std::ofstream response_torrent;

    lt::settings_pack settings;
    settings.set_str(lt::settings_pack::listen_interfaces, "0.0.0.0:49200-49210");
    lt::session s1(settings);

    while (movie_names.peek() != EOF)
    {
        response_html.open(_html);
        response_torrent.open(_torrent, std::ios::binary);
        std::getline(movie_names, name);
        fields.insert(6, name);
        std::cout << fields << '\n';
        post(response_html, base_post_url, fields);
        fields.erase(6, name.size());
        Parser_Tr *min_value = get_minimum(_html);
        if (min_value)
        {
            get(response_torrent, min_value->get_url());
            download(s1, _torrent, name);
            delete min_value;
        }
        else
        {
            response_torrent.close();
        }
    }
}

int main()
{
    func("movies_names.txt");
    return 0;
}
