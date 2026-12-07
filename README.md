# Tour pelo Sistema Solar

Projeto final da disciplina de Introdução à Computação Gráfica: um sistema solar 3D em **C++ com OpenGL 2.1, GLU e GLUT**, feito **com o que foi ensinado nas seis atividades práticas** (as únicas exceções são as funções de texto da tela, listadas mais abaixo).

O programa tem dois modos:

- **Modo livre:** você voa com a câmera pelo teclado e aponta com o mouse, ou segue um planeta.
- **Modo tour** (tecla `T`): a câmera sai do Sol e voa por uma **curva de Bézier** até cada planeta. Ela freia ao chegar e dá uma volta mostrando as luas. Ao mesmo tempo, um **painel na tela** mostra os dados e as curiosidades do astro. O terminal mostra ainda mais: seu peso e sua idade nele e o tempo que a luz do Sol leva até lá. As teclas `N` e `P` levam ao próximo planeta e ao anterior.
- **Fim do tour:** depois de Netuno, `N` mostra uma surpresa: a frase *"Em uma galáxia muito muito distante..."* e um texto amarelo que sobe inclinado e some ao longe, numa homenagem às aberturas de *Star Wars*. Em seguida a câmera voa até a **Estrela da Morte**, escondida além de Netuno: uma esfera com a textura da superfície da estação.

Além disso:

- **Data real:** os planetas começam onde realmente estarão em **07/12/2026**, a data da apresentação, em órbitas elípticas com as leis de Kepler.
- **Luas:** são 17, cada uma com a sua órbita. Urano é "deitado", Vênus gira ao contrário e Tritão orbita ao contrário.
- **Cena:** cinturão de asteroides, asteroides que atravessam a cena e um minimapa visto de cima.
- **Na tela:** o nome de cada planeta (e das luas do planeta em foco), o painel de curiosidades, a quantidade de polígonos da cena e um **painel de dicas dos comandos** que mostra o estado de cada opção (tecla `M` esconde e mostra).
- **Polígonos ajustáveis:** as teclas `[` e `]` mudam a quantidade de polígonos de todos os objetos (planetas, luas, Sol, rochas, anel e céu).

![Tour: a câmera voa de Júpiter até Saturno pela curva de Bézier (visível com a tecla C, também no minimapa) e dá uma volta no planeta](docs/img/tour.gif)

*O tour: a câmera sai de Júpiter, voa pela curva de Bézier contornando os astros (a curva aparece com a tecla `C`, também no minimapa) e dá uma volta em Saturno.*

| | | |
|---|---|---|
| ![Visão geral em 07/12/2026](docs/img/visao-geral.png) | ![Seguindo Saturno: nomes, painel de curiosidades e dicas dos comandos](docs/img/saturno.png) | ![Nível 0 de detalhe e GL_FLAT: poucos polígonos em todos os objetos](docs/img/poucos-poligonos.png) |

| | |
|---|---|
| ![Fim do tour: o texto amarelo sobe inclinado e some ao longe](docs/img/fim-texto.png) | ![A Estrela da Morte além de Netuno](docs/img/estacao.png) |

*O fim do tour: o texto que sobe em perspectiva e a Estrela da Morte, que aparece depois de Netuno.*

---

## Como rodar

### 1. Dependências

| Sistema | O que precisa |
|---|---|
| **Linux (Debian/Ubuntu)** | `sudo apt install build-essential freeglut3-dev libglu1-mesa-dev mesa-common-dev` (o mesmo das aulas) |
| **macOS** | Só as ferramentas de linha de comando do Xcode (`xcode-select --install`). OpenGL e GLUT já vêm com o macOS. |
| **Windows** | [MSYS2](https://www.msys2.org/). No terminal "MSYS2 UCRT64": `pacman -S make mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-freeglut` |

Não há outras bibliotecas: as texturas estão no formato **PPM** (`assets/textures/*.ppm`), que o próprio programa lê, sem biblioteca de imagens.

### 2. Compilar

Na raiz do projeto (a pasta que tem o `Makefile`):

```bash
make
```

Ou, sem o Makefile, com um comando só, como nas aulas.

Linux:

```bash
g++ -std=c++17 -Isrc src/*.cpp src/*/*.cpp src/*/*/*.cpp -o sistema-solar -lGL -lGLU -lglut
```

macOS:

```bash
g++ -std=c++17 -Isrc src/*.cpp src/*/*.cpp src/*/*/*.cpp -o sistema-solar -framework OpenGL -framework GLUT -DGL_SILENCE_DEPRECATION
```

### 3. Executar

Ainda na raiz do projeto:

```bash
./sistema-solar
```

> Execute sempre **a partir da raiz do projeto**: as texturas são lidas de `assets/textures/`. Os nomes, as curiosidades e as dicas dos comandos aparecem na janela. O terminal mostra a lista de teclas, os dados completos do tour e os avisos.

### Opções de linha de comando

| Opção | O que faz |
|---|---|
| `--peso 62` | Seu peso na Terra, em kg, usado nos dados do tour (padrão: 70). |
| `--idade 21` | Sua idade em anos terrestres, usada nos dados do tour (padrão: 20). |
| `--tempo 10` | Velocidade inicial da simulação, em dias por segundo (padrão: 2). |

### Música de fundo

O projeto já vem com uma música em **domínio público**, que toca **em loop** enquanto o programa estiver aberto. A tecla `Tab` liga e desliga. A música é **"Vênus, a Portadora da Paz"**, da suíte *Os Planetas* de Gustav Holst, tocada pela Banda da Força Aérea dos Estados Unidos.

- **Formatos:** `assets/audio/musica.m4a` para o macOS e `musica.ogg` para o Linux, cada um no formato que o player do sistema lê.
- **Outra música:** coloque um arquivo `assets/audio/musica.mp3`. Ele tem prioridade e não vai para o git, porque cada um deve usar uma música que tenha o direito de usar. No Linux, o `.mp3` precisa do `ffplay` (pacote `ffmpeg`).
- **Como toca:** o OpenGL e o GLUT não têm som, então a música é tocada pelo player do próprio sistema (`afplay` no macOS; `ffplay` ou `paplay` no Linux), num processo separado que é encerrado quando o programa fecha (`logic/musica.cpp`).

No Windows, rode `make` e `./sistema-solar.exe` no terminal "MSYS2 UCRT64", na raiz do projeto.

### Onde foi testado

O programa foi compilado e aberto em **Linux (Ubuntu), macOS e Windows** (MSYS2). Em cada sistema ele abriu a janela, mostrou a cena com as texturas e tocou a música de fundo, que parou junto com o programa. O Linux também foi testado num container Ubuntu 24.04, com o comando `g++` de uma linha.

- **Linux e macOS:** compilam, rodam e tocam a música.
- **Windows:** compila e roda (com o OpenGL por software da máquina de teste). A música não pôde ser conferida, porque a máquina de teste não tem placa de som: o Windows responde "A problem occurred in initializing MCI". Num computador com som, ela usa o player de mídia do próprio Windows (MCI).

### Problemas comuns

- **`GL/glut.h: No such file or directory`** (Linux): instale o `freeglut3-dev`.
- **Planetas sem textura (só cor)** e aviso `não foi possível carregar a textura` no terminal: o programa foi executado fora da raiz do projeto.
- **Avisos de "deprecated" no macOS:** a Apple marca o OpenGL como obsoleto. O Makefile já esconde esses avisos com `-DGL_SILENCE_DEPRECATION`.

---

## Controles

O programa usa o teclado (`glutKeyboardFunc`, como nas teclas que movem as juntas do `robot.c`) e o mouse. Segurar uma tecla repete o movimento.

| Tecla | Ação |
|---|---|
| `W` `A` `S` `D` | Mover a câmera. Seguindo um planeta: `W`/`S` aproximam e afastam, `A`/`D` giram em volta dele |
| `Q` / `E` | Descer / subir |
| `I` `J` `K` `L` | Olhar para cima, esquerda, baixo e direita. Seguindo um planeta: girar em volta dele |
| Arrastar com o botão esquerdo | Apontar a câmera (olhar em volta). Seguindo um planeta: girar em volta dele. Durante o voo do tour, quem guia é a curva |
| Rodinha do mouse | Seguindo um planeta: aproximar / afastar. Câmera livre: andar para a frente / para trás (funciona com o freeglut, no Linux; o GLUT da Apple não informa a rodinha) |
| `1` a `8` | Seguir um planeta (1 = Mercúrio … 8 = Netuno) |
| `0` / `9` | Seguir o Sol / voltar para a câmera livre |
| `T` | Começar / sair do tour |
| `N` / `P` | Tour: próximo / anterior astro. Depois de Netuno, `N` mostra o texto do fim e a estação; durante o texto, `N` pula e `P` volta a Netuno |
| `C` | Mostrar / esconder a curva de Bézier do tour, com os pontos de controle. **Começa desligado.** |
| `Espaço` | Pausar / continuar (a simulação, o tour e os asteroides) |
| `+` / `-` | Dobrar / reduzir à metade a velocidade do tempo |
| `R` | Inverter o sentido do tempo |
| `O` | Mostrar / esconder as órbitas |
| `B` | Mostrar / esconder o cinturão de asteroides |
| `X` | Ligar / desligar os asteroides que passam pela cena |
| `H` | Mostrar / esconder o minimapa |
| `Z` | Ligar / desligar o z-buffer (Prática 03) |
| `F` | Alternar entre `GL_SMOOTH` e `GL_FLAT` (Prática 04) |
| `[` / `]` | Menos / mais polígonos em todos os objetos: esferas, rochas, anel e céu (Prática 04) |
| `M` | Mostrar / esconder o painel de dicas dos comandos |
| `Tab` | Ligar / desligar a música de fundo |
| `V` | Alternar entre `gluPerspective` e `glOrtho` (Prática 02) |
| `U` | Ligar / desligar a luz do Sol, `GL_LIGHT0` (Prática 04) |
| `G` | Ligar / desligar a lanterna, `GL_LIGHT1` spotlight (Prática 04) |
| `Y` | Trocar o modo de textura: `GL_MODULATE` → `GL_REPLACE` → `GL_DECAL` → `GL_BLEND` → `GL_ADD` (Prática 05) |
| `Esc` | Sair |

### O que aparece na tela e no terminal

**Na janela:**

- **No alto, à esquerda:** o que a câmera está fazendo, a data simulada, a velocidade do tempo e quantos polígonos foram desenhados no quadro.
- **Sobre os astros:** o nome de cada planeta e do Sol. O astro em foco (seguido ou visitado pelo tour) fica em destaque, e as luas dele também ganham nome. Astros escondidos atrás de outros ficam sem nome.
- **No alto, à direita:** o painel com os dados e as curiosidades do astro em foco.
- **Embaixo, à esquerda:** o painel de **dicas dos comandos**. Cada opção mostra seu estado: sombreamento `GL_SMOOTH`/`GL_FLAT`, z-buffer, curva de Bézier, nível de polígonos, projeção, luzes e modo de textura. A tecla `M` esconde e mostra o painel.

**No terminal:**

- **Ao abrir:** a lista de teclas.
- **Quando o tour chega num astro:** todos os dados, os cálculos (*"Uma balança marcaria 26,6 kg"* em Marte, *"Sua idade: 10,6 anos daqui"*, *"A luz do Sol leva 12 min 40 s para chegar aqui"*) e as curiosidades.
- **A cada tecla de opção:** um aviso, como `> Z-buffer (GL_DEPTH_TEST): desligado`.
- **A cada 10 segundos:** a data simulada, a velocidade do tempo e o FPS (Prática 01).
---

## Organização do código

Cada objeto da cena, cada planeta e cada parte da lógica tem o seu arquivo. O `main.cpp` só junta tudo.

```
src/
├── main.cpp            janela, callbacks do GLUT (display, reshape, teclado, idle) e ordem de desenho
├── base.h              inclui GL/GLU/GLUT do jeito certo em cada sistema e funções de apoio
├── hud.*               textos na tela: nomes dos astros, painel de curiosidades e dicas dos comandos
├── interface.*         minimapa (segundo viewport + glOrtho) e textos escritos no terminal
├── abertura.*          texto do fim do tour: a frase e o parágrafo que sobe em perspectiva
├── objects/            o que aparece na cena
│   ├── astro.*         struct Astro, órbita elíptica (Kepler), desenho recursivo planeta → luas e anel
│   ├── asteroides.*    rocha irregular, cinturão de asteroides e asteroides que passam pela cena
│   ├── fundo.*         céu com a Via Láctea e estrelas
│   ├── estacao.*       Estrela da Morte do fim do tour (esfera com textura)
│   └── planets/        um arquivo para cada astro: números, luas, textura e curiosidades
│       ├── sol.cpp  mercurio.cpp  venus.cpp  terra.cpp  marte.cpp
│       ├── jupiter.cpp  saturno.cpp  urano.cpp  netuno.cpp
│       └── planetas.*  lista dos astros e ferramentas planeta(), orbitaReal(), dadosReais(), lua()
└── logic/              controle
    ├── camera.*        projeção, câmera livre e câmera que segue um astro
    ├── tour.*          o tour: curvas de Bézier, suavização, volta em torno do astro
    ├── desvio.*        faz a curva de Bézier contornar os astros
    ├── tempo.*         tempo simulado (pausar, acelerar, inverter) e calendário
    └── aparencia.*     luz do Sol, lanterna, materiais e leitura das texturas PPM

assets/textures/        texturas em PPM (planetas, Lua, anel, céu e Estrela da Morte)
docs/img/               imagens e GIFs deste README
```

---

## Elementos de cada atividade prática

Para cada prática: o exercício da aula, onde ele aparece no projeto e como mostrar o efeito na tela.

### Prática 01 — Introdução ao OpenGL (`hello.c`, `double.c`)

| Na aula | No projeto | Como mostrar |
|---|---|---|
| Primitivas: linha, triângulo, hexágono e o contorno dele | `GL_POINTS` (estrelas, `fundo.cpp`), `GL_LINE_LOOP` (órbitas, `astro.cpp`), `GL_POLYGON` em hexágono (planetas no minimapa), `GL_TRIANGLES` (seta da câmera no minimapa), `GL_QUADS` (fundo do minimapa) e `GL_QUAD_STRIP` (anel, rochas) | Abrir o programa |
| Buffer duplo e `glutSwapBuffers` × `glFlush` | `GLUT_DOUBLE` + `glutSwapBuffers()` (`main.cpp`) | A animação não pisca |
| Animação com a função idle (`spinDisplay`) | `glutIdleFunc(idle)` avança a animação (`main.cpp`) | — |
| "Calcule o FPS" | FPS medido com `glutGet(GLUT_ELAPSED_TIME)` e escrito no terminal a cada 10 s | Olhar o terminal |

### Prática 02 — Visualização 3D (`cube.c`, `robot.c`)

| Na aula | No projeto | Como mostrar |
|---|---|---|
| `gluLookAt` | Câmera livre, câmera que segue e tour (`camera.cpp`) | `W A S D`, `I J K L`, `1`–`8` |
| `gluPerspective` × `glOrtho` | `aplicarProjecao()` em `camera.cpp` | Tecla `V` |
| Câmera vendo o cubo de cima para baixo | Minimapa: `gluLookAt` de cima + `glOrtho`, num segundo `glViewport` (`minimapa.cpp`) | Canto inferior direito (tecla `H`) |
| Braço robótico com `glPushMatrix`/`glPopMatrix` | Hierarquia Sol → planeta → lua: cada nível empilha a translação da órbita, a inclinação do eixo e a rotação (`astro.cpp`) | Seguir Júpiter (`5`) ou Urano (`7`) |
| Uma tecla para cada junta | Teclas que movem e giram a câmera passo a passo, como as juntas do braço | `W A S D`, `I J K L` |

### Prática 03 — Transformações e visibilidade (`cube.c`, `robot_vis.c`)

![Tecla Z: z-buffer ligado e desligado](docs/img/zbuffer.gif)

*Tecla `Z`: sem o z-buffer, a metade de trás de Júpiter (o lado noturno) é pintada por cima da frente, e as luas e órbitas atrás dele aparecem na frente.*

| Na aula | No projeto | Como mostrar |
|---|---|---|
| Oclusão errada sem z-buffer | `GL_DEPTH_TEST` liga e desliga: sem ele, quem é desenhado depois fica na frente (luas atrás do planeta aparecem na frente, e a metade de trás da esfera cobre a da frente) | Tecla `Z` |
| `GLUT_DEPTH`, `glEnable(GL_DEPTH_TEST)`, `GL_DEPTH_BUFFER_BIT` | `main.cpp` (`main()`, `inicializarOpenGL()`, `display()`) | — |

### Prática 04 — Iluminação e sombreamento (`light.c`, `movelight.c`)

| | |
|---|---|
| ![Tecla F e teclas [ ]: GL_FLAT e poucas fatias](docs/img/sombreamento.gif) | ![Tecla G: lanterna no lado noturno da Terra; tecla U: Sol desligado](docs/img/lanterna.gif) |
| *`F` liga o `GL_FLAT` e `[` tira fatias e pilhas da esfera: as faces aparecem.* | *No lado noturno da Terra, `G` liga a lanterna (spotlight presa à câmera). Com `U` o Sol se apaga e só a lanterna ilumina.* |

| Na aula | No projeto | Como mostrar |
|---|---|---|
| Parâmetros ambiente, difuso e especular da luz | `GL_LIGHT0` (o Sol) em `aparencia.cpp` | — |
| Luz posicional (w = 1) | O Sol é uma luz posicional no centro da cena, posicionada **depois** do `gluLookAt`, presa ao mundo | Lado dia e lado noite dos planetas |
| Lanterna (spotlight) com atenuação | `GL_LIGHT1` com `GL_SPOT_CUTOFF`, `GL_SPOT_EXPONENT` e as três atenuações (`aparencia.cpp`) | Ir para o lado noturno de um planeta e apertar `G` |
| Luz que se move com a câmera (`movelight.c`) | A lanterna é posicionada **antes** do `gluLookAt`, com a matriz identidade, e anda junto com a câmera | Tecla `G` e mover a câmera |
| Tecla para ligar e desligar as luzes | `glEnable`/`glDisable(GL_LIGHT0)` e `GL_LIGHT1` | Teclas `U` e `G` |
| `GL_FLAT` × `GL_SMOOTH` | `glShadeModel` (`main.cpp`) | Tecla `F` |
| Fatias (slices) e pilhas (stacks) da esfera | Nível de detalhe de 0 a 4 (`base.h`) para **todos os objetos**: esferas de 6×4 até 96×64 (`astro.cpp`, `fundo.cpp`), rochas e anel com mais ou menos divisões (`asteroides.cpp`). A quantidade de polígonos aparece na tela | Teclas `[` e `]`, junto com `F` |
| Material com reflexo especular | `glMaterialfv(GL_SPECULAR)` e `GL_SHININESS` no reflexo do Sol nos oceanos da Terra, e cor do material em todos os objetos (`definirMaterial`) | Seguir a Terra (`3`) |

### Prática 05 — Mapeamento de texturas (`checker.c`)

![Tecla Y: GL_MODULATE, GL_REPLACE, GL_DECAL, GL_BLEND e GL_ADD](docs/img/texturas.gif)

*Tecla `Y`: os cinco modos de textura do `checker.c`. `GL_MODULATE` (com luz), `GL_REPLACE` (ignora a luz), `GL_DECAL`, `GL_BLEND` e `GL_ADD`.*

| Na aula | No projeto | Como mostrar |
|---|---|---|
| `loadTexture()` com `gluBuild2DMipmaps` | `carregarTextura()` em `aparencia.cpp`: os mesmos passos do `loadTexture()` da aula (`glGenTextures`, `glBindTexture`, `glTexParameteri`, `GL_LINEAR_MIPMAP_LINEAR`, `gluBuild2DMipmaps`). A imagem vem de um arquivo PPM lido pelo próprio programa, em vez do stb_image. | — |
| `GL_REPEAT` × `GL_CLAMP` | Planetas com `GL_REPEAT` e o anel com `GL_CLAMP` | — |
| Textura numa esfera: `gluNewQuadric` + `gluQuadricTexture` + `gluSphere` | Todos os astros e o céu (`astro.cpp`, `fundo.cpp`) | Abrir o programa |
| `GL_DECAL`, `GL_REPLACE`, `GL_MODULATE`, `GL_BLEND`, `GL_ADD` | `GL_MODULATE` faz a textura receber a luz. A tecla `Y` troca o modo dos planetas entre os cinco. | Tecla `Y` |
| Coordenadas de textura | Rochas com coordenadas de textura calculadas à mão (`rocha.cpp`) | Cinturão e asteroides |

### Prática 06 — Curvas paramétricas (`bezcurve.c`)

| Na aula | No projeto | Como mostrar |
|---|---|---|
| Curva de Bézier com `glMap1f` + `glEvalCoord1f`, desenho dos pontos de controle | Curva do voo do tour (`tour.cpp`), na cena e no minimapa | Tecla `C` durante o tour (começa desligado) |
| "O P4 de uma spline deve ser o P1 da próxima" | Cada trecho do tour começa onde a câmera está e na direção em que ela ia, então os trechos se emendam sem quina | `T`, depois `N` várias vezes |
| Mexer nos pontos de controle muda a curva | A curva **contorna os astros**: se algum ponto dela cai dentro de um planeta, lua, anel ou do Sol, P1 e P2 são empurrados para fora até ela passar livre (`desvio.cpp`) | `C` e um voo que passa perto do Sol |
| Mover uma câmera com splines | É o próprio tour: a câmera voa pela Bézier, com suavização `3t² − 2t³` (sai devagar, acelera e freia) | Tecla `T` |

---

## O que foi ensinado (e as exceções)

O código usa as funções que aparecem nas seis atividades práticas:

- **GLUT:** `glutInit`, `glutInitDisplayMode`, `glutInitWindowSize`, `glutCreateWindow`, `glutDisplayFunc`, `glutReshapeFunc`, `glutKeyboardFunc`, `glutIdleFunc`, `glutPostRedisplay`, `glutSwapBuffers`, `glutMainLoop`, `glutGet`.
- **Câmera e matrizes:** `gluLookAt`, `gluPerspective`, `glOrtho`, `glViewport`, `glMatrixMode`, `glLoadIdentity`, `glPushMatrix`/`glPopMatrix`, `glTranslatef`, `glRotatef`.
- **Primitivas:** `glBegin`/`glEnd`, `glVertex3f`, `glNormal3f`, `glColor3f`, `glPointSize`.
- **Visibilidade e luz:** `glEnable`/`glDisable`, `glClear`, `glClearColor`, `glShadeModel`, `glLightf(v)`, `glMaterialf(v)`.
- **Texturas:** `glGenTextures`, `glBindTexture`, `glTexParameteri`, `glTexEnvi`, `glTexCoord2f`, `gluBuild2DMipmaps`, `gluNewQuadric`, `gluQuadricTexture`, `gluSphere`.
- **Curvas:** `glMap1f`, `glEvalCoord1f`.

**Exceções:**

- **Mouse (`main.cpp`):** `glutMouseFunc` aparece no `double.c` e no `movelight.c`. Para acompanhar o arrasto foi preciso também `glutMotionFunc`, que chama o programa enquanto o mouse se move com o botão pressionado.

- **Música (`logic/musica.cpp`):** não usa OpenGL; chama o player do sistema com `fork`/`execl` (POSIX).

**Nos textos da tela (`hud.cpp`):**

- `glutBitmapCharacter`, `glutBitmapWidth`, `glRasterPos2f` e `gluOrtho2D`: escrevem o texto, numa projeção em pixels por cima da cena.
- `glRectf`: desenha o fundo dos painéis.
- `gluProject`: converte a posição 3D de um astro no pixel onde vai o nome.
- `glReadPixels` (só a profundidade de um pixel): esconde o nome de um astro que está atrás de outro.

**No texto do fim do tour (`abertura.cpp`):**

- `glutStrokeCharacter` e `glutStrokeWidth`: a fonte vetorial do GLUT. Cada letra é feita de linhas no espaço 3D, então o texto pode ser deitado para trás com `glRotatef` e diminuir com a distância na perspectiva, o que a fonte bitmap não permite. Essa fonte não tem acentos, então os acentos são desenhados à mão com `GL_LINE_STRIP`.

Algumas ideias do planejamento ficaram de fora ou foram feitas de outro jeito:

| Ideia | O que foi feito |
|---|---|
| Clicar num planeta para ir até ele | Removido (precisaria de `gluUnProject`); o mouse só aponta a câmera |
| Anel com transparência e brilho do Sol | As falhas do anel já vêm pretas na textura. O brilho foi removido (precisaria de `glBlendFunc`). |
| Sol "acendendo" com `GL_EMISSION` | O Sol é desenhado com a iluminação desligada |
| Display lists para as estrelas e o cinturão | Desenho direto a cada quadro, com 300 rochas simples |
| Marca do pouso com `glPolygonOffset` | Removida |
| Leitura de JPG/PNG com o stb_image | As texturas foram convertidas para PPM, um formato simples que o programa lê sozinho |

---

## Como funciona

### O tour

Cada trecho do voo é uma **Bézier cúbica** com 4 pontos de controle:

- **P0:** onde a câmera está.
- **P1:** P0 mais a direção em que a câmera já estava indo, para emendar com o trecho anterior.
- **P2:** um ponto mais afastado e acima do destino, para a câmera chegar de frente.
- **P3:** o ponto de vista do lado iluminado do astro.

O astro continua orbitando durante o voo, por isso P2 e P3 são recalculados a cada quadro em relação ao centro dele. O parâmetro da curva passa pela **suavização `3t² − 2t³`**.

**A curva não atravessa nenhum astro.** A cada quadro, `desvio.cpp` amostra a curva em 48 pontos e confere se algum cai dentro da "bolha" de um astro (o raio dele, ou o do anel, mais uma folga). Se cair, o ponto mais afundado é empurrado para fora, na direção que sai do centro do astro. Só P1 e P2 podem andar, porque o começo e o fim são fixos. Pela fórmula da Bézier, mover P1 de Δ1 e P2 de Δ2 move aquele ponto B(t) de `3(1−t)²t·Δ1 + 3(1−t)t²·Δ2`. O programa usa o menor empurrão que tira o ponto do astro e repete até a curva ficar livre. Como os planetas continuam andando, isso é refeito em todo quadro, e a curva se afasta de quem chega perto.

Testado em 360 voos (todos os pares de paradas, em 5 datas diferentes): a câmera nunca entrou num astro.

Ao chegar, a câmera dá uma volta completa em torno do astro (mostrando as luas) e para de novo no lado iluminado. O painel da tela mostra as curiosidades, e o terminal mostra os dados completos. O tour tem os estados `DESLIGADO`, `VOANDO` e `NO_ASTRO` (que espera `N` ou `P`), mais dois para o fim: `TEXTO` e `ESTACAO`.

### O fim do tour

Depois de Netuno, `N` leva ao estado `TEXTO`. Durante 60 segundos a cena dá lugar ao céu estrelado e ao texto (`abertura.cpp`):

- **A frase** *"Em uma galáxia muito muito distante..."* acende e apaga no centro da tela (fonte bitmap, como o resto da tela).
- **O parágrafo** usa a fonte vetorial do GLUT numa projeção em perspectiva própria (`gluPerspective`). O plano do texto é deitado 62° para trás com `glRotatef` e sobe devagar, então as linhas diminuem com a distância. Para sumir ao longe sem mistura de cores (`glBlendFunc`), a cor de cada linha escurece aos poucos até o preto do fundo. O título é centralizado e as linhas do parágrafo são justificadas espalhando a sobra entre os espaços.

Quando o texto acaba, a câmera voa até a **Estrela da Morte** (`estacao.cpp`), que surge além de Netuno, na direção dele. A estação entra na lista de obstáculos de `desvio.cpp`, então a curva também a contorna. Ao chegar, a câmera dá uma volta nela e o painel mostra suas curiosidades. A estação é uma esfera montada à mão com `GL_QUAD_STRIP` e uma única textura (`estrela_da_morte.ppm`): uma imagem equirretangular com a trincheira no equador e o prato pintado 21,6° acima dela. A esfera é girada para o prato da imagem ficar virado para o lado de onde a câmera chega.

### Posição real dos planetas

O tempo é contado em **dias desde J2000** (01/01/2000, 12h). Para cada planeta, a tabela do JPL dá a longitude média L e a longitude do periélio ϖ em J2000. A anomalia média é M = (L − ϖ) + 360° · dias / período, e a **equação de Kepler** (`M = E − e·sen E`, resolvida pelo método de Newton) dá a posição na elipse. Com isso o planeta anda mais rápido perto do Sol. O programa começa em 07/12/2026, quando a Terra está a cerca de 75° de longitude.

### Escala didática

Na escala real os planetas seriam pontos invisíveis: com o Sol do tamanho de uma bola de futebol, Netuno ficaria a 1,5 km. Por isso **os raios são comprimidos e as distâncias encurtadas**. Já os **períodos**, as **excentricidades** e as **inclinações dos eixos** são os reais.


Outras simplificações: todas as luas orbitam no plano do equador do seu planeta. Isso é verdade para Júpiter, Saturno e Urano, mas a Lua real fica perto do plano da órbita da Terra, e no programa ela fica inclinada junto com o eixo da Terra. As rochas dos asteroides usam normais que apontam do centro para fora.
---

## Principais problemas encontrados

- **A inclinação do eixo girava junto com a órbita.** Com rotate + translate para ir até a órbita, o sistema de coordenadas do planeta também girava, e o eixo da Terra apontava sempre para o Sol. A posição passou a ser calculada pela equação de Kepler e aplicada só com `glTranslatef`.
- **Luz errada nas rochas.** As rochas eram esticadas com `glScalef`, que deixa as normais com o comprimento errado: a luz das aulas supõe normais unitárias. A solução sem funções extras foi esticar os vértices no próprio código e corrigir as normais na mão (dividir pelo mesmo fator e normalizar).
- **Anel sem transparência.** Sem `glBlendFunc`, as partes transparentes da imagem do anel apareciam brancas. Na conversão para PPM, a cor de cada pixel foi multiplicada pela transparência dele, e as falhas ficaram pretas como o espaço. O anel C, quase transparente, cobria o planeta com uma faixa escura, então o disco começa no anel B.
- **Cores trocadas no Windows.** No teste no Windows, Saturno, Marte e Netuno apareceram com as cores trocadas. O git do Windows converte fim de linha (LF → CRLF) em arquivos que julga ser texto, e algumas texturas PPM sem bytes zero no começo eram tratadas assim: os pixels ficavam deslocados em um byte. O `.gitattributes` agora marca texturas, imagens e áudio como binários.
- **Texturas sem biblioteca.** Para não depender do stb_image, as imagens foram convertidas para PPM (P6): um cabeçalho de texto e os pixels RGB em seguida. Ler esse formato leva poucas linhas (`lerPPM` em `aparencia.cpp`). Para o repositório não ficar pesado, as texturas grandes ficaram com 1024×512.
- **Acentos no texto da tela.** As fontes do GLUT usam Latin-1, e o código está em UTF-8. Escrever "Júpiter" direto saía com lixo, então `hud.cpp` converte os acentos antes de chamar `glutBitmapCharacter`.
- **Rochas com mais ou menos polígonos.** As rochas eram sorteadas vértice por vértice, e mudar a quantidade de polígonos mudava a forma delas. Agora o raio de cada rocha é uma soma de senos da direção (uma função suave), e a mesma rocha pode ser desenhada com qualquer resolução.
- **A curva atravessava o Sol e os planetas.** O voo de um planeta a outro do lado oposto do Sol passava por dentro dele. Agora P1 e P2 são empurrados para fora até nenhum ponto da curva cair dentro de um astro. Um caso difícil: Mercúrio no periélio fica tão perto do Sol que o ponto de chegada cai dentro da "bolha" de segurança do Sol. Nesse caso a bolha encolhe só o suficiente para o ponto de chegada ficar de fora, e a curva continua contornando o Sol.
- **O planeta se move durante o voo.** Com uma curva fixa, a câmera chegava aonde o planeta *estava*. P2 e P3 passaram a ser recalculados a cada quadro.
- **Salto na chegada do tour.** No fim do voo a câmera vira uma câmera de "seguir". O tour passou a usar as mesmas funções da câmera (`pontoEmVolta`, `anguloLadoIluminado`, `distanciaParaVer`), e não há mais salto.
- **Planeta preto ao seguir.** A câmera começava no lado noturno. Agora ela começa entre o Sol e o planeta, desviada 40°.

## O que pode ser melhorado (e como)

- **Painel mais bonito:** com `glEnable(GL_BLEND)`, o fundo dos painéis poderia ser semitransparente.
- **Transparência:** com `glEnable(GL_BLEND)` e `glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA)`, o anel C de Saturno e um brilho em volta do Sol ficariam translúcidos.
- **Desempenho:** guardar as estrelas e o cinturão em *display lists* (`glNewList`) evitaria recalcular a geometria a cada quadro.
- **Clicar num planeta:** `gluUnProject` transforma o clique num raio 3D, e daria para testar qual esfera ele atinge.
- **Inclinação das órbitas:** todos os planetas estão no mesmo plano. Com a inclinação e o nodo ascendente de cada órbita (tabelas do JPL), as posições ficariam completas.
- **Sombras e eclipses:** a Lua não faz sombra na Terra. Exigiria técnicas além do OpenGL 2.1 fixo (shadow mapping com shaders).

## O que cada integrante fez

*(a preencher pelo grupo)*

| Integrante | Parte | Arquivos | Práticas |
|---|---|---|---|
| Pessoa A | Motor da cena: astros, órbitas, hierarquia de luas, anel, asteroides, fundo, luzes e texturas | `objects/astro`, `asteroides`, `fundo`; `logic/aparencia` | 01, 02, 03, 04, 05 |
| Pessoa B | Câmera e tour: câmera livre, curvas de Bézier, suavização, desvio dos astros e minimapa | `logic/camera`, `tour`, `desvio`; minimapa em `interface` | 02, 06 |
| Pessoa C | Conteúdo e interface: os planetas e seus dados, tempo e calendário, textos na tela, terminal, teclas, README | `objects/planets/*`; `logic/tempo`; `hud`; terminal em `interface`; `main.cpp` | 01 |

---

## Créditos

- **Fim do tour:** a frase de abertura e a Estrela da Morte são uma homenagem a *Star Wars*; o projeto não tem relação com a Lucasfilm. O parágrafo e o modelo da estação são originais; a imagem da textura da Estrela da Morte foi fornecida pelo grupo.
- **Inspiração:** [Bertrand-DB/Projeto_ICG](https://github.com/Bertrand-DB/Projeto_ICG), pela ideia de um sistema solar com câmera livre e informações dos planetas. Nenhum código foi copiado: este projeto foi escrito do zero, com tour guiado por curvas de Bézier e várias luas por planeta.
- **Dados:** [NASA Planetary Fact Sheet](https://nssdc.gsfc.nasa.gov/planetary/factsheet/) (períodos, diâmetros, gravidade, distâncias e excentricidades) e JPL, [*Approximate Positions of the Planets*](https://ssd.jpl.nasa.gov/planets/approx_pos.html) (longitudes médias e do periélio em J2000). O tempo da luz usa 499 s por unidade astronômica.
- **Música:** "Venus, the Bringer of Peace", de *The Planets* (Gustav Holst), pela United States Air Force Band. Domínio público (obra do governo dos EUA). Fonte: [Wikimedia Commons](https://commons.wikimedia.org/wiki/File:Holst-_venus.ogg).
- **Texturas:** [Solar System Scope](https://www.solarsystemscope.com/textures/), licença [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/), convertidas para PPM e reduzidas. As luas sem textura própria usam a textura da Lua tingida.
