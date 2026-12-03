#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct S_Evento {
    char tipo_sensor[20];
    float valor;
    int tiempo_simulado;
};
typedef struct S_Evento Evento;

struct S_Grupo {
    Evento* eventos;
    int cantidad_eventos;
    struct S_Grupo* siguiente;
};
typedef struct S_Grupo Grupo;

struct S_Comando {
    char nombre[50];
    struct S_Comando* siguiente;
};
typedef struct S_Comando Comando;

Comando* frente = NULL;
Comando* final = NULL;

Comando* pila = NULL;

void encolar(char nombre[]) {
    Comando* nuevo = (Comando*)malloc(sizeof(Comando));

    if (nuevo == NULL) {
        printf("Error al asignar memoria.\n");
        return;
    }

    strcpy(nuevo->nombre, nombre);
    nuevo->siguiente = NULL;

    if (frente == NULL) {
        frente = nuevo;
        final = nuevo;
    } else {
        final->siguiente = nuevo;
        final = nuevo;
    }

    printf("Comando agregado a la cola.\n");
}

void ejecutarCola() {
    while (frente != NULL) {
        Comando* actual = frente;

        frente = frente->siguiente;

        if (frente == NULL) {
            final = NULL;
        }

        printf("Ejecutando comando: %s\n", actual->nombre);
        
        actual->siguiente = pila;
        pila = actual;
    }
}

void deshacerComando() {
    if (pila == NULL) {
        printf("No hay comandos para deshacer.\n");
        return;
    }

    Comando* actual = pila;

    printf("Deshaciendo comando: %s\n", actual->nombre);

    pila = pila->siguiente;

    free(actual);
}
//esa wea del 15 creo xdd, recurcion 
void eventoRe(Grupo* actual, int num) {
    if (actual == NULL) {
        return; 
    }printf("Evento %d | Tipo de sensor: %s | Valor: %.2f | Tiempo simulado: %d\n", num,
           actual->eventos[0].tipo_sensor,
           actual->eventos[0].valor,
           actual->eventos[0].tiempo_simulado);
    eventoRe(actual->siguiente, num + 1);
}
//búsqueda binaria
int busquedaBi (float tabla[], int m, float clave) {
    int ini = 0, fin = m - 1;
    while (ini <= fin) {
        int med = (ini + fin) / 2;
        if (tabla[med] == clave) {
            return med; 
        } else if (tabla[med] < clave) {
            ini = med + 1; 
        } else {
            fin = med - 1; 
        }
    }
    return -1; 
}
//16 ordenaniento burbuja yay
void BubbleLauncher(float* cae, int s){
    for (int i= 0; i<s-1;i++ ){
        for (int e=0; e<s-1-i; e++){
            if (cae[e]<cae[e+1]){
                float EIMMY=cae[e];
                cae[e]=cae[e+1];
                cae[e+1]=EIMMY;
            }
        }
    }
}

//fin eso afuera xd

int main(){
    int opcion;
    int intentos_invalidos = 0;
    int primis = 1;
    int salida = 0;
    float* lecturas = (float*)malloc(100 * sizeof(float));
    if (lecturas == NULL) {
        printf("Error al asignar memoria.\n");
        return 1;
    }
    float* Lec = lecturas;
    int contador = 0;
    Grupo* lista = NULL;
    float calibraciones[]={10,15,20,25,30,35,40,45,50,55,60,65,70, 75,80,85,90,95};
    int calibrar= 18;
    do {
        if (!primis){
            char respuesta[10];
            int es_no = 0, intentos_sn = 0;
            while (1){
            printf("¿Deseas realizar otra operación? (s/n): \n");
            scanf("%9s", respuesta);
            if (strcmp(respuesta, "s") == 0 || strcmp(respuesta, "S") == 0 || strcmp(respuesta, "si") == 0 || strcmp(respuesta, "SI") == 0 || strcmp(respuesta, "Si") == 0) {
                es_no = 0;
                break;
            } else if (strcmp(respuesta, "n") == 0 || strcmp(respuesta, "N") == 0 || strcmp (respuesta, "no") == 0 || strcmp(respuesta, "NO") == 0) {
                es_no = 1;
                break;
            } else {
                intentos_sn ++;
                printf("Ingresa algo valido\n");
                if (intentos_sn >= 3){
                    printf("Haz superado el límite de 3 intentos invalidos. Cerrando el programa...\n");
                    es_no = 1;
                    break;
                }
            }
        }
        if (es_no){
                printf("Generando reporte final...\n");
            //reporte 
                printf("Reporte final:\n");
                if (contador==0){
                    printf("No hay lecturas registradas\n");
                }else{
                    BubbleLauncher(lecturas,contador);
                    printf("Lecturas ordenadas de mayor a menor\n");
                    printf("Total de lecturas %d \n",contador);
                for (int i=0; i<contador; i++){
                    printf("  %d | %.2f\n", i + 1, lecturas[i]);
                    }
                }
            printf("\nHistorial de Alertas\n");
            if (lista == NULL) {
                printf("No hay alertas registradas.\n");
                
            } else{
                eventoRe(lista, 1);
            int c_presion = 0, c_aceite = 0, c_temp = 0, c_ruedas = 0, c_voltaje = 0;
                Grupo* aux_rep = lista;
                while (aux_rep != NULL) {
                    for (int i = 0; i < aux_rep->cantidad_eventos; i++) {
                        if (strcmp(aux_rep->eventos[i].tipo_sensor, "Presion") == 0) c_presion++;
                        else if (strcmp(aux_rep->eventos[i].tipo_sensor, "Aceite") == 0) c_aceite++;
                        else if (strcmp(aux_rep->eventos[i].tipo_sensor, "Temperatura") == 0) c_temp++;
                        else if (strcmp(aux_rep->eventos[i].tipo_sensor, "Ruedas") == 0) c_ruedas++;
                        else if (strcmp(aux_rep->eventos[i].tipo_sensor, "Voltaje") == 0) c_voltaje++;
                    }
                    aux_rep = aux_rep->siguiente;
                }
                printf("\nTotal por tipo de sensor:\n");
                printf("Presion: %d | Aceite: %d | Temperatura: %d | Ruedas: %d | Voltaje: %d\n",
                       c_presion, c_aceite, c_temp, c_ruedas, c_voltaje);
            }
            //reporte finalll
                salida = 1;
                break;
            }
        }
        primis = 0;
        printf("======Estación vigia======\n");
        printf("1. Captura lectura de sensor\n");
        printf("2. Mostrar lecturas y estadisticas\n");
        printf("3. Ver registro de eventos/alertas\n");
        printf("4. Enviar comando al actuador\n");
        printf("5. Deshacer ultimo comando\n");
        printf("6. Generar reporte final\n");
        printf("7. Tabla de calibraciones\n");
        printf("0. Salir\n");
        printf("Ingresa tu opcion: ");
        
        if (scanf("%d", &opcion) != 1) {
            intentos_invalidos++;
            printf("Entrada no válida. Por favor, ingresa un número.\n");
            while (getchar() != '\n');
            if (intentos_invalidos >= 3){
                printf("Haz superado el límite de 3 intentos inválidos. Cerrando el programa...\n");
                printf("Generando reporte final...\n");
                //reporte final
                printf("Reporte final:\n");
                if (contador==0){
                    printf("No hay lecturas registradas\n");
                    
                }else{
                    BubbleLauncher(lecturas,contador);
                    printf("Lecturas ordenadas de mayor a menor\n");
                    printf("Total de lecturas %d \n",contador);
                for (int i=0; i<contador; i++){
                    printf("  %d | %.2f\n", i + 1, lecturas[i]);
                   }
                }
            printf("\nHistorial de Alertas\n");
            if (lista == NULL) {
                printf("No hay alertas registradas.\n");
                
            } else{
                eventoRe(lista, 1);
            int c_presion = 0, c_aceite = 0, c_temp = 0, c_ruedas = 0, c_voltaje = 0;
                Grupo* aux_rep = lista;
                while (aux_rep != NULL) {
                    for (int i = 0; i < aux_rep->cantidad_eventos; i++) {
                        if (strcmp(aux_rep->eventos[i].tipo_sensor, "Presion") == 0) c_presion++;
                        else if (strcmp(aux_rep->eventos[i].tipo_sensor, "Aceite") == 0) c_aceite++;
                        else if (strcmp(aux_rep->eventos[i].tipo_sensor, "Temperatura") == 0) c_temp++;
                        else if (strcmp(aux_rep->eventos[i].tipo_sensor, "Ruedas") == 0) c_ruedas++;
                        else if (strcmp(aux_rep->eventos[i].tipo_sensor, "Voltaje") == 0) c_voltaje++;
                    }
                    aux_rep = aux_rep->siguiente;
                }
                printf("\nTotal por tipo de sensor:\n");
                printf("Presion: %d | Aceite: %d | Temperatura: %d | Ruedas: %d | Voltaje: %d\n",
                       c_presion, c_aceite, c_temp, c_ruedas, c_voltaje);
            }
                break;
            }
            continue;
        }
        if (opcion >= 0 && opcion <= 7){
            intentos_invalidos = 0;
        }

        if (opcion == 1) {
            // lectura del sensor
            if (contador < 100){
                float valor_temp;
                int intentos_lec = 0, entrada_val= 0;
                while (1){
                printf("Capturando lectura de sensor...\n");
                printf("Ingresa el valor númerico (Máximo 1000): ");
                if (scanf("%f", &valor_temp) != 1){
                    intentos_lec++;
                    printf("Entrada no valida. Ingresa un número correcto.\n");
                    while (getchar() != '\n');
                } else if (valor_temp > 1000.0f || valor_temp < -1000.0f){
                    intentos_lec++;
                    printf("El valor excede el límite permitido. \n");
                    while (getchar() != '\n');
                } else {
                    while (getchar() != '\n');
                    entrada_val = 1;
                    break;
                }
                if (intentos_lec >= 3){
                    printf("Haz superado el límite de 3 intentos inválidos. Cerrando el programa...\n");
                    salida = 1;
                    break;
                }
            }
            if (salida){
                break;
            }
            if (entrada_val){
            *Lec = valor_temp;
                
                if (*Lec > 50.0f) {
                    printf("La lectura supera el umbral, wiu wiu.\n");

                    Grupo* nuevo_nodo = (Grupo*)malloc(sizeof(Grupo));
                    if (nuevo_nodo != NULL) { 
                        nuevo_nodo->eventos = (Evento*)malloc(sizeof(Evento));
                        if (nuevo_nodo->eventos != NULL) {
                            nuevo_nodo->cantidad_eventos = 1;
                            char tipo_ingresado[30];
                            int intentos_tipo = 0, tipo_ok = 0;
                            while(1){
                                printf("Tipos de sensores disponibles: Presion, Aceite, Temperatura, Ruedas y Voltaje.\n");
                                printf("Ingresa el tipo de sensor (sin espacios): ");
                                scanf("%s", tipo_ingresado);
                                while (getchar() != '\n');
                                if (strcmp(tipo_ingresado, "Presion") == 0 ||strcmp(tipo_ingresado, "presion") == 0 || strcmp(tipo_ingresado, "Presión") == 0 || strcmp(tipo_ingresado, "presión") == 0){
                                    strcpy(nuevo_nodo->eventos[0].tipo_sensor,"Presion");
                                    tipo_ok = 1;
                                    break;
                                } else if (strcmp(tipo_ingresado, "Aceite") == 0 ||strcmp(tipo_ingresado, "aceite") == 0){
                                    strcpy(nuevo_nodo->eventos[0].tipo_sensor,"Aceite");
                                    tipo_ok = 1;
                                    break;
                            } else if (strcmp(tipo_ingresado, "Temperatura") == 0 ||strcmp(tipo_ingresado, "temperatura") == 0){
                                    strcpy(nuevo_nodo->eventos[0].tipo_sensor,"Temperatura");
                                    tipo_ok = 1;
                                    break;
                            } else if (strcmp(tipo_ingresado, "Ruedas") == 0 ||strcmp(tipo_ingresado, "ruedas") == 0){
                                    strcpy(nuevo_nodo->eventos[0].tipo_sensor,"Ruedas");
                                    tipo_ok = 1;                                    
                                    break;
                            } else if (strcmp(tipo_ingresado, "Voltaje") == 0 ||strcmp(tipo_ingresado, "voltaje") == 0){
                                    strcpy(nuevo_nodo->eventos[0].tipo_sensor,"Voltaje");
                                    tipo_ok = 1;                                    
                                    break;
                            } else {
                                intentos_tipo++;
                                printf("Tipo de sensor no válido. Intenta de nuevo.\n");
                                if (intentos_tipo >= 3){
                                    printf("Haz superao el límite de 3 intentos inválidos. Cerrando el programa...\n");
                                    salida = 1;
                                    break;
                                }
                            }
                        }
                        if (salida){
                            free(nuevo_nodo->eventos);
                            free(nuevo_nodo);
                            break;
                        }
                        if (tipo_ok){
                        nuevo_nodo->eventos[0].valor = *Lec;
                        while (1){
                            printf("Ingresa el tiempo de tu simulación (minutos): \n");
                            if (scanf("%d", &nuevo_nodo->eventos[0].tiempo_simulado) == 1 && nuevo_nodo->eventos[0].tiempo_simulado >= 0){
                                while (getchar() != '\n');
                                break;
                            }
                            printf("Ingresa un número válido para los minutos.\n");
                            while (getchar() != '\n');
                        }
                        nuevo_nodo->siguiente = lista;
                        lista = nuevo_nodo;
                        printf("Ya quedo.\n");
                }
            }
        }
                Lec++;
                contador++;
                printf("¡Lectura capturada!\n");
    }
            } else {
                printf("Se ha alcanzado el límite de lecturas.\n");
            }
        }
        } else if (opcion == 2) {
            // lecturas y estadísticas
            printf("Mostrando lecturas y estadísticas...\n");
            if (contador == 0) {
                printf("No hay lecturas registradas.\n");
            } else {
                float suma = 0;
                float max = lecturas[0];
                float min = lecturas[0];
                for (int i = 0; i < contador; i++){
                    suma += lecturas[i];
                    if (lecturas[i] > max) {
                        max = lecturas[i];
                    }
                    if (lecturas[i] < min) {
                        min = lecturas[i];
                    }
                }
                printf("Estadísticas:\n");
                printf("Promedio: %.2f\n", suma / contador);
                printf("Máximo: %.2f\n", max);
                printf("Mínimo: %.2f\n", min);
            }
        } else if (opcion == 3) { 
            printf("Ver registro de eventos/alertas...\n");
            // registro de eventos/alertas
            if (lista == NULL) {
                printf("No hay eventos registrados.\n");
            } else {
                int op2, intentos_op2 = 0;
                while (1){
                printf("1. Recorrer y mostrar eventos.\n");
                printf("2. Buscar un evento por tipo de sensor.\n");
                printf("3. Elimina un evento.\n");
                printf("Ingresa tu opción: ");
                if(scanf("%d", &op2) != 1 || op2 < 1 || op2 > 3){
                    intentos_op2++;
                    printf("Opción no válida. Ingresa 1, 2 o 3.\n");
                    while (getchar() != '\n');
                    if (intentos_op2 >= 3){
                        printf("Haz superado el límite de 3 intentos inválidos. Cerrando el programa...\n");
                        salida = 1;
                        break;
                    }
                } else {
                    while (getchar() != '\n');
                    break;
                }
            }
            if (salida){
                break;
            }

                if (op2 == 1) {
                    eventoRe(lista, 1);
                    
                }else if (op2 == 2) {
                    char buscar_tipo[20], entrada_tipo[20];
                    int tipo_valido = 0;
                    while (!tipo_valido){
                        printf("Tipos disponibles: Presión, Aceite, Temperatura, Ruedas y Voltaje. \n");
                    printf("Ingresa el tipo de sensor a buscar (sin espacios): \n");
                    scanf("%s", entrada_tipo);
                    while (getchar() != '\n');
                    if (strcmp(entrada_tipo, "Presion") == 0 || strcmp(entrada_tipo, "presion") == 0 ||
                            strcmp(entrada_tipo, "Presión") == 0 || strcmp(entrada_tipo, "presión") == 0) {
                            strcpy(buscar_tipo, "Presion");
                            tipo_valido = 1;
                        } else if (strcmp(entrada_tipo, "Aceite") == 0 || strcmp(entrada_tipo, "aceite") == 0) {
                            strcpy(buscar_tipo, "Aceite");
                            tipo_valido = 1;
                        } else if (strcmp(entrada_tipo, "Temperatura") == 0 || strcmp(entrada_tipo, "temperatura") == 0) {
                            strcpy(buscar_tipo, "Temperatura");
                            tipo_valido = 1;
                        } else if (strcmp(entrada_tipo, "Ruedas") == 0 || strcmp(entrada_tipo, "ruedas") == 0) {
                            strcpy(buscar_tipo, "Ruedas");
                            tipo_valido = 1;
                        } else if (strcmp(entrada_tipo, "Voltaje") == 0 || strcmp(entrada_tipo, "voltaje") == 0) {
                            strcpy(buscar_tipo, "Voltaje");
                            tipo_valido = 1;
                        } else {
                            printf("Tipo de sensor no válido. Intenta de nuevo.\n");
                        }
                    }

                    Grupo* actual = lista;
                    int encontrado = 0;
                    while (actual != NULL) {
                        for (int i = 0; i < actual->cantidad_eventos; i++) {
                            if (strcmp(actual->eventos[i].tipo_sensor, buscar_tipo) == 0) {
                                printf("Encontrado :D Tipo: %s | Valor %.2f | Tiempo: %d\n", actual->eventos[i].tipo_sensor, actual->eventos[i].valor,
                                    actual->eventos[i].tiempo_simulado);
                                encontrado++;
                            }
                        }
                        actual = actual->siguiente;
                    }
                    if (encontrado == 0) {
                        printf("No se encontraron eventos con el tipo '%s'.\n", buscar_tipo);
                    }
                } else if (op2 == 3) {
                    char eliminar_tipo[20], entrada_tipo[30];
                    int tipo_valido = 0;
                    while (!tipo_valido){
                        printf("Tipos disponibles: Presion, Aceite, Temperatura, Ruedas, Voltaje.\n");
                        printf("Ingresa el tipo de sensor del evento a eliminar: \n");
                        scanf("%29s", entrada_tipo);
                        while (getchar() != '\n');

                        if (strcmp(entrada_tipo, "Presion") == 0 || strcmp(entrada_tipo, "presion") == 0 ||
                            strcmp(entrada_tipo, "Presión") == 0 || strcmp(entrada_tipo, "presión") == 0) {
                            strcpy(eliminar_tipo, "Presion");
                            tipo_valido = 1;
                        } else if (strcmp(entrada_tipo, "Aceite") == 0 || strcmp(entrada_tipo, "aceite") == 0) {
                            strcpy(eliminar_tipo, "Aceite");
                            tipo_valido = 1;
                        } else if (strcmp(entrada_tipo, "Temperatura") == 0 || strcmp(entrada_tipo, "temperatura") == 0) {
                            strcpy(eliminar_tipo, "Temperatura");
                            tipo_valido = 1;
                        } else if (strcmp(entrada_tipo, "Ruedas") == 0 || strcmp(entrada_tipo, "ruedas") == 0) {
                            strcpy(eliminar_tipo, "Ruedas");
                            tipo_valido = 1;
                        } else if (strcmp(entrada_tipo, "Voltaje") == 0 || strcmp(entrada_tipo, "voltaje") == 0) {
                            strcpy(eliminar_tipo, "Voltaje");
                            tipo_valido = 1;
                        } else {
                            printf("Tipo de sensor no válido. Intenta de nuevo.\n");
                        }
                    }
                    int coincidencias = 0, indice_lista = 1;
                    Grupo* temp_g = lista;
                    printf("\nEventos encontrados de tipo '%s':\n", eliminar_tipo);
                    while (temp_g != NULL){
                        if(strcmp(temp_g->eventos[0].tipo_sensor, eliminar_tipo) == 0){
                            printf(" %d) Tipo: %s | Valor: %.2f | Tiempo: %d minutos\n", indice_lista, temp_g->eventos[0].tipo_sensor,temp_g->eventos[0].valor, temp_g->eventos[0].tiempo_simulado);
                            coincidencias++;
                            indice_lista++;
                        }
                        temp_g = temp_g->siguiente;
                    }
                    if (coincidencias == 0){
                        printf("No se encontro ningun evento para eliminar.\n");
                    } else {
                        int elegida = 0;
                        while (1){
                            printf("Ingresa el número del evento a eliminar (1 a %d, o 0 para cancelar): ", coincidencias);
                            if(scanf("%d", &elegida) == 1 && elegida >= 0 && elegida <= coincidencias){
                                while (getchar() != '\n');
                                break;
                            }
                            printf("Opción no válida. Intenta de nuevo.\n");
                            while (getchar() != '\n');
                        }
                        if (elegida == 0){
                            printf("Eliminación cancelada.\n");
                        } else {
                            Grupo* actual = lista;
                            Grupo* anterior = NULL;
                            int contador_coinc = 0;

                            while (actual != NULL) {
                                if (strcmp(actual->eventos[0].tipo_sensor, eliminar_tipo) == 0) {
                                    contador_coinc++;
                                    if(contador_coinc == elegida){
                                        char confi[10];
                                        while (1){
                                            printf("¿Estas seguro de querer eliminar el evento del sensor '%s'? (s/n): ", eliminar_tipo);
                                            scanf("%9s", confi);
                                            while (getchar() != '\n');

                                            if (strcmp(confi, "s") == 0 || strcmp(confi, "S") == 0 ||
                                                strcmp(confi, "si") == 0 || strcmp(confi, "SI") == 0 ||
                                                strcmp(confi, "Si") == 0) {
                                                if (anterior == NULL){
                                                    lista = actual->siguiente;
                                                } else {
                                                    anterior->siguiente = actual->siguiente;
                                                }
                                                free(actual->eventos);
                                                free(actual);
                                                printf("Evento eliminado.\n");
                                                break;
                                            } else if (strcmp(confi, "n") == 0 || strcmp(confi, "N") == 0 ||
                                                       strcmp(confi, "no") == 0 || strcmp(confi, "No") == 0 ||
                                                       strcmp(confi, "NO") == 0) {
                                                printf("Eliminación cancelada.\n");
                                                break;
                                            } else {
                                                printf("Ingresa algo valido.\n");
                                            }
                                        }
                                        break;
                                    }
                                }
                                anterior = actual;
                                actual = actual->siguiente;
                            }
                        }
                    }
                }
            }
        } else if (opcion == 4) {
            char nombre_comando[50];

            printf("Enviando comando al actuador...\n");
            printf("Ingresa el nombre del comando: ");
            scanf("%49s", nombre_comando);

            if (strlen (nombre_comando) == 0){
                printf("El nombre del comando no puede estar vacío.\n");
            }else {
                encolar(nombre_comando);
                ejecutarCola();
             }
        } else if (opcion == 5) {

            printf("Deshaciendo último comando...\n");
            if (pila == NULL) {
                printf("No hay comandos para deshacer.\n");
            } else {
                char confi[10];
                printf("¿Estas seguro de querer deshacer el último comando ('%s')? (s/n): ", pila->nombre);
                scanf("%s", confi);
                if (strcmp(confi, "s") == 0 || strcmp(confi, "S") == 0 || strcmp(confi, "si") == 0 || strcmp(confi, "SI") == 0){
                    deshacerComando();
                } else {
                    printf("Deshacer comando cancelado.\n");
                }
            }
        } else if (opcion == 6) {

            printf("Generando reporte final...\n");
            printf("Reporte final:\n");
            if (contador==0){
                printf("No hay lecturas registradas\n");
            }else{
                BubbleLauncher(lecturas,contador);
                printf("Lecturas ordenadas de mayor a menor\n");
                 printf("Total de lecturas %d \n",contador);
                for (int i=0; i<contador; i++){
                    printf("  %d | %.2f\n", i + 1, lecturas[i]);
                }
            }
            printf("\nHistorial de Alertas\n");
            if (lista == NULL) {
                printf("No hay alertas registradas.\n");
                
            } else{
                eventoRe(lista, 1);
            int c_presion = 0, c_aceite = 0, c_temp = 0, c_ruedas = 0, c_voltaje = 0;
                Grupo* aux_rep = lista;
                while (aux_rep != NULL) {
                    for (int i = 0; i < aux_rep->cantidad_eventos; i++) {
                        if (strcmp(aux_rep->eventos[i].tipo_sensor, "Presion") == 0) c_presion++;
                        else if (strcmp(aux_rep->eventos[i].tipo_sensor, "Aceite") == 0) c_aceite++;
                        else if (strcmp(aux_rep->eventos[i].tipo_sensor, "Temperatura") == 0) c_temp++;
                        else if (strcmp(aux_rep->eventos[i].tipo_sensor, "Ruedas") == 0) c_ruedas++;
                        else if (strcmp(aux_rep->eventos[i].tipo_sensor, "Voltaje") == 0) c_voltaje++;
                    }
                    aux_rep = aux_rep->siguiente;
                }
                printf("\nTotal por tipo de sensor:\n");
                printf("Presion: %d | Aceite: %d | Temperatura: %d | Ruedas: %d | Voltaje: %d\n",
                       c_presion, c_aceite, c_temp, c_ruedas, c_voltaje);
            }
        } else if (opcion == 7) {
            int intentos_cal = 0, lectura_cal_ok = 0;
            float cofi;
            while (1){
            printf("Ingresa el valor a buscar en la tabla de calibraciones\n");
            if (scanf("%f",&cofi) == 1){
                while (getchar() != '\n');
                lectura_cal_ok = 1;
                break;
            }
            intentos_cal++;
            printf("Entrada no válida. Ingresa un número.\n");
            while (getchar() != '\n');
            if (intentos_cal >= 3){
                printf("Haz superado el límite de 3 intentos inválidos. Cerrando el prgrama...\n");
                salida = 1;
                break;
            }
        }

        if (salida){
            break;
        }
        if (lectura_cal_ok){
            int eme = busquedaBi(calibraciones,calibrar,cofi);
            if (eme != -1){
                printf("Valor %.2f encontrado  %d.\n", cofi, eme);
            } else {
                printf("Valor %.2f no encontrado en la tabla.\n", cofi);
            }
        }
        } else if (opcion == 0) {

            printf("Saliendo del programa...\n");
            salida = 1;
            break;

        }else {
            intentos_invalidos++;
            printf("Opción no válida. Por favor, intenta de nuevo.\n");

            if (intentos_invalidos >= 3){
                printf("Haz superado el límite de 3 intentos inválidos. Cerrando el programa...\n");
                printf("Generando reporte final...\n");
                
                printf("Reporte final:\n");
                if (contador==0){
                    printf("No hay lecturas registradas\n");
                }else
                    {BubbleLauncher(lecturas,contador);
                    printf("Lecturas ordenadas de mayor a menor\n");
                    printf("Total de lecturas %d \n",contador);
                for (int i=0; i<contador; i++){
                    printf("  %d | %.2f\n", i + 1, lecturas[i]);
                }
            }
            printf("\nHistorial de Alertas\n");
            if (lista == NULL) {
                printf("No hay alertas registradas.\n");
                
            } else{
                eventoRe(lista, 1);
            int c_presion = 0, c_aceite = 0, c_temp = 0, c_ruedas = 0, c_voltaje = 0;
                Grupo* aux_rep = lista;
                while (aux_rep != NULL) {
                    for (int i = 0; i < aux_rep->cantidad_eventos; i++) {
                        if (strcmp(aux_rep->eventos[i].tipo_sensor, "Presion") == 0) c_presion++;
                        else if (strcmp(aux_rep->eventos[i].tipo_sensor, "Aceite") == 0) c_aceite++;
                        else if (strcmp(aux_rep->eventos[i].tipo_sensor, "Temperatura") == 0) c_temp++;
                        else if (strcmp(aux_rep->eventos[i].tipo_sensor, "Ruedas") == 0) c_ruedas++;
                        else if (strcmp(aux_rep->eventos[i].tipo_sensor, "Voltaje") == 0) c_voltaje++;
                    }
                    aux_rep = aux_rep->siguiente;
                }
                printf("\nTotal por tipo de sensor:\n");
                printf("Presion: %d | Aceite: %d | Temperatura: %d | Ruedas: %d | Voltaje: %d\n",
                       c_presion, c_aceite, c_temp, c_ruedas, c_voltaje);
                 }
            }
            salida = 1;
            break;
        }

    } while (!salida);

    Grupo* actual = lista;
    while (actual != NULL) {
        Grupo* siguiente_nodo = actual->siguiente;
        free(actual->eventos);
        free(actual);
        actual = siguiente_nodo;
    }
    free(lecturas);

     while (frente != NULL) {
        Comando* siguiente = frente->siguiente;
        free(frente);
        frente = siguiente;
    }

     while (pila != NULL) {
        Comando* siguiente = pila->siguiente;
        free(pila);
        pila = siguiente;
    }

    return 0;
} //espero que si fucione D: