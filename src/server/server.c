#include <fcgi_stdio.h>
#include <stdlib.h>

int main(void) {
    while (FCGI_Accept() >= 0) {
        printf("Content-type: text/html\r\n\r\n");
        printf("<html><body>\n");
        printf("<h1>Hello, World!</h1>\n");
        printf("</body></html>\n");
    }
    return 0;
}