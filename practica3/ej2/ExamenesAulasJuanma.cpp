#include<iostream>
#include<vector>
#include<deque>
#include <algorithm>
#include <random>
using namespace std;
struct Fecha{
    int horas;
    int minutos;
};
bool FechaMenorQueOtra(Fecha f1, Fecha f2){
    bool result = false;
    if(f1.horas < f2.horas){
        result = true;
    }else if(f1.horas == f2.horas && f1.minutos < f2.minutos){
        result = true;
    }
    return result;
}

bool FechaMayor(Fecha f1, Fecha f2){
    if(f1.horas > f2.horas){
        return true;
    }else if(f1.horas == f2.horas && f1.minutos > f2.minutos){
        return true;
    }
    return false;
}


bool SonIguales(Fecha f1, Fecha f2){
    return(f1.horas==f2.horas && f1.minutos==f2.minutos);
}


class Examen{
public:
    Fecha fechaInicio;
    int duracion;
    Examen(){
        Fecha f;
        f.horas = 0;
        f.minutos = 0;;
        duracion = 0;
        fechaInicio = f;
    }

    void randomExam() {
	    // Inicializamos el motor aleatorio con std::random_device
        std::random_device rd;
        std::mt19937 eng(rd());

        // Definimos el rango de horas y minutos
        std::uniform_int_distribution<int> horasDist(0, 23);
        std::uniform_int_distribution<int> minutosDist(0, 59);


        // Generamos una fecha aleatoria
        fechaInicio.horas = horasDist(eng);
        fechaInicio.minutos = minutosDist(eng);

        // Definimos la duración del examen (por ejemplo, entre 1 y 3 horas)
        std::uniform_int_distribution<int> duracionDist(1, 180);
        duracion = duracionDist(eng);

    }

    bool operator==(const Examen& e){
        return (SonIguales(e.fechaInicio, this->fechaInicio) && this->duracion == e.duracion);
    }
};
Fecha FechaFinExamen(Examen e1){
    Fecha f = e1.fechaInicio;
    int horasSumar = e1.duracion / 60;
    int minutosSumar = e1.duracion % 60;
    f.horas += horasSumar;
    f.minutos += minutosSumar;
    return f;
}
bool ExamenMenorQueOtro(Examen i, Examen j){
    return FechaMenorQueOtra(i.fechaInicio,j.fechaInicio);
}

void printExamen(Examen ex){
    cout << "Fecha inicio: " << ex.fechaInicio.horas << ":" << ex.fechaInicio.minutos << endl;
    cout << "Duracion: " << ex.duracion << " minutos" << endl;
}


void OrdenaFecha(deque<Examen> &examenes){
    sort(examenes.begin(),examenes.end(),ExamenMenorQueOtro);
}

bool indicepositivo(int i, int j){
    return (i >= 0 && j >= 0);
}

deque<deque<Examen>> asignacion(deque<Examen> examenes){
    deque<deque<Examen>> horario(examenes.size(),deque<Examen>(examenes.size(),Examen()));
    vector<int> examenesPorAula(examenes.size(), 0);
    OrdenaFecha(examenes);
    horario[0][0] = examenes[0];
    examenes.pop_front();
    examenesPorAula[0]++;

    for(int i = 0; i < examenes.size(); i++){
        int aula = 0;
        while(indicepositivo(aula,examenesPorAula[aula]-1) && FechaMayor(FechaFinExamen(horario[aula][examenesPorAula[aula]-1]), examenes[i].fechaInicio)){
            aula++;
        }
        
        horario[aula][examenesPorAula[aula]] = examenes[i];
        examenesPorAula[aula]++;
    }
    return horario;
}


void printHorario(deque<deque<Examen>> horario){
    int aula = 1;
    for(int i = 0; i < horario.size(); i++){
        cout << "Aula " << aula << ": " << endl;
        for(int j = 0; j < horario[i].size(); j++){
            if(!(horario[i][j] == Examen())){
                printExamen(horario[i][j]); // cambiar j,i depende
            }
        }
        aula++;
        cout << endl;
    }
}
int main(int argc, char* argv[]){
    int naulas = atoi(argv[1]);
    deque<Examen> exs(naulas,Examen());
    for(int i = 0; i < naulas; i++){
        exs[i].randomExam();
    }
    deque<deque<Examen>> horario = asignacion(exs);
    printHorario(horario);
    return 0;
}
