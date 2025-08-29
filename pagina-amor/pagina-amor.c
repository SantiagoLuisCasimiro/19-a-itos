#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX 5000

int main() {
    char titulo[200];
    char texto[MAX];
    char nombreImagen[200];
    char carpetaOrigen[300];
    FILE *f;

    // Crear estructura lista para GitHub Pages directamente en la raíz
#ifdef _WIN32
    system("mkdir img");
#else
    system("mkdir -p img");
#endif

    printf("Escribe el titulo de tu pagina de amor: ");
    fgets(titulo, sizeof(titulo), stdin);
    titulo[strcspn(titulo, "\n")] = 0;

    printf("\nEscribe tu mensaje de amor (finaliza con <END> en una linea):\n");
    texto[0] = '\0';
    while (1) {
        char linea[500];
        fgets(linea, sizeof(linea), stdin);
        if (strcmp(linea, "<END>\n") == 0 || strcmp(linea, "<END>") == 0) break;
        strcat(texto, linea);
    }

    printf("\nEscribe la ruta de la carpeta donde tienes tus imagenes: ");
    fgets(carpetaOrigen, sizeof(carpetaOrigen), stdin);
    carpetaOrigen[strcspn(carpetaOrigen, "\n")] = 0;

    // Crear index.html en la raíz del repositorio
    f = fopen("index.html", "w");
    if (!f) {
        printf("Error al crear index.html\n");
        return 1;
    }

    fprintf(f,
        "<!DOCTYPE html>\n"
        "<html lang=\"es\">\n"
        "<head>\n"
        "    <meta charset=\"UTF-8\">\n"
        "    <meta name=\"viewport\" content=\"width=device-width, initial-scale=1.0\">\n"
        "    <title>%s</title>\n"
        "    <link href=\"https://fonts.googleapis.com/css2?family=Great+Vibes&display=swap\" rel=\"stylesheet\">\n"
        "    <style>\n"
        "        body {\n"
        "            background: url('https://images.unsplash.com/photo-1509042239860-f550ce710b93') no-repeat center center fixed;\n"
        "            background-size: cover;\n"
        "            font-family: 'Great Vibes', cursive;\n"
        "            color: white;\n"
        "            text-align: center;\n"
        "            padding: 20px;\n"
        "        }\n"
        "        h1 { font-size: 3em; text-shadow: 2px 2px 5px #800080; }\n"
        "        p { font-size: 1.5em; background: rgba(128,0,128,0.5); padding: 15px; border-radius: 15px; }\n"
        "        .galeria img { max-width: 90%%; margin: 10px; border-radius: 20px; box-shadow: 0px 4px 10px rgba(0,0,0,0.5); transition: transform 0.3s; }\n"
        "        .galeria img:hover { transform: scale(1.1); }\n"
        "        @media(max-width:768px){ h1{font-size:2em;} p{font-size:1.2em;} }\n"
        "    </style>\n"
        "</head>\n"
        "<body>\n"
        "    <h1>%s</h1>\n"
        "    <p>%s</p>\n"
        "    <div class=\"galeria\">\n",
        titulo, titulo, texto);

    printf("\nAgrega nombres de imagenes de la carpeta (ejemplo: foto1.jpg). Termina con <END>:\n");
    while (1) {
        fgets(nombreImagen, sizeof(nombreImagen), stdin);
        nombreImagen[strcspn(nombreImagen, "\n")] = 0;
        if (strcmp(nombreImagen, "<END>") == 0) break;
        if (strlen(nombreImagen) > 0) {
            char comando[600];
#ifdef _WIN32
            sprintf(comando, "copy \"%s\\%s\" img\\", carpetaOrigen, nombreImagen);
#else
            sprintf(comando, "cp \"%s/%s\" img/ 2>/dev/null", carpetaOrigen, nombreImagen);
#endif
            system(comando);
            fprintf(f, "        <img src=\"img/%s\" alt=\"foto\">\n", nombreImagen);
        }
    }

    fprintf(f, "    </div>\n</body>\n</html>");
    fclose(f);

    printf("\n✅ Pagina creada en la raiz lista para GitHub Pages.\n");
    printf("Sube todos los archivos y la carpeta img/ al repositorio y abre el link proporcionado por Pages.\n");

    return 0;
}
