// musica.cpp — música de fundo em loop, tocada pelo player do sistema.
//
//   macOS:   afplay, num processo separado, repetido num laço do shell
//   Linux:   ffplay (com -loop 0) ou paplay/aplay, também num processo separado
//   Windows: o player de mídia do sistema (MCI), com o comando "play ... repeat"

#include "logic/musica.h"

#include <csignal>
#include <cstdio>
#include <cstdlib>
#include <string>

#ifdef _WIN32
#include <windows.h>
#include <mmsystem.h>
#else
#include <sys/types.h>
#include <sys/wait.h>
#include <unistd.h>
#endif

static std::string g_arquivo;     // música encontrada ("" = nenhuma)
static bool g_tocando = false;

// Arquivos procurados, nesta ordem. Primeiro o musica.mp3, se alguém tiver
// colocado uma música própria; depois a que vem com o projeto ("Vênus", de
// Holst, em domínio público), no formato que o player de cada sistema lê.
#if defined(__APPLE__) || defined(_WIN32)
static const char* ARQUIVOS[] = {"assets/audio/musica.mp3", "assets/audio/musica.m4a",
                                 "assets/audio/musica.wav"};
#else
static const char* ARQUIVOS[] = {"assets/audio/musica.mp3", "assets/audio/musica.ogg",
                                 "assets/audio/musica.wav", "assets/audio/musica.m4a"};
#endif

#ifdef _WIN32
// ---------------------------------------------------------------------------
// Windows: MCI (Media Control Interface), que já vem no sistema (winmm).
// ---------------------------------------------------------------------------
static void tocar() {
    if (g_arquivo.empty() || g_tocando) return;
    std::string abrir = "open \"" + g_arquivo + "\" type mpegvideo alias musica";
    MCIERROR erro = mciSendStringA(abrir.c_str(), nullptr, 0, nullptr);
    if (erro == 0) erro = mciSendStringA("play musica repeat", nullptr, 0, nullptr);
    if (erro != 0) {
        char texto[256];
        mciGetErrorStringA(erro, texto, sizeof texto);
        std::printf("> Não foi possível tocar a música: %s\n", texto);
        mciSendStringA("close musica", nullptr, 0, nullptr);
        return;
    }
    g_tocando = true;
}

static void parar() {
    if (!g_tocando) return;
    mciSendStringA("close musica", nullptr, 0, nullptr);
    g_tocando = false;
}

#else
// ---------------------------------------------------------------------------
// macOS e Linux: o player do sistema roda num processo separado.
// ---------------------------------------------------------------------------
static pid_t g_processo = 0;

// Comando que toca o arquivo $1 para sempre (em loop).
#ifdef __APPLE__
static const char* COMANDO = "while true; do afplay \"$1\" || exit; done";
#else
static const char* COMANDO =
    "if command -v ffplay >/dev/null; then exec ffplay -nodisp -loglevel quiet -loop 0 \"$1\"; fi; "
    "while true; do paplay \"$1\" 2>/dev/null || aplay -q \"$1\" || exit; done";
#endif

static void tocar() {
    if (g_arquivo.empty() || g_tocando) return;
    g_processo = fork();
    if (g_processo == 0) {
        // Processo filho: vira líder de um grupo próprio (assim o pai pode
        // encerrar o shell e o player juntos) e roda o comando de loop.
        setpgid(0, 0);
        execl("/bin/sh", "sh", "-c", COMANDO, "sh", g_arquivo.c_str(), static_cast<char*>(nullptr));
        std::_Exit(1);   // só chega aqui se o execl falhar
    }
    g_tocando = g_processo > 0;   // fork falhou: segue sem música
}

static void parar() {
    if (!g_tocando) return;
    kill(-g_processo, SIGTERM);        // o sinal vai para o grupo todo (shell + player)
    waitpid(g_processo, nullptr, 0);   // recolhe o processo encerrado
    g_tocando = false;
}
#endif

// Ctrl+C no terminal: para a música antes de sair.
static void aoReceberSinal(int) {
    parar();
    std::_Exit(0);
}

void iniciarMusica() {
    for (const char* arquivo : ARQUIVOS) {
        if (FILE* f = std::fopen(arquivo, "rb")) {
            std::fclose(f);
            g_arquivo = arquivo;
            break;
        }
    }
    if (g_arquivo.empty()) {
        std::printf("> Sem música de fundo: coloque um arquivo em assets/audio/musica.mp3\n");
        std::fflush(stdout);
        return;
    }
    std::atexit(parar);   // a música para quando o programa fecha
    std::signal(SIGINT, aoReceberSinal);
    std::signal(SIGTERM, aoReceberSinal);
    tocar();
    if (g_tocando) std::printf("> Música de fundo: %s (tecla Tab liga/desliga)\n", g_arquivo.c_str());
    std::fflush(stdout);
}

void alternarMusica() {
    if (g_tocando) parar(); else tocar();
}

bool musicaTocando() { return g_tocando; }
