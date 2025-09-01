#include "parser.hpp"
#include "convertor.hpp"
#include "request.hpp"
#include <iomanip>
#include <fstream>
#include <string>
#include <iostream>
#include <libtorrent/session.hpp>
#include <libtorrent/add_torrent_params.hpp>
#include <libtorrent/alert.hpp>
#include <libtorrent/torrent_handle.hpp>
#include <libtorrent/load_torrent.hpp>
#include <libtorrent/torrent_status.hpp>

const std::string to_save = "ToSave/";

bool download(lt::session &s1, const std::string &filename, const std::string &output_name);
void make_session(const std::string &filename);