// Mark McKelvy (jmm0468)
// CMPS615

// ***************************************************************
// Modified from CajunBot 'cbutils' source code: 2009-04-22.
// Program to read specified configure file and build a internal
// data structure using 'map' to store entries, and provide functions
// to extract values for different entries defined in file
// Authors  Pablo Mejia, Suresh Golcoda

// Program can handle bool, int, double, string values from file

// Probs: Gives segmentation error if config file contains only
// 	entry name without any value. (could be from improper usage
//	of strings)
// ***************************************************************

#include "conf.H"

#include <cstdlib>
#include <cstring>
#include <fstream>
#include <cassert>


using namespace std;

utils::conf_t::conf_t()
{
}

string utils::conf_t::make_juggler_config_filename (string const &name)
{
	//char const *dir_part = getenv ("VJ_CFG_PATH");
	return string ("C:\\Users\\jmm0468\\project\\juggler_config_files") + '\\' + name;
}

bool utils::conf_t::read (string const &filename)
{
	ifstream infile (filename.c_str ());

	printf("INFILE GOOD? %u\n", infile.good());
	if (! infile.good ()) return false;

	m_file_name = filename;

	string indata;
	const char delimiters[] = " =\t\n";

	while (getline (infile, indata))
	{
		if (indata[0] == ';' || indata[0] == '#' || indata[0] == '\0')
			continue;

		char str[256];

		strcpy (str, indata.c_str ());

		char *ch_key = strtok (str, delimiters);

		if (! ch_key) continue;
		if (ch_key[0] == ';' || ch_key[0] == '#' || ch_key[0] == '\0')
			continue;

		char *ch_val = strtok (NULL, delimiters);

		if (! ch_val) continue;

		m_params[string (ch_key)] = conf_entry_t  (ch_val);
	}
	infile.close ();
	return true;
}

bool utils::conf_t::find (string const &name, utils::conf_entry_t &entry) const
{

  	const char *envvalue = getenv (("CB_"+name).c_str());

	if (envvalue)
  	{
      		entry = envvalue;
      		return true;
      	}

        map<string, conf_entry_t>::const_iterator iter = m_params.find (name);

	if (iter == m_params.end ()) return false;

	utils::conf_entry_t quoted_entry = iter->second;
	return remove_quotes (quoted_entry, entry);
}

bool utils::conf_t::remove_quotes(string const &in_string,
				  string &out_string) const
{
	if (in_string[0] != '\'' || in_string [in_string.length() - 1] != '\'')
		return false;
	out_string = in_string.substr (1, in_string.length () - 2);
	return true;
}

void utils::conf_t::notify_missing (string const &name) const
{
	cerr << "Missing '" << name << "' entry in (" << m_file_name << ")\n";
}

void utils::conf_t::notify_invalid (string const &name) const
{
	cerr << "Invalid '" << name << "' entry in (" << m_file_name << ")\n";
}

template <>
bool conf_value (utils::conf_entry_t &entry, bool &value)
{
	if (entry.empty ()) return false;

	if (entry == "y" || entry == "yes" || entry == "true" ||
	    entry == "Y" || entry == "YES" || entry == "TRUE")
		value = true;
	else if (entry == "n" || entry == "no" || entry == "false" ||
		 entry == "N" || entry == "NO" || entry == "FALSE")
		value = false;
	else return false;
	return true;
}

template <>
bool conf_value (utils::conf_entry_t &entry, int &value)
{
	if (entry.empty ()) return false;
	return sscanf (entry.c_str (), "%d", &value) == 1;
}

template <>
bool conf_value (utils::conf_entry_t &entry, unsigned &value)
{
	if (entry.empty ()) return false;
	return sscanf (entry.c_str (), "%u",&value) == 1;
}

template <>
bool conf_value (utils::conf_entry_t &entry, float &value)
{
	if (entry.empty ()) return false;
	return sscanf (entry.c_str (), "%f", &value) == 1;
}

template <>
bool conf_value (utils::conf_entry_t &entry, double &value)
{
	if (entry.empty ()) return false;
	return sscanf (entry.c_str (), "%lf", &value) == 1;
}

template <>
bool conf_value (utils::conf_entry_t &entry, string &value)
{
	if (entry.empty ()) return false;
	value = entry;
	return true;
}

template <>
bool conf_value (utils::conf_entry_t &entry,
		 vector<float> &value)
{
	if (entry.empty ()) return false;

	char buf[256];
	char const *token;
	char const *delimiters = " ,:";

	strcpy (buf, entry.c_str ());
	token = strtok (buf, delimiters);

	while (token)
	{
		float tmp;
		sscanf (token, "%f", &tmp);
		value.push_back (tmp);
		token = strtok (NULL, delimiters);
	}
	return true;
}

template <>
bool conf_value (utils::conf_entry_t &entry,
		 vector<utils::particle_position_rate_limit_t> &val)
{
	if (entry.empty ()) return false;

	char buf[256];
	char const *token;
	char const *delimiters = " ,";

	strcpy (buf, entry.c_str ());
	token = strtok (buf, delimiters);

	while (token)
	{
		utils::particle_position_rate_limit_t tmp;
		sscanf (token, "%f:%f ", &tmp.spline_s_val, &tmp.limit_val);
		val.push_back (tmp);
		token = strtok (NULL, delimiters);
	}
	return true;
}
