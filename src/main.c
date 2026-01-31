#include "hal/hal.h"
#include "app/app.h"

// Platform-independent main
int main(void) {
    hal_init();
    app_init();
    
    // Dispatch to app-specific code
    while (1) {
        app_loop();
    }
    
    return 0;
}
