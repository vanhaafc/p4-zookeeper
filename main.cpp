// Project Identifier: 3E33912F8BAA7542FC4A1585D2DB6FE0312615B9

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>
#include <fstream>

#include <getopt.h>
#include "Graph.hpp"

using namespace std;

// Everything the command line can change about a run. The defaults here are
// the spec's defaults, so an option that is never given just keeps its value.
struct Options {
    string mode;
};  // Options{}


// Print help for the user when requested.
// argv[0] is the name of the currently executing program
// TODO
void printHelp(const char *command) {
    cout << "Usage: " << command << " [options] < inputfile\n";
    cout << "Options:\n";
    cout << "  -h, --help                           Print this message and exit\n";
    cout << "  -m, --mode {MST|FASTTSP|OPTTSP}      Mode to run (MST, FASTTSP, or OPTTSP)\\n\n";
}  // printHelp()

// Member functions if needed

// Process the command line; there is no return value, but the Options
// struct is passed by reference and is modified by this function to send
// information back to the calling function.
void getOptions(int argc, char **argv, Options &options) {
    // These are used with getopt_long()
    opterr = static_cast<int>(false);  // Let us handle all error output for command line options
    int choice = 0;
    int index = 0;

    // NOLINTBEGIN: getopt predates C++ style, this usage is from `man getopt`
    option longOptions[] = {
        {"help",        no_argument,            nullptr,      'h'},
        {"mode",        required_argument,      nullptr,      'm'},
        {nullptr,       0,                      nullptr,      '\0'},
    };  // longOptions[]
    // NOLINTEND

    while ((choice = getopt_long(argc, argv, "hm:", static_cast<option *>(longOptions), &index)) != -1) {
        switch (choice) {
        case 'h':
            printHelp(*argv);
            exit(0);

        case 'm':
            options.mode = optarg;
            break;

        default:
            cerr << "Error: Unknown command line option\n";
            exit(1);

        }
    }

    // Check if mode requirement is missing
    if (options.mode.empty()) { 
      cerr << "Error: Missing required argument --mode / -m\\n"; 
      exit(1); 
    } 

    // Check if mode argument is valid
    if (options.mode != "MST" && options.mode != "FASTTSP" && options.mode != "OPTTSP") {
      cerr << "Error: Invalid mode specified\\n";
      exit(1);
    }
}  // getOptions()

int main(int argc, char *argv[]){
  ios_base::sync_with_stdio(false);

  cout << std::setprecision(2);
  cout << std::fixed;

  Options options;
  getOptions(argc, argv, options);

  Graph g;
  if(options.mode == "MST") g.mst();
  else if(options.mode == "FASTTSP") g.fasttsp(false);
  else if(options.mode == "OPTTSP") g.opttsp();

  return 0;
} // main()
