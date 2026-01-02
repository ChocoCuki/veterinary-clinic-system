#include <iostream> // Biblioteca de entradas y salidas estándar en C++.
#include <string> // Para almacenar de forma más fácil el nombre del dueño, mascota y la raza del perro.
#include <limits> // Mejora la entrada del usuario, especialmente en casos de errores o entradas no válidas.
#include <fstream> // Biblioteca para el manejo de archivos txt
#include <sstream>  //Biblioteca para el manejo de strings

//Referencias
//https://www.tutorialspoint.com/how-to-process-strings-using-std-istringstream
//https://parzibyte.me/blog/2020/09/11/leer-archivo-texto-cpp/
//https://www.geeksforgeeks.org/convert-string-to-int-in-cpp/
//https://cplusplus.com/reference/string/string/substr/
//https://stackoverflow.com/questions/17928865/correct-way-to-use-cin-fail
//https://stackoverflow.com/questions/59557586/what-does-while-cin-x-mean



using namespace std; // Para evitar la necesidad de escribir "std::" antes de cout y cin.

// Definición de las estructuras y sus tipos.

struct Doctor {
    string Cedula;
    string NombreCompleto;
    int Especialidad;
};

struct Cliente {
    string Cedula;
    string NombreCompleto;
    string NombreMascota;
    int Tipo;
    string Raza;
    int Peso;
    int Edad;
};

struct Cita {
    int CodigoCita;
    string CedulaCliente;
    string CedulaDoctor;
    string Fecha;
    string Hora;
    string Descripcion;
};

// Declaración de funciones
void IngresarDatosDoctor(Doctor& doctor); // void se usa para que las funciones no devuelvan ningún valor.
void IngresarDatosCliente(Cliente& cliente);
void IngresarDatosCita(Cita& cita);
void ReporteCitasDoctor();
void ReporteCitasCliente();
bool RevisarNumeros(const string& str);

int main() {
    setlocale(LC_ALL, "Spanish"); // Configura la localización para tildes.

     // Declaración de la variable.
    Doctor doctor;
    Cliente cliente;
    Cita cita;
    int opcion; // int representa datos de números enteros.


    do { // El do va junto con el while para un bucle que ejecuta primero un bloque del código y luego verifica una condición de salida.
        cout << "Menú" << endl; // usar endl es igual que "\n", solo que también garantiza que los datos se escriban inmediatamente en la consola.
        cout << "1. Ingresar datos del doctor" << endl;
        cout << "2. Ingresar datos del cliente" << endl;
        cout << "3. Registrar una cita" << endl;
        cout << "4. Reporte de citas por doctor" << endl;
        cout << "5. Reporte de citas por cliente" << endl;
        cout << "6. Salir" << endl;
        cin >> opcion; // El cin se usa junto con >> para leer datos de la consola.

        // Validar que la opción ingresada sea numérica.
        if (cin.fail()) { // cin.fail verifica si hubo un error en la lectura de la entrada.
            cin.clear(); // Limpiar el error de entrada.
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignorar la entrada incorrecta.
            opcion = 0; // Asignar una opción inválida para que se muestre el mensaje de error.
            cout << "Hubo un error al ingresar la opción" << endl;
        }

        // Limpiar el buffer de entrada.
        cin.ignore(numeric_limits<streamsize>::max(), '\n'); // El buffer se usa para almacenar datos temporalmente.

        switch (opcion) { // Creación del menú.
        case 1:
            IngresarDatosDoctor(doctor);
            break;
        case 2:
            IngresarDatosCliente(cliente);
            break;
        case 3:
            IngresarDatosCita(cita);
            break;
        case 4:
            ReporteCitasDoctor();
            break;
        case 5:
            ReporteCitasCliente();
            break;
        case 6:
            cout << "Saliendo del programa." << endl;
            break;
        default:
            cout << "Opción inválida, vuelva a intentarlo." << endl;
        }
    } while (opcion != 6);

    return 0;
}


// Definición de funciones.

void IngresarDatosDoctor(Doctor& doctor) {
    bool NumerosFlag;
    string ListaEspecialidades[4] = { "Médico General", "Oncología", "Fisioterapia", "Fauna Silvestre"};

    cout << "Ingrese el número de cédula: ";
    while (true) {
        getline(cin, doctor.Cedula); // Usar getline para permitir nombres completos con espacios.
        NumerosFlag = RevisarNumeros(doctor.Cedula);
        if (doctor.Cedula.length() < 9 || NumerosFlag == false) {
            cout << "Ingrese un número de cédula correcto: ";
        }
        else {
            break;
        }
    }

    cout << "Ingrese su nombre completo: ";
    while (true) {
        getline(cin, doctor.NombreCompleto);
        if (doctor.NombreCompleto == "") {
            cout << "Ingrese su nombre completo: ";
        }
        else {
            break;
        }
    }

    cout << "Seleccione su especialidad:" << endl;
    cout << "1. Médico General" << endl;
    cout << "2. Oncología" << endl;
    cout << "3. Fisioterapia" << endl;
    cout << "4. Fauna Silvestre" << endl;
    while (true) {
        cin >> doctor.Especialidad;
        if (cin.fail() || doctor.Especialidad < 1 || doctor.Especialidad > 4) {
            cin.clear(); // Limpiar el error de entrada.
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignorar la entrada incorrecta.
            cout << "Seleccione una especialidad válida:";
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }

    ofstream archivo;  // crear una variable de la clase ofstream

    archivo.open("DOCTORES.txt", ios::app); // abrir un archivo en modo append

    archivo << doctor.Cedula << " ";
    archivo << doctor.NombreCompleto << " ";
    archivo << ListaEspecialidades[doctor.Especialidad-1] << endl;

    archivo.close();

    cout << "Doctor ingresado correctamente" << endl;

}

void IngresarDatosCliente(Cliente& cliente) {
    bool NumerosFlag;
    string TipoMascota[2] = { "Gato", "Perro" };


    cout << "Ingrese el número de cédula: ";
    while (true) {
        getline(cin, cliente.Cedula); // Usar getline para permitir nombres completos con espacios.
        NumerosFlag = RevisarNumeros(cliente.Cedula);
        if (cliente.Cedula.length() < 9 || NumerosFlag == false) {
            cout << "Ingrese un número de cédula correcto: ";
        }
        else {
            break;
        }
    }

    cout << "Ingrese el nombre completo del dueño o encargado de la mascota:";
    while (true) {
        getline(cin, cliente.NombreCompleto);
        if (cliente.NombreCompleto == "") {
            cout << "Ingrese su nombre completo: ";
        }
        else {
            break;
        }
    }

    cout << "Ingrese el nombre de la mascota:";
    while (true) {
        getline(cin, cliente.NombreMascota);
        if (cliente.NombreMascota == "") {
            cout << "Ingrese su nombre completo: ";
        }
        else {
            break;
        }
    }

    cout << "Seleccione el tipo de su mascota:" << endl;
    cout << "1. Gato" << endl;
    cout << "2. Perro" << endl;

    while (true) {
        cin >> cliente.Tipo;
        if (cin.fail() || cliente.Tipo < 1 || cliente.Tipo > 2) {
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            cout << "Seleccione un tipo válido (1-2): ";
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            break;
        }
    }

    cout << "Ingrese la raza de la mascota:";
    while (true) {
        getline(cin, cliente.Raza);
        if (cliente.Raza == "") {
            cout << "Ingrese la raza de la mascota:";
        }
        else {
            break;
        }
    }

    cout << "Ingrese el peso de su mascota:";
    while (true) {
        cin >> cliente.Peso;
        if (cin.fail() || cliente.Peso < 1 || cliente.Peso > 100) {
            cin.clear(); // Limpiar el error de entrada.
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignorar la entrada incorrecta.
            cout << "Valor del peso fuera de rango" << endl;
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignorar la entrada incorrecta.
            break;
        }
    }
    string pesoStr= to_string(cliente.Peso);


    cout << "Ingrese la edad de su mascota" << endl;
    while (true) {
        cin >> cliente.Edad;
        if (cin.fail() || cliente.Edad < 0 || cliente.Edad > 30) {
            cin.clear(); // Limpiar el error de entrada.
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignorar la entrada incorrecta.
            cout << "Valor de edad fuera de rango" << endl;
        }
        else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignorar la entrada incorrecta.
            break;
        }
    }
    string edadStr = to_string(cliente.Edad);

    ofstream archivo;  // crear una variable de la clase ofstream


    archivo.open("CLIENTES.txt", ios::app); // abrir un archivo en modo append

    archivo << cliente.Cedula << " ";
    archivo << cliente.NombreCompleto << " ";
    archivo << cliente.NombreMascota<< " ";
    archivo << TipoMascota[cliente.Tipo - 1] << " ";
    archivo << cliente.Raza << " ";
    archivo << cliente.Peso << " ";
    archivo << pesoStr << " ";
    archivo << edadStr << endl;

    archivo.close();

    cout << "Cliente ingresado correctamente" << endl;

}

void IngresarDatosCita(Cita& cita) {
    bool NumerosFlag;

    cout << "Ingrese el número de cita: ";
    while (true) {
        cin >> cita.CodigoCita;
        if (cin.fail() || cita.CodigoCita < 1000) {
            cin.clear(); // Limpiar el error de entrada.
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignorar la entrada incorrecta.
            cout << "Formato de código de cita incorrecto" << endl;
        }
        else {
            string nombreArchivo = "CITAS.txt";
            ifstream archivo(nombreArchivo.c_str());
            string codigoCitaStr = to_string(cita.CodigoCita);
            string linea;
            string citasArchivo;
            bool SonIguales = false;
            while (getline(archivo, linea)) {
                citasArchivo = "";
                for (char c : linea) {
                    if (c == ' ') {
                        break;
                    }
                    else {
                        citasArchivo = citasArchivo + c;
                    }
                }
                if (citasArchivo == codigoCitaStr) {
                    SonIguales = true;
                    break;
                }
            }
            if (!SonIguales) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Ignorar la entrada incorrecta.
                break;
            }
            else {
                cout << "Numero de cita repetido, ingrese nuevamente ";
            }
        }

    }

    cout << "Ingrese el número de cédula del dueño o encargado de la mascota: ";
    while (true) {
        getline(cin, cita.CedulaCliente); // Usar getline para permitir nombres completos con espacios.
        NumerosFlag = RevisarNumeros(cita.CedulaCliente);
        if (cita.CedulaCliente.length() < 9 || NumerosFlag == false) {
            cout << "Ingrese un número de cédula correcto: ";
        }
        else {
            string nombreArchivo = "CLIENTES.txt";
            ifstream archivo(nombreArchivo.c_str());

            string linea;
            string cedulaClienteArchivo;
            bool SonIguales = false;
            while (getline(archivo, linea)) {
                cedulaClienteArchivo = "";
                for (char c : linea) {
                    if (c == ' ') {
                        break;
                    }
                    else {
                        cedulaClienteArchivo = cedulaClienteArchivo + c;
                    }
                }
                if (cedulaClienteArchivo == cita.CedulaCliente) {
                    SonIguales = true;
                    break;
                }
            }
            if (SonIguales) {
                break;
            }
            else {
                cout << "Ingrese un número de cédula correcto: ";
            }
        }
    }

    cout << "Ingrese el número de cédula del doctor ";
    while (true) {
        getline(cin, cita.CedulaDoctor); // Usar getline para permitir nombres completos con espacios.
        NumerosFlag = RevisarNumeros(cita.CedulaDoctor);
        if (cita.CedulaDoctor.length() < 9 || NumerosFlag == false) {
            cout << "Ingrese un número de cédula correcto: ";
        }
        else {
            string nombreArchivo = "DOCTORES.txt";
            ifstream archivo(nombreArchivo.c_str());

            string linea;
            string cedulaDocArchivo;
            bool SonIguales = false;
            while (getline(archivo, linea)) { //revisa el archivo de doctores linea por linea
                cedulaDocArchivo = "";
                for (char c : linea) { //revisa caracter por caracter hasta encontrar un string vacio
                    if (c == ' ') {
                        break;
                    }
                    else {
                        cedulaDocArchivo = cedulaDocArchivo + c; //crea un string apartir del string del archivo
                    }
                }
                if (cedulaDocArchivo == cita.CedulaDoctor) { //si la cedula es igual a la cedula ingresada permite que funcione
                    SonIguales = true;
                    break;
                }
            }
            if (SonIguales) {
                break;
            }
            else {
                cout << "Ingrese un número de cédula correcto: ";
            }
        }
    }

    cout << "Ingrese la fecha (formato DD/MM/YYYY)";
    while (true) {
        getline(cin, cita.Fecha);

        if (cita.Fecha.length() == 10) {
            string slash1 = cita.Fecha.substr(2, 1);
            string slash2 = cita.Fecha.substr(5, 1);
            string dia = cita.Fecha.substr(0, 2);
            string mes = cita.Fecha.substr(3, 2);
            string ano = cita.Fecha.substr(6, 4);

            if (slash1 != "/" || slash2 != "/") {
                cout << "Formato incorrecto, ingrese la fecha (formato DD/MM/YYYY): ";
            }
            else if (!RevisarNumeros(dia) || !RevisarNumeros(mes) || !RevisarNumeros(ano)) {
                cout << "Formato incorrecto, ingrese la fecha (formato DD/MM/YYYY): ";
            }
            else { //comvierte los datos a digitos
                int diaInt = stoi(dia);
                int mesInt = stoi(mes);
                int anoInt = stoi(ano);

                if (diaInt < 1 || diaInt > 31 || mesInt < 1 || mesInt > 12) { //valida que los dias esten entre 1 y 31 y los meses entre 1 y 12
                    cout << "Formato incorrecto, ingrese la fecha (formato DD/MM/YYYY): ";
                }
                else {
                    break;
                }
            }
        }
        else {
            cout << "Formato incorrecto, ingrese la fecha (formato DD/MM/YYYY): ";
        }
    }

    cout << "Ingrese la hora (debe estar entre 07:00AM y 07:00PM)";
    while (true) {
        getline(cin, cita.Hora);

        if (cita.Hora.length() == 7) { //se revisa que el largo del string de la hora sea igual a 7
            string dosPuntos = cita.Hora.substr(2, 1); //agarra el tercer carater del string el cual debe ser los dos puntos
            string hora = cita.Hora.substr(0, 2); //apartir del primer caracter del string agarra los siguientes dos caracteres
            string minutos = cita.Hora.substr(3, 2);
            string horario = cita.Hora.substr(5, 2);

            if (dosPuntos != ":") {
                cout << "Formato incorrecto, ingrese la hora de manera correcta: ";
            }
            else if (!RevisarNumeros(hora) || !RevisarNumeros(minutos)) {
                cout << "Formato incorrecto, ingrese la hora de manera correcta: ";
            }
            else {
                int horaInt = stoi(hora);
                int minutosInt = stoi(minutos);

                if (horaInt < 1 || horaInt > 12 || minutosInt < 0 || minutosInt >= 60) {
                    cout << "Formato incorrecto, ingrese la hora de manera correcta: ";
                }
                else if (horario != "AM" && horario != "PM") {
                    cout << "Formato incorrecto, ingrese la hora de manera correcta: ";
                }
                else if ((horaInt < 7 && horario == "AM") ||
                    (horaInt == 12 && horario == "AM") ||
                    (horaInt == 12 && minutosInt > 0 && horario == "PM") ||
                    (horaInt == 7 && minutosInt > 0 && horario == "PM") ||
                    (horaInt > 7 && horaInt != 12 && horario == "PM")) {
                    cout << "Hora fuera del horario "; // revisa que la hora este entre 7AM y 7PM
                }
                else {
                    break;
                }
            }
        }
        else {
            cout << "Formato incorrecto, ingrese la hora de manera correcta: ";
        }
    }
    cout << "Ingrese las observaciones: ";
    while (true) {
        getline(cin, cita.Descripcion);
        if (cita.Descripcion == "") {
            cout << "Ingrese las observaciones";
        }
        else {
            break;
        }
    }

    ofstream archivo;  // crear una variable de la clase ofstream
    archivo.open("CITAS.txt", ios::app); // abrir un archivo en modo append

    archivo << cita.CodigoCita << " ";
    archivo << cita.CedulaCliente << " ";
    archivo << cita.CedulaDoctor << " ";
    archivo << cita.Fecha << " ";
    archivo << cita.Hora << " ";
    archivo << cita.Descripcion << endl;

    archivo.close();

}

void ReporteCitasDoctor() {
    string salida;
    bool salidaMenu = true;
    while(salidaMenu){ //ciclo para mantenerse adentro del reporte
        string cedulaDoctor;
        bool NumerosFlag;
        cout << "Ingrese el número de cédula: ";
        while (true) {
            getline(cin, cedulaDoctor); // Usar getline para permitir nombres completos con espacios.
            NumerosFlag = RevisarNumeros(cedulaDoctor);
            if (cedulaDoctor.length() < 9 || NumerosFlag == false) {
                cout << "Ingrese un número de cédula correcto: ";
            }
            else {
                break;
            }
        }
               //Declaracion de variables
        string nombreArchivo = "DOCTORES.txt";
        ifstream archivo(nombreArchivo.c_str());

        string linea;
        string cedulaDocArchivo;
        string nombre;
        string apellido;

        bool SonIguales = false;

        istringstream issVar;
        istringstream issVarCliente;


        while (getline(archivo, linea)) { //lee el archivo de doctores linea por linea
            issVar.str(linea); // el contenido de la linea se guarda en la variable issVar para acceder string por string la linea del archivo
            issVar >> cedulaDocArchivo; // se guarda el primer string de la linea en la variable
            if (cedulaDocArchivo == cedulaDoctor) { // comprobando que el doctor exista
                issVar >> nombre;
                issVar >> apellido;
                SonIguales = true; //en caso de enctontrar al doctor se pone la variable booleana en true
                break;
            }
        }
        archivo.close();

        if (!SonIguales) {
            cout << "El doctor no esta registrado" << endl;
        }
        else {
            cout << "El Doctor:" << nombre << " " << apellido << endl;
            cout << "Número Cita " << " Fecha " << " Hora " << " Nombre Mascota " << " Tipo de Mascota " << " Observaciones" << endl;

                 //Declaracion de varaibles
            string nombreArchivo = "CITAS.txt";
            ifstream archivoCitas(nombreArchivo.c_str());
            string numeroCitaArchivo;
            string numeroCedulaClienteArchivo;
            string fechaArchivo;
            string horaArchivo;
            string observacionArchivo;

            string lineaCliente;
            string nombreArchivoCliente = "CLIENTES.txt";
            string numeroClienteArchivoClientes;
            string nombreClienteArchivoClientes;
            string apellidoClienteArchivoClientes;
            string nombreMascota;
            string tipoDeMascota;


            while (getline(archivoCitas, linea)) { //revisa el archivo de citas linea por linea
                istringstream issVar(linea);
                issVar >> numeroCitaArchivo;
                issVar >> numeroCedulaClienteArchivo;
                issVar >> cedulaDocArchivo;
                if (cedulaDocArchivo == cedulaDoctor) { // revisa si la cedula del dotor en el archivo es igual que la cedula ingresada, en caso de ser igual se procede a tomar la informacion relacionada a ese doctor.
                    issVar >> fechaArchivo;
                    issVar >> horaArchivo;
                    getline(issVar, observacionArchivo); // Captura el resto del contenido de la linea del archivo
                        //Declaracion de variables
                    string nombreArchivoCliente = "CLIENTES.txt";
                    ifstream archivoCliente(nombreArchivoCliente.c_str());

                    string lineaCliente;
                    string numeroCedulaClienteArchivoCliente;
                    string nombreClienteArchivoClientes;
                    string apellidoClienteArchivoClientes;
                    string nombreMascota;
                    string tipoDeMascota;

                    while (getline(archivoCliente, lineaCliente)) { //revisa el archivo de cliente linea por linea
                        istringstream issVarCliente(lineaCliente);
                        issVarCliente >> numeroCedulaClienteArchivoCliente;
                        issVarCliente >> nombreClienteArchivoClientes;
                        issVarCliente >> apellidoClienteArchivoClientes;
                        issVarCliente >> nombreMascota;
                        issVarCliente >> tipoDeMascota;

                        if (numeroCedulaClienteArchivoCliente == numeroCedulaClienteArchivo) { //si la cedula del cliente en el archivo es igual a la cedula ingresada entonces se imprime la informacion de ese cliente.
                            cout << numeroCitaArchivo << "   " << fechaArchivo << "   " << horaArchivo << "   " << nombreMascota << "   " << tipoDeMascota << "   " << observacionArchivo << endl;
                            break;
                        }
                    }
                    archivoCliente.close();
                }
            }
            archivoCitas.close();
        }
        while (true) {
            cout << "¿Desea volver al menú principal? S/N: ";
            getline(cin, salida);
            if (salida == "S" || salida == "s") {
                salidaMenu = false;
                break;
            }
            else if (salida == "N" || salida == "n") {
                break;
            }
        }
    }
}

void ReporteCitasCliente() {
    string salida;
    bool salidaMenu = true;
    while (salidaMenu) { //ciclo para quedarse en la seccion de reportes
        string cedulaCliente;
        string cedulaDoc;
        bool NumerosFlag;
        cout << "Ingrese el número de cédula: ";
        while (true) {
            getline(cin, cedulaCliente); // Usar getline para permitir nombres completos con espacios.
            NumerosFlag = RevisarNumeros(cedulaCliente);
            if (cedulaCliente.length() < 9 || NumerosFlag == false) {
                cout << "Ingrese un número de cédula correcto: ";
            }
            else {
                break;
            }
        }
            //Declaracion de variables
        string nombreArchivo = "CLIENTES.txt";
        ifstream archivo(nombreArchivo.c_str());

        string linea;
        string cedulaClienteArchivo;
        string nombre;
        string apellido;
        string nombreMascota;

        bool SonIguales = false;

        istringstream issVar;
        istringstream issVarDoctor;


        while (getline(archivo, linea)) { //Leer el archivo linea por linea
            issVar.str(linea);
            issVar >> cedulaClienteArchivo;
            if (cedulaClienteArchivo == cedulaCliente) { //Revisa que la cedula del cliente en el archivo sea la misma que la ingresada.
                issVar >> nombre;
                issVar >> apellido;
                issVar >> nombreMascota;
                SonIguales = true; //en caso de que sean iguales pone la variable booleana en true para indicar que se encontro el cliente.
                break;
            }
        }
        archivo.close();

        if (!SonIguales) {
            cout << "El cliente no esta registrado" << endl;
        }
        else {
            cout << "El Cliente: " << nombre << " " << apellido << endl;
            cout << "Número Cita " << " Fecha " << " Hora " << " Nombre Mascota " << " Observaciones" << endl;

                //Declaracion de variables

            string nombreArchivo = "CITAS.txt";
            ifstream archivoCitas(nombreArchivo.c_str());
            string numeroCitaArchivo;
            string numeroCedulaClienteArchivo;
            string cedulaDocArchivo;
            string fechaArchivo;
            string horaArchivo;
            string observacionArchivo;

            string lineaCliente;
            string nombreArchivoCliente = "CLIENTES.txt";
            string numeroClienteArchivoClientes;
            string nombreClienteArchivoClientes;
            string apellidoClienteArchivoClientes;
            string tipoDeMascota;


            while (getline(archivoCitas, linea)) { //revisa linea por linea el archivo de texto de citas
                istringstream issVar(linea);
                issVar >> numeroCitaArchivo;
                issVar >> numeroCedulaClienteArchivo;
                if (numeroCedulaClienteArchivo == cedulaCliente) { //Revisa que la cedula del cliente ingresada sea igual a la cedula del cliente en la linea del archivo
                    issVar >> cedulaDocArchivo;
                    issVar >> fechaArchivo;
                    issVar >> horaArchivo;
                    getline(issVar, observacionArchivo); // Captura el resto del contenido de la linea del archivo

                    cout << numeroCitaArchivo << "   " << fechaArchivo << "   " << horaArchivo << "   " << nombreMascota << "   " << observacionArchivo << endl;
                }
            }
            archivoCitas.close();
        }
        while (true) {
            cout << "¿Desea volver al menú principal? S/N: ";
            getline(cin, salida);
            if (salida == "S" || salida == "s") {
                salidaMenu = false;
                break;
            }
            else if (salida == "N" || salida == "n") {
                break;
            }
        }
    }
}


