#include "mbed.h"                     // Biblioteca principal do mbed (tempo, threads, GPIO, etc.)

// -------------------------------
// Definição dos estados do sistema
// -------------------------------
enum SystemState {                   // Enumeração para representar os estados possíveis
    STATE_INIT,                      // Estado de inicialização
    STATE_RUN,                       // Estado de operação normal
    STATE_ERROR,                     // Estado de erro
    STATE_RESET                      // Estado de recuperação/reset
};

SystemState current_state;           // Variável que armazena o estado atual do sistema

Timer systemTimer;                   // Timer para controle de tempo do sistema
uint32_t last_activity = 0;          // Guarda o último instante de atividade válida

#define TIMEOUT_LIMIT 5000            // Tempo máximo permitido sem atividade (em ms)

// ---------------------------------
// Função que simula atividade normal
// ---------------------------------
void update_activity() {             
    last_activity = systemTimer.read_ms(); // Atualiza o tempo da última atividade
}

// ---------------------------------
// Função principal
// ---------------------------------
int main() {

    systemTimer.start();             // Inicia o contador de tempo do sistema
    current_state = STATE_INIT;      // Sistema começa no estado INIT

    while (true) {                   // Loop infinito (sistema embarcado nunca termina)

        switch (current_state) {     // Avalia o estado atual do sistema

        // ---------------- INIT ----------------
        case STATE_INIT:
            // Estado responsável pela inicialização do sistema

            update_activity();       // Marca atividade inicial
            current_state = STATE_RUN; // Após inicializar, vai para RUN
            break;

        // ---------------- RUN -----------------
        case STATE_RUN:
            // Estado de operação normal

            if (systemTimer.read_ms() - last_activity < TIMEOUT_LIMIT) {
                // Se o sistema ainda está dentro do tempo aceitável

                thread_sleep_for(1000); // Simula processamento normal
                update_activity();      // Atualiza atividade
            } else {
                // Se o tempo excedeu o limite, algo deu errado
                current_state = STATE_ERROR; // Transição para estado de erro
            }
            break;

        // ---------------- ERROR ----------------
        case STATE_ERROR:
            // Estado que representa falha detectada

            // Aqui poderiam ser feitos logs, alarmes ou notificações
            current_state = STATE_RESET; // Após erro, tenta recuperação
            break;

        // ---------------- RESET ----------------
        case STATE_RESET:
            // Estado de recuperação do sistema

            update_activity();        // Reseta o contador de atividade
            current_state = STATE_INIT; // Retorna para INIT (reinício lógico)
            break;
        }
    }
}
