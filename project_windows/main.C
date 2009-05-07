// Mark McKelvy (jmm0468)
// CMPS615

#include <vrj/Kernel/Kernel.h>
//#include <libgen.h>
#include <string>
#include <vector>
#include "common.H"
#include "main_app.H"

using namespace std;
using namespace vrj;
using namespace utils;

char const *progname;

void print_usage ()
{
	printf ("\nUsage: %s <options>\n", progname);
	printf ("\t[-c file]\t Configuration file path.\n");
	printf ("\n\n");
}

int main(int argc, char* argv[])
{

	//int opt;
	bool usage_error = false;
	conf_t conf;

	progname = "vrproj";
	//progname = basename (argv[0]);
	glutInit (&argc, argv);

	if (!conf.read ("C:\\Users\\jmm0468\\project\\config.txt"))
	{
		printf ("Couldn't read standard configuration file 'config.txt'. This might be ok.\n");
	}

	/*
	while ((opt = getopt (argc, argv, "c:?")) != -1 && !usage_error)
	{
		switch (opt)
		{
		case 'c':
			if (!conf.read (optarg))
				printf ("Couldn't read configuration file '%s'.\n",
					optarg);
			break;
		case '?':
			usage_error = true;
			break;
		}
		if (usage_error)
		{
			print_usage ();
			exit (0);
		}
	}
	*/


	// Allocate the kernel object and the application object

	// Get the kernel
	Kernel* kernel = Kernel::instance();
	// Instantiate an instance of the app
	main_app_t* application = new main_app_t (conf);

	vector<string> juggler_confs;
	printf ("Juggler configuration search path: '%s'.\n",
		conf_t::make_juggler_config_filename ("").c_str ());
	string juggler_conf_file;
	conf.require ("juggler_conf_file", juggler_conf_file);
	if (read_file (juggler_conf_file, juggler_confs))
	{
		for (unsigned i = 0; i < juggler_confs.size (); i++)
		{
			juggler_confs[i] = conf_t::make_juggler_config_filename (juggler_confs[i]);
			printf ("%s: Loading juggler config: '%s'\n",
				progname,
				juggler_confs[i].c_str ());
			kernel->loadConfigFile (juggler_confs[i].c_str ());
		}
	}
	else
	{
		fprintf (stderr, "%s: Error reading juggler configs file '%s'.\n",
			 progname, juggler_conf_file.c_str());
	}

	// Start the kernel running
	printf ("Starting kernel.\n");
	kernel->start();
	printf ("Started kernel.\n");

	// Give the kernel an application to execute
	kernel->setApplication(application);
	printf ("Application loaded.\n");

	// Keep thread alive and waiting
	kernel->waitForKernelStop();
	printf ("Quitting program.\n");

	delete application;
	return 0;
}
