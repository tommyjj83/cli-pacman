#include "CApplication.h"
#include "CInterface.h"

using namespace std;

int main() {
    srand(time(nullptr));   // Creates a seed for all random operations in the application

    try {   // Run the application
        shared_ptr<CInterface> interface = make_shared<CInterface>(CInterface{cin, cout});

        CApplication application{*interface};

        application.run();

        cout << "Thanks for playing :)" << endl;

    } catch (const runtime_error & e) {
        cout << e.what() << endl;
        cout << "Thanks for playing :)" << endl;
    } catch (const exception & e) {
        cerr << "Unexpected error occurred: " << endl;
        cerr << e.what() << endl;

        return 1;
    }

    return 0;
}
