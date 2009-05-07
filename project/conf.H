// Mark McKelvy (jmm0468)
// CMPS615

// ***************************************************************
// Modified from CajunBot 'cbutils' source code: 2009-04-22.
// Header file for conf.C. To read configure file and build a
// data structure of 'map' to store entries, and provide functions
// to get values for different entries defined in file
// Authors  Pablo Mejia, Suresh Golcoda
// ***************************************************************

#ifndef CONF_H
#define CONF_H

#include "utils.H"
#include <map>
#include <iostream>
#include <vector>

using namespace std;

namespace utils
{
	typedef string conf_entry_t;
};


template <typename T>
bool conf_value (utils::conf_entry_t &entry, T &value);


namespace utils
{
	class conf_t
	{
	public:

		conf_t();
		static string make_juggler_config_filename (string const &name);

		bool read (string const &filename);

		template <typename T>
		bool get (string const &name, T &value) const
		{
			utils::conf_entry_t entry;

			return (find (name, entry) &&
				conf_value (entry, value));
		}

		template <typename T>
		bool require (string const &name, T &value) const
		{
			utils::conf_entry_t entry;

			if (! find (name, entry))
				{ notify_missing (name); return false; }
			if (! conf_value (entry, value))
                                { notify_invalid (name); return false; }
			return true;
		}
	protected:
		string m_file_name;
		map<string, conf_entry_t> m_params;

		bool find (string const &name,
			   utils::conf_entry_t &entry) const;
		bool remove_quotes(string const &in_string,
				   string &out_string) const;

		void notify_missing (string const &name) const;
		void notify_invalid (string const &name) const;
	};
};


// Provide some common conf_value implementations
template <>
bool conf_value (utils::conf_entry_t &entry, bool &value);
template <>
bool conf_value (utils::conf_entry_t &entry, int &value);
template <>
bool conf_value (utils::conf_entry_t &entry, unsigned &value);
template <>
bool conf_value (utils::conf_entry_t &entry, float &value);
template <>
bool conf_value (utils::conf_entry_t &entry, double &value);
template <>
bool conf_value (utils::conf_entry_t &entry, string &value);
template <>
bool conf_value (utils::conf_entry_t &entry, vector<float> &value);
template <>
bool conf_value (utils::conf_entry_t &entry,
		 vector<utils::particle_position_rate_limit_t> &val);

#endif
