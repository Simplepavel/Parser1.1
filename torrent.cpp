#include "torrent.hpp"

bool download(lt::session &s1, const std::string &filename, const std::string &output_name)
{
    lt::add_torrent_params atp = lt::load_torrent_file(filename);
    atp.save_path = to_save;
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
        std::cout << std::setprecision(2) << status.progress * 100 << " %" << std::endl;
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

void make_session(const std::string &filename)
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

    bool is_succes;

    while (movie_names.peek() != EOF)
    {
        is_succes = false;
        response_html.open(_html);
        response_torrent.open(_torrent, std::ios::binary);
        std::getline(movie_names, name);
        fields.insert(6, name);
        post(response_html, base_post_url, fields);
        fields.erase(6, name.size());
        Parser_Tr *min_value = get_minimum(_html);
        if (min_value)
        {
            get(response_torrent, min_value->get_url());
            is_succes = download(s1, _torrent, name);
            delete min_value;
            if (is_succes)
            {
                convert_to_mp4(to_save + name, to_save + name + ".mp4");
            }
        }
        else
        {
            response_torrent.close();
        }
    }
}