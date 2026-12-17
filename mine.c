/*
 * Projeto Minecraft
 *
 * Reúne o que foi visto nas semanas 1 a 12, na aula de texturas e
 * transparência e na de iluminação:
 *   Semana 1: janela, laço principal, tempo de quadro, FPS, ESC
 *   Semana 2: primitivas (GL_QUADS) e cor por face
 *   Semana 3: cubo 3D, buffer de profundidade, descarte de faces,
 *             transformações e instâncias com glPushMatrix/glPopMatrix
 *   Semana 4: perspectiva, correção de proporção, câmera com gluLookAt
 *             e navegação pelo teclado
 *   Semana 5: teclado lido por estado, movimento escalado pelo tempo de
 *             quadro, mouse com yaw e pitch e captura do cursor, colisão
 *             por caixa alinhada aos eixos, câmera em primeira e
 *             terceira pessoa e aproximação pelo campo de visão
 *   Texturas e transparência: atlas de texturas lido de um PPM,
 *             coordenadas por face, filtro GL_NEAREST, GL_MODULATE com a
 *             iluminação, canal alfa com cor-chave, recorte (teste de
 *             alfa) nas folhas, mistura no vidro e na água, desenho em
 *             três passadas e remoção das faces que um vizinho opaco
 *             esconde
 *   Iluminação: luz ambiente, difusa e especular, materiais, normais
 *             por face, normalização, sombreamento plano e Gouraud, luz
 *             pontual e direcional, demonstração isolada (tecla I),
 *             texturas procedurais e água e fogo em shaders GLSL
 *   Semana 8: plantas em planos cruzados, itens como imagem que acompanha
 *             a câmera, céu em domo com sol e lua, neblina e ciclo de dia
 *             e noite, que move a luz direcional
 *   Semana 9: gameplay. Raio da mira com percurso em grade (Amanatides e
 *             Woo) e contorno do bloco selecionado; quebrar e colocar
 *             blocos pelo mouse (glutMouseFunc); itens soltos que caem e
 *             são recolhidos; gravidade, pulo e colisão vertical; inimigos
 *             articulados que surgem à noite, perseguem, atacam e são
 *             atacados (raio contra caixa)
 *   Semana 10: interface 2D sobre a cena: menu principal, pausa e
 *             instruções como estados do jogo, botões com o mouse, mira,
 *             barra de nove itens com miniaturas 3D e informações em tela
 *   Semana 11: áudio digital e partículas. Sons dos eventos com
 *             variantes, passos por material, sons contínuos de fogo e
 *             água posicionais (miniaudio.h), ambiente de dia e noite;
 *             fragmentos, fumaça, faíscas, respingos e poeira como
 *             billboards, na mesma fila ordenada do vidro e da fogueira
 *   Semana 12: geração procedural. Terreno por ruído de valor com
 *             oitavas a partir de uma semente; água até o nível do mar e
 *             areia nas margens; árvores e flores espalhadas por hash; o
 *             mundo dividido em pedaços de 16 x 16 colunas, gerados e
 *             descartados conforme o personagem anda, com as alterações
 *             do jogador guardadas à parte
 *
 * Cenário: um mundo sem borda, gerado a partir de uma semente, com
 * colinas, picos nevados, lagos, praias, árvores e flores. Perto do ponto
 * inicial ficam uma casinha de vidro, uma fogueira, itens soltos e duas
 * nuvens. Os blocos são feitos com um único cubo de lado 1, desenhado
 * várias vezes em posições diferentes.
 *
 * Arquivos lidos da pasta atual (o jogo precisa ser rodado da pasta do
 * projeto): atlas.ppm (texturas dos blocos), sol.ppm e lua.ppm (astros)
 * as imagens .ppm de assets/ui (logotipo, subtítulo e versão do menu) e
 * os sons .wav de sons/.
 *
 * Eixos do mundo:
 *   x  esquerda para a direita, sem limite (também negativo)
 *   y  altura: 0 é o fundo, cresce para cima até ALTURA_MUNDO - 1
 *   z  fundo para a frente, sem limite (também negativo)
 *
 * Controles (no jogo; o menu principal usa o mouse, Tab e Enter):
 *   W / S        andar para frente / para trás
 *   A / D        andar para a esquerda / para a direita
 *   R            correr (segurando, junto com W, A, S, D)
 *   Setas < >    girar o olhar
 *   Espaço       pular (só apoiado no chão)
 *   Mouse        direção do olhar
 *   Botão esq.   atacar um inimigo, ou quebrar o bloco (segurando)
 *   Botão dir.   colocar o bloco da barra, encostado na face mirada
 *   1 a 9, roda  escolher o espaço da barra de itens
 *   C            trocar o que está na mão: nada, picareta ou espada
 *   + -          aproximar / afastar (campo de visão)
 *   Tab          liberar / capturar o cursor; clique também captura
 *   F5 ou V      alternar terceira (início) / primeira pessoa
 *   P            alternar perspectiva / ortográfica
 *   N / T        pular para a noite ou o dia / ciclo rápido (desligadas
 *                enquanto vale o desafio das noites, ver relogioLivre)
 *   O            alternar sol (direcional) / lâmpada (pontual)
 *   X            alternar atlas / texturas procedurais
 *   K / H        ir 4 pedaços à frente / voltar ao início (demonstração
 *                da geração e do descarte de pedaços, semana 12)
 *   I            abrir / fechar a demonstração de iluminação; nela,
 *                1 / 2 / 3 escolhem as componentes da luz, F / G o
 *                sombreamento plano / Gouraud e E a emissão do cubo
 *   ESC          abrir / fechar a pausa, ou voltar das instruções
 *   Q            sair (em um menu)
 *
 * Organização do arquivo, de cima para baixo:
 *   constantes, declarações antecipadas, texturas e transparência,
 *   iluminação, texturas procedurais e shaders, mundo, colisão, câmera,
 *   seleção e edição de blocos, itens, inimigos, dia e noite, áudio e
 *   partículas, entrada,
 *   menu e interface, mira e, no fim, desenho do quadro e main()
 *
 * Compilar e rodar (Linux):
 *   gcc mine.c -o mine -lGLEW -lGL -lGLU -lglut -lm -lpthread -ldl && ./mine
 *
 * Compilar e rodar (Windows, MinGW-w64 com freeglut e GLEW; o windres
 * embute o ícone):
 *   windres mine.rc -O coff -o mine.res.o
 *   gcc mine.c mine.res.o -o mine.exe -lglew32 -lfreeglut -lopengl32 -lglu32 \
 *       -lwinmm -lole32 -luuid -lm
 *   mine.exe
 *
 * A semente do mundo é o primeiro argumento (sem ele, SEMENTE_PADRAO):
 *   mine.exe 42        ou        ./mine 42
 *
 * Compilar e rodar (macOS, com a GLUT da Apple; sem roda do mouse):
 *   clang mine.c -o mine -framework OpenGL -framework GLUT \
 *         -framework ApplicationServices -lpthread -lm && ./mine
 *
 * Sem áudio (sem a miniaudio): acrescente -DS11_SEM_AUDIO.
 */

#ifdef _WIN32
#include <windows.h>
#include "resource.h"
#endif

#ifdef __APPLE__
/* macOS: usa a GLUT e o OpenGL nativos da Apple, sem GLEW; essa GLUT
   não tem a roda do mouse nem o Shift como tecla especial */
#define GL_SILENCE_DEPRECATION
#include <GLUT/glut.h>
#include <OpenGL/glu.h>
#include <ApplicationServices/ApplicationServices.h>   /* mouse no macOS,
                                                          ver movimentoMouse */
#else
#include <GL/glew.h>            /* carrega as funções do OpenGL */
#include <GL/freeglut.h>        /* janela, teclado, mouse e laço principal;
                                   a versão freeglut traz a roda do mouse */
#include <GL/glu.h>             /* gluPerspective e gluLookAt */
#endif

#include <stdio.h>              /* printf, sprintf */
#include <stdlib.h>             /* exit */
#include <math.h>               /* sinf, cosf, floorf, sqrtf, ceilf */
#include <ctype.h>              /* tolower */
#include <time.h>               /* time, para a semente do rand */
#include <string.h>             /* strcmp, memset */
#include <stdint.h>             /* uint32_t */

/* Semana 11: áudio pela miniaudio, biblioteca de um arquivo só (domínio
   público ou MIT-0, https://github.com/mackron/miniaudio). Com
   -DS11_SEM_AUDIO o jogo compila sem ela: as funções abaixo só fingem
   que não há dispositivo de som, e as partículas continuam. */
#ifdef S11_SEM_AUDIO
#define MA_SUCCESS 0
#define MA_TRUE 1
#define MA_FALSE 0
typedef int ma_result;
typedef struct { int sem_audio; } ma_engine;
typedef struct { int sem_audio; } ma_sound;
typedef struct { int sem_audio; } ma_sound_group;
static ma_result ma_sound_group_init(ma_engine *m, unsigned f, ma_sound_group *p, ma_sound_group *g) { (void)m; (void)f; (void)p; (void)g; return -1; }
static void ma_sound_group_set_volume(ma_sound_group *g, float v) { (void)g; (void)v; }
static void ma_sound_group_uninit(ma_sound_group *g) { (void)g; }
static ma_result ma_engine_init(void *o, ma_engine *m) { (void)o; (void)m; return -1; }
static void ma_engine_uninit(ma_engine *m) { (void)m; }
static ma_result ma_engine_set_volume(ma_engine *m, float v) { (void)m; (void)v; return -1; }
static ma_result ma_engine_play_sound(ma_engine *m, const char *f, void *x) { (void)m; (void)f; (void)x; return -1; }
static ma_result ma_sound_init_from_file(ma_engine *m, const char *f, unsigned a, void *b, void *c, ma_sound *s) { (void)m; (void)f; (void)a; (void)b; (void)c; (void)s; return -1; }
static void ma_sound_set_looping(ma_sound *m, int b) { (void)m; (void)b; }
static void ma_sound_set_volume(ma_sound *m, float b) { (void)m; (void)b; }
static void ma_sound_set_spatialization_enabled(ma_sound *m, int b) { (void)m; (void)b; }
static void ma_sound_set_min_distance(ma_sound *m, float v) { (void)m; (void)v; }
static void ma_sound_set_max_distance(ma_sound *m, float v) { (void)m; (void)v; }
static void ma_sound_set_rolloff(ma_sound *m, float v) { (void)m; (void)v; }
static void ma_sound_set_position(ma_sound *m, float x, float y, float z) { (void)m; (void)x; (void)y; (void)z; }
static void ma_engine_listener_set_position(ma_engine *m, int i, float x, float y, float z) { (void)m; (void)i; (void)x; (void)y; (void)z; }
static void ma_engine_listener_set_direction(ma_engine *m, int i, float x, float y, float z) { (void)m; (void)i; (void)x; (void)y; (void)z; }
static ma_result ma_sound_start(ma_sound *m) { (void)m; return -1; }
static void ma_sound_uninit(ma_sound *m) { (void)m; }
#else
#define MINIAUDIO_IMPLEMENTATION
#include "miniaudio.h"
#endif

#define PI 3.14159265f
/* ------------------------------------------------------------------ */
/* Volumes dos sons, todos de 0 a 1.                                  */
/* VOLUME_GERAL é o volume do jogo inteiro: multiplica TODOS os sons  */
/* (é o volume do motor da miniaudio). Os outros dizem o volume de    */
/* cada som em relação ao mais alto (a lava, 1). O que se ouve é      */
/* VOLUME_x * VOLUME_GERAL; assim, mudar VOLUME_GERAL sobe ou desce   */
/* tudo na mesma proporção, sem mudar o equilíbrio entre os sons, e   */
/* nenhum som passa de 1 (não distorce).                              */
/* ------------------------------------------------------------------ */
#define VOLUME_GERAL       0.50f  /* o jogo inteiro */
#define VOLUME_LAVA        1.00f  /* lava mais próxima (posicional) */
#define VOLUME_VENTO       0.45f  /* vento, dentro do deserto */
#define VOLUME_VENTO_NOITE 0.15f  /* a mais no vento, à noite */
#define VOLUME_EFEITOS     0.30f  /* quebrar, colocar, coletar, golpe, dano */
#define VOLUME_FOGUEIRA    0.35f  /* fogueira do início (posicional) */
#define VOLUME_AGUA        0.35f  /* água mais próxima (posicional) */
#define VOLUME_PASSOS      0.25f  /* passos, pulos e respingos ao andar */
#define VOLUME_DIA         0.20f  /* ambiente de dia */
#define VOLUME_NOITE       0.20f  /* ambiente de noite */
#define INFINITO 1e30f          /* "nunca": distância de um eixo paralelo ao raio */

/* Modos didáticos opcionais para a demonstração da Semana 10.
   Sem nenhuma flag, o projeto mantém o comportamento original. */
#ifndef DEMO_UI_MATRIX_ONLY   //Simula uma interface de usuário mínima, só com a matriz de blocos
#define DEMO_UI_MATRIX_ONLY 0 //Guarda apenas a matriz de projeção
#endif

#ifndef DEMO_UI_FIXED_BAR   //Simula uma interface de usuário mínima, só com a barra fixa de itens
#define DEMO_UI_FIXED_BAR 0 //A barra sai do centro ao redimensionar a janela
#endif

#ifndef DEMO_UI_RAW_MOUSE_Y   //Simula a necessidade de considerar o espelhamento do mouse
#define DEMO_UI_RAW_MOUSE_Y 0 //A GLUT fornece a posição do mouse com origem no canto superior esquerdo
#endif                        //A interface OpenGL foi configurada com origem no canto inferior esquerdo

#ifndef DEMO_UI_PAUSE_CLOCK   //Simula o arremesso do personagem na pausa segurando botão de movimento
#define DEMO_UI_PAUSE_CLOCK 0 //O relógio do jogo continua contando mesmo pausado, precisa reiniciar
#endif

#define DEMO_UI_FIXED_BAR_X 215.0f

/* Modos didáticos da Semana 12 (geração procedural). Cada um reproduz
   um defeito que a aula mostra antes da regra que o corrige. Sem
   nenhuma flag, o mundo é gerado do jeito certo. Ver
   demonstracao/semana12/README.md. */
#ifndef DEMO_PCG_RAND     /* 1: altura de cada coluna sorteada com rand(): */
#define DEMO_PCG_RAND 0   /*    espetos, e o terreno muda ao voltar        */
#endif

#ifndef DEMO_PCG_LOCAL    /* 1: o ruído recebe a posição DENTRO do pedaço: */
#define DEMO_PCG_LOCAL 0  /*    o mesmo pedaço repetido em toda direção    */
#endif

#ifndef DEMO_PCG_TRUNCA   /* 1: índice do pedaço com divisão que trunca    */
#define DEMO_PCG_TRUNCA 0 /*    rumo a zero: faixa duplicada perto da      */
#endif                    /*    origem, nas coordenadas negativas          */

/* ------------------------------------------------------------------ */
/* Tipos de bloco                                                     */
/* Cada tipo é só um número com nome. O número não muda a forma do    */
/* bloco (todos são o mesmo cubo); ele só escolhe a aparência: a      */
/* célula do atlas de cada face, em celulaDaFace(), ou a cor sólida,  */
/* em corDaFace(). Para criar um tipo novo: um #define aqui e um case */
/* em uma das duas.                                                   */
/* VAZIO marca uma posição sem bloco na matriz do mundo. Os tipos de  */
/* PELE a OLHO não aparecem no mundo: são as cores do personagem.     */
/* ------------------------------------------------------------------ */

#define VAZIO   0
#define GRAMA   1
#define TERRA   2
#define PEDRA   3
#define TRONCO  4
#define FOLHA   5
#define AREIA   6
#define AGUA    7
#define NUVEM   8
#define NEVE    9
#define PELE    10
#define CABELO  11
#define CAMISA  12
#define CALCA   13
#define SAPATO  14
#define OLHO_BRANCO 15
#define OLHO    16
#define VIDRO   17      /* semitransparente, da casinha de vidro */
#define PLANTA  18      /* planta em plano cruzado (semana 8) */
#define ZUMBI_PELE   19 /* cores do inimigo; ZUMBI_PELE também é o item */
#define ZUMBI_CAMISA 20 /* que ele deixa ao morrer ("carne")            */
#define ZUMBI_CALCA  21
#define ZUMBI_DANO   22 /* o inimigo todo fica vermelho ao ser atingido */
#define MACA         23 /* item: maçã, só aparece solta no chão          */
/* blocos do deserto, da construção e da luz */
#define ARENITO      24
#define CACTO        25
#define TABUAS       26
#define TIJOLO       27
#define ARGILA       28 /* argila cozida, de cor terrosa */
#define LANTERNA     29 /* emite luz; modelo próprio, menor que o cubo */
#define LAVA         30 /* emite luz e fere quem entra */
/* plantas em planos cruzados, cada uma com a sua célula no atlas */
#define CAPIM        31
#define FLOR_AMARELA 32
#define ARBUSTO_SECO 33
/* cores dos inimigos novos e da flecha, como as ZUMBI_ */
#define ESQUELETO_OSSO   34
#define ESQUELETO_SOMBRA 35 /* olhos, juntas e costelas */
#define ARCO             36
#define CREEPER_PELE     37
#define CREEPER_ROSTO    38
#define CREEPER_PAVIO    39 /* o creeper clareia enquanto o pavio queima */
#define FLECHA_HASTE     40
#define FLECHA_PENA      41
#define NUM_TIPOS    42 /* tamanho dos vetores indexados pelo tipo */

/* Em que passada de desenho cada tipo entra (ver desenhaOpacos):
   opacos primeiro, depois o recorte (folhas, com vazados) e por último
   os semitransparentes (vidro e água) */
#define PASSADA_OPACA       0
#define PASSADA_RECORTE     1
#define PASSADA_TRANSLUCIDA 2

/* ------------------------------------------------------------------ */
/* Tamanho do mundo e dos pedaços (semana 12)                         */
/* O mundo não tem borda: é dividido em pedaços (chunks) de           */
/* LADO_PEDACO x LADO_PEDACO colunas e altura total ALTURA_MUNDO.     */
/* Só os pedaços a até RAIO_PEDACOS do pedaço do personagem existem   */
/* na memória: (2 * RAIO_PEDACOS + 1)^2 deles.                        */
/* ------------------------------------------------------------------ */

#define LADO_PEDACO   16  /* colunas de cada pedaço, em x e em z */
#define ALTURA_MUNDO  32  /* andares em y, de 0 a 31 */
#ifndef RAIO_PEDACOS
#define RAIO_PEDACOS   2  /* pedaços gerados em volta do jogador: 5 x 5 */
#endif
#define MAX_PEDACOS   ((2 * RAIO_PEDACOS + 1) * (2 * RAIO_PEDACOS + 1))

/* ------------------------------------------------------------------ */
/* Terreno por ruído (semana 12). Efeito ao aumentar cada um:         */
/*                                                                    */
/*   FREQUENCIA    colinas mais estreitas e próximas                  */
/*   AMPLITUDE     diferença maior entre vales e picos                */
/*   OITAVAS       mais detalhe fino, mais cálculo por coluna         */
/*   PERSISTENCIA  detalhes mais fortes em relação à forma geral      */
/*   NIVEL_AGUA    mais área coberta por água                         */
/* ------------------------------------------------------------------ */

#define SEMENTE_PADRAO  35u   /* início em terra firme, com lago e picos à vista */
#define ALTURA_BASE     10
#define AMPLITUDE       16.0f
#ifndef FREQUENCIA
#define FREQUENCIA      0.03f /* -DFREQUENCIA=0.06 deixa as colinas mais juntas */
#endif
#ifndef OITAVAS
#define OITAVAS         4     /* -DOITAVAS=1 mostra uma camada só */
#endif
#define PERSISTENCIA    0.5f  /* razão entre amplitudes */
#define LACUNARIDADE    2.0f  /* razão entre frequências */
#define NIVEL_AGUA      7     /* nível do mar: abaixo disso, água */
#define FAIXA_AREIA     1     /* colunas até NIVEL_AGUA + isto viram areia */
#define NIVEL_NEVE      16    /* colunas a partir desta altura têm neve
                                 no topo em vez de grama */
#define ALTURA_NUVEM    28    /* altura (y) das nuvens, acima da neve */
#define PROB_ARVORE     0.015f
#define PROB_FLOR       0.01f   /* a muda de folhas (PLANTA) */
#define PROB_CAPIM      0.06f
#define PROB_FLOR_AMARELA 0.015f
#define PROB_ARBUSTO    0.015f  /* arbusto seco, no deserto */
#define RAIO_CLAREIRA   7     /* sem árvores nem flores perto do início */

/* canais do espalhamento: usos independentes do mesmo hash */
#define CANAL_TERRENO   0u
#define CANAL_VEGETACAO 1u
#define CANAL_BIOMA     2u    /* campo ou deserto */
#define CANAL_RUINA     3u    /* onde fica a ruína de cada região */
#define CANAL_PAREDE    4u    /* altura e material de cada pedaço de parede */
#define CANAL_CACTO     5u    /* altura de cada cacto */
#define CANAL_LAGO      6u    /* onde fica o lago de lava de cada região */

/* ------------------------------------------------------------------ */
/* Biomas. Um segundo ruído, bem mais esticado que o do relevo, diz   */
/* em que bioma cada coluna está. Efeito ao aumentar cada um:         */
/*                                                                    */
/*   FREQUENCIA_BIOMA  desertos menores e mais frequentes             */
/*   LIMIAR_DESERTO    menos deserto (só os valores mais altos)       */
/* ------------------------------------------------------------------ */

#define BIOMA_CAMPO       0
#define BIOMA_DESERTO     1
#define FREQUENCIA_BIOMA  0.008f  /* uma célula do ruído: ~125 blocos */
#define LIMIAR_DESERTO    0.60f   /* cerca de 1/3 do mundo é deserto */
#define DESLOCA_BIOMA_X   60      /* na semente 35, o deserto começa a ~18
                                     blocos a oeste do início */
#define PROB_CACTO        0.012f
#define LADO_REGIAO_RUINA 64      /* no máximo uma ruína por região de 64 x 64 */
#define PROB_RUINA        0.45f   /* chance de a região ter a ruína */
#define RAIO_RUINA        2       /* ruína de 5 x 5 (cabe em MARGEM_COPA) */
#define LADO_REGIAO_LAGO  56      /* no máximo um lago de lava por região */
#define PROB_LAGO         0.50f   /* chance de a região ter o lago */

/* ------------------------------------------------------------------ */
/* Atlas de texturas                                                  */
/* Uma única imagem com a aparência de todas as faces, dividida em    */
/* CELULAS_POR_LADO x CELULAS_POR_LADO células de mesmo tamanho. Cada */
/* CEL_ é o índice de uma célula, contado da esquerda para a direita  */
/* e de cima para baixo.                                              */
/* ------------------------------------------------------------------ */

#define ARQUIVO_ATLAS    "atlas.ppm"
#define CELULAS_POR_LADO 8      /* N: o atlas tem N x N células */
#define TAMANHO_CELULA   16     /* pixels de lado de cada célula */

#define CEL_GRAMA_TOPO  0
#define CEL_GRAMA_LADO  1       /* terra com faixa de grama no alto */
#define CEL_TERRA       2
#define CEL_PEDRA       3
#define CEL_ANEIS       4       /* topo e base do tronco */
#define CEL_CASCA       5       /* laterais do tronco */
#define CEL_FOLHA       6       /* com vazados em magenta (cor-chave) */
#define CEL_VIDRO       7
#define CEL_AGUA        8
#define CEL_AREIA       9
#define CEL_NEVE        10
#define CEL_ARENITO_TOPO 11
#define CEL_ARENITO_LADO 12
#define CEL_CACTO_TOPO  13
#define CEL_CACTO_LADO  14
#define CEL_TABUAS      15
#define CEL_TIJOLO      16
#define CEL_ARGILA      17
#define CEL_LANTERNA    18
#define CEL_LAVA        19
#define CEL_CAPIM       20
#define CEL_FLOR_AMARELA 21
#define CEL_ARBUSTO_SECO 22     /* da 23 à 63: livres */
#define SEM_TEXTURA     (-1)    /* nuvem e personagem: cor sólida */
/* As 6 faces de um bloco, uma por bit, para dizer quais desenhar:
   FACE_TOPO | FACE_BASE são só o topo e a base */
#define FACE_FRENTE   1         /* z = 1 */
#define FACE_TRAS     2         /* z = 0 */
#define FACE_DIREITA  4         /* x = 1 */
#define FACE_ESQUERDA 8         /* x = 0 */
#define FACE_TOPO     16        /* y = 1 */
#define FACE_BASE     32        /* y = 0 */
#define TODAS_FACES   63

/* opacidade (alfa, de 0 a 255) dada às células semitransparentes no
   carregamento: o PPM não tem canal alfa */
#define ALFA_VIDRO 102          /* 0,4 */
#define ALFA_AGUA  153          /* 0,6 */

/* ------------------------------------------------------------------ */
/* Personagem                                                         */
/* Para a colisão, o personagem é uma caixa de LARGURA_JOGADOR x      */
/* ALTURA_JOGADOR x LARGURA_JOGADOR, centrada em x e z e apoiada nos  */
/* pés. Os olhos ficam ALTURA_OLHOS acima dos pés.                    */
/* ------------------------------------------------------------------ */

#define LARGURA_JOGADOR 0.6f    /* lado da caixa em x e z */
#define ALTURA_JOGADOR  1.8f    /* dos pés ao topo da cabeça */
#define ALTURA_OLHOS    1.6f    /* dos pés aos olhos */

#define VELOCIDADE       5.0f   /* blocos por segundo */
#define VELOCIDADE_GIRO  90.0f  /* graus por segundo (setas) */
#define DT_MAXIMO        0.1f   /* maior tempo de quadro aceito, em s */
#define FATOR_CORRIDA    2.0f   /* segurando R, a velocidade dobra */
#define PASSO_MAXIMO     0.5f   /* maior deslocamento testado de uma vez */

#define SENSIBILIDADE 0.1f      /* graus de giro por pixel de mouse */
#define LIMITE_PITCH  89.0f     /* inclinação máxima, para cima e para baixo */

/* ------------------------------------------------------------------ */
/* Câmera                                                             */
/* ------------------------------------------------------------------ */

#define PRIMEIRA_PESSOA 0
#define TERCEIRA_PESSOA 1

#define DISTANCIA_CAMERA 4.0f   /* recuo da câmera em terceira pessoa */
#define ELEVACAO_CAMERA  1.5f   /* altura da câmera acima da cabeça */
#define LADO_CAMERA      0.4f   /* caixa da câmera na colisão: cobre o plano próximo */
#define RECUO_MINIMO     0.02f  /* fração do recuo que sobra encostado na parede */
#define RECUO_SEM_CORPO  0.25f  /* abaixo disto o personagem taparia a tela */

/* ------------------------------------------------------------------ */
/* Boneco (desenho do personagem em terceira pessoa)                  */
/* Medidas em blocos, no estilo do Minecraft: pernas, tronco e cabeça */
/* empilhados até ALTURA_JOGADOR, braços dos lados do tronco. Tudo    */
/* cabe num círculo de raio 0.3 em volta do eixo vertical, para o     */
/* boneco girado não sair da caixa de colisão (ver desenhaJogador).   */
/* ------------------------------------------------------------------ */

#define COMPRIMENTO_MEMBRO 0.7f /* braços e pernas */
#define PROFUNDIDADE_CORPO 0.2f /* espessura (z) de tronco e membros */
#define LARGURA_PERNA      0.15f
#define LARGURA_TRONCO     0.3f
#define LARGURA_BRACO      0.1f
#define LADO_CABECA        0.38f
#define BALANCO_MAXIMO     30.0f    /* graus de balanço de braços e pernas */
#define FASE_POR_BLOCO     3.9f     /* radianos de balanço por bloco andado */
#define VELOCIDADE_AMPLITUDE 6.0f   /* quão rápido o balanço começa e para */

#define FOV_MIN 20.0f
#define FOV_MAX 90.0f

/* ------------------------------------------------------------------ */
/* Semana 9: seleção, edição, física, itens, inimigos e dia e noite   */
/* ------------------------------------------------------------------ */

/* seleção e edição de blocos */
#define ALCANCE        5.0f     /* até onde a mira alcança, em blocos */
#define FOLGA_CONTORNO 0.003f   /* o contorno é maior que o bloco por isso,
                                   para as linhas não brigarem com as faces
                                   no buffer de profundidade (semana 4) */
#define CONSOME_ITENS  0        /* 1: colocar gasta um item do tipo (precisa
                                   tê-lo recolhido); 0: blocos ilimitados */

/* início do personagem (também usado ao reaparecer). A altura não é
   constante: depende do terreno gerado pela semente (posicaoInicial). */
#define INICIO_X 8.5f
#define INICIO_Z 10.5f

/* física: blocos e segundos */
#define GRAVIDADE        20.0f  /* aceleração para baixo, blocos/s^2 */
#define VELOCIDADE_PULO   7.0f  /* altura do pulo = v^2 / 2g = 1,22 bloco */
#define VELOCIDADE_QUEDA_MAXIMA 30.0f   /* limite da queda, blocos/s */
#define VIDA_JOGADOR     20
#define DANO_CONTATO      2     /* vida perdida a cada contato com um inimigo */
#define INVULNERAVEL_TEMPO 1.0f /* s sem perder vida depois de um contato */

#define ALTURA_SEM_DANO  3.0f   /* queda, em blocos, que ainda não machuca */
#define DURACAO_CLARAO   0.35f  /* s de tela avermelhada depois de um dano */

/* itens soltos */
#define MAX_ITENS     128
#define LADO_ITEM     0.25f     /* o item é um cubo pequeno */
#define RAIO_COLETA   1.5f      /* distância para recolher, em blocos */
#define ATRASO_COLETA 0.5f      /* s antes de poder recolher o item solto */
#define DURACAO_ITEM  300.0f    /* s até o item abandonado sumir */

/* inimigos */
#define MAX_INIMIGOS       10
#define LARGURA_INIMIGO    0.6f     /* a caixa é igual à do personagem */
#define ALTURA_INIMIGO     1.8f
#define VELOCIDADE_INIMIGO 2.5f     /* blocos por segundo */
#define PARADA_INIMIGO     0.55f    /* distância mínima até o jogador */
#define VIDA_INIMIGO       6
#define DANO_ATAQUE        2        /* vida tirada por golpe do jogador */
#define RECUO_HORIZONTAL   7.0f     /* velocidade do empurrão, blocos/s */
#define RECUO_VERTICAL     4.5f
#define DANO_ESPADA        5        /* o mesmo, com a espada na mão */
#define RECUO_ESPADA       1.6f     /* a espada empurra isto vezes mais */
#define INTERVALO_SPAWN    1.8f     /* s entre tentativas de surgir */
#define DISTANCIA_SPAWN    6.0f     /* surgem a pelo menos isto do jogador */
#define DISTANCIA_SUMIR    28.0f    /* mais longe que isto, somem. Menor que a
                                       distância até a borda do mundo gerado
                                       (RAIO_PEDACOS x LADO_PEDACO = 32) */
#define DESAPARECEM_DE_DIA 1        /* 1: somem ao amanhecer, sem deixar item */

/* desafio: sobreviver às noites e abater inimigos até o último amanhecer */
#define NOITES_DESAFIO     2
#define ABATES_DESAFIO     15
#define SOL_DO_INICIO      60.0f    /* graus: a partida começa de manhã */

/* tipos de inimigo */
#define INIMIGO_ZUMBI      0
#define INIMIGO_ESQUELETO  1
#define INIMIGO_CREEPER    2

/* esqueleto e flechas */
#define DISTANCIA_MIN_ARCO 8.0f     /* mais perto que isto, recua */
#define DISTANCIA_MAX_ARCO 12.0f    /* mais longe que isto, se aproxima */
#define ALCANCE_ARCO       16.0f
#define TEMPO_PUXAR        1.0f     /* s puxando a corda */
#define INTERVALO_TIRO     0.8f     /* s de descanso depois do tiro */
#define MAX_FLECHAS        32
#define VELOCIDADE_FLECHA  18.0f    /* na horizontal, blocos/s */
#define GRAVIDADE_FLECHA   10.0f
#define DANO_FLECHA        3
#define TEMPO_FLECHA_PRESA 4.0f     /* s cravada num bloco antes de sumir */

/* creeper */
#define DISTANCIA_ACENDE   3.0f     /* acende o pavio a esta distância */
#define DISTANCIA_APAGA    5.5f     /* e desiste além desta */
#define TEMPO_PAVIO        1.5f
#define RAIO_CRATERA       3        /* blocos quebrados em volta */
#define RAIO_EXPLOSAO      6.5f     /* até onde fere e empurra */
#define DANO_EXPLOSAO      20       /* no centro; cai até 0 na borda */
#define EMPURRAO_EXPLOSAO  16.0f    /* blocos/s, idem */

/* ferramentas na mão (tecla C) */
#define FERRAMENTA_MAO      0
#define FERRAMENTA_PICARETA 1
#define FERRAMENTA_ESPADA   2
#define NUM_FERRAMENTAS     3
#define FATOR_PICARETA     3.0f     /* pedra, arenito e tijolo: 3x mais rápido */
#define DURACAO_GOLPE      0.28f    /* s da animação do braço */

/* causas de dano do jogador (danoJogador), para a tela de morte */
#define CAUSA_INIMIGO  0
#define CAUSA_QUEDA    1
#define CAUSA_FLECHA   2
#define CAUSA_EXPLOSAO 3
#define CAUSA_LAVA     4



/* ================================================================== */
/* Declarações antecipadas                                            */
/* Funções e variáveis usadas antes do ponto do arquivo em que        */
/* são definidas. Servem também de índice do que cada parte faz.      */
/* ================================================================== */

/*
 * Texturas e transparência: o atlas, a célula de cada face, as faces
 * ocultas, a casinha de vidro e o desenho em três passadas. Tudo
 * definido na seção TEXTURAS E TRANSPARÊNCIA.
 */
/* 1. atlas: leitura do arquivo e envio à placa de vídeo */
extern GLuint atlas;                /* objeto de textura do atlas */
unsigned char *lerPPM(const char *nome, int *l, int *a);
unsigned char *converteRGBA(const unsigned char *rgb, int l, int a);
void carregaAtlas(void);
void carregaTexturasUI(void);

/* 2. célula do atlas de cada face */
int  celulaDaFace(int tipo, int face);
void coordenadasDaCelula(int celula, float *s0, float *t0, float *lado);

/* 3. passada de cada tipo e faces que um vizinho esconde */
int  passadaDoBloco(int tipo);
int  blocoOpaco(int tipo);
int  faceVisivel(int tipo, int vizinho);
int  facesVisiveis(int x, int y, int z);    /* soma de bits FACE_ */

/* 4. casinha de vidro */
void casinhaEm(int x, int z);

/* 5. desenho da cena, em três passadas (ver desenhaOpacos) */
typedef struct {
    int x, y, z;                    /* posição do bloco na matriz */
    float distancia;                /* ao olho, ao quadrado */
} BlocoTransparente;
#define MAX_TRANSPARENTES (MAX_PEDACOS * LADO_PEDACO * ALTURA_MUNDO * LADO_PEDACO)

void desenhaOpacos(void);           /* passadas 1 (opacos) e 2 (recorte) */
int  listaTransparentes(float olhoX, float olhoY, float olhoZ,
                        BlocoTransparente *lista);
void desenhaTransparentes(void);    /* passada 3 (vidro e água) */

/* 6. posição do olho da câmera */
void posicaoDoOlho(float *x, float *y, float *z);
float recuoDaCamera(void);          /* 1: recuo inteiro; menor com parede atrás */
void alvoDaCamera(float *x, float *y, float *z);    /* para onde a terceira pessoa olha */

/*
 * O cenário: a geração procedural (semente, ruído e oitavas), os
 * pedaços do mundo, cada um com a sua matriz 3D, e o desenho dos blocos.
 */
/* Um pedaço do mundo (semana 12): LADO_PEDACO x LADO_PEDACO colunas.
   A coluna x do mundo vai de px * LADO_PEDACO a px * LADO_PEDACO + 15. */
typedef struct {
    int ativo;                  /* 1 se esta entrada da tabela está em uso */
    int px, pz;                 /* índice do pedaço */
    unsigned char blocos[LADO_PEDACO][ALTURA_MUNDO][LADO_PEDACO];  /* [x][y][z] locais */
    GLuint listas;              /* 3 display lists: opacos, recorte e a  */
    int sujo;                   /* superfície da água; sujo = regravar   */
} Pedaco;

/* Display lists por pedaço. O desenho de um pedaço só muda quando ele
   (ou um vizinho) é gerado ou editado, então é gravado uma vez numa
   lista e repetido com glCallList, em vez de refazer milhares de
   glBegin/glEnd por quadro. -DUSA_LISTAS=0 volta ao desenho direto,
   bloco a bloco (para comparar o FPS na semana de desempenho). */
#ifndef USA_LISTAS
#define USA_LISTAS 1
#endif
void sujaPedacoEVizinhos(int px, int pz);   /* regravar na próxima vez */
void sujaTodosOsPedacos(void);
extern Pedaco pedacos[MAX_PEDACOS]; /* a tabela dos pedaços ativos (ver MUNDO) */
extern unsigned int semente;        /* semente do mundo (lida de argv em main) */

/* Barra de itens da Semana 10. Os nove tipos são os blocos que o botão
   direito coloca; o número de cada espaço é quantos itens daquele tipo
   foram recolhidos (contagem[], da semana 9). */
#define NUM_ITENS 9
extern const int tiposItens[NUM_ITENS];
extern int itemSelecionado;

/* desenho de um bloco */
void corDaFace(int tipo, float brilho, float tom);
void desenhaBloco(int tipo, float tom, int faces);  /* cubo de lado 1 na origem */
static void estadoDoBloco(int tipo);                /* material e textura */
static void facesDoBloco(int tipo, float tom, int faces,
                         float ox, float oy, float oz);  /* só vértices */
void blocoEm(int tipo, int x, int y, int z);

/* Iluminação fixa (OpenGL 1.0) e demonstração isolada do Bloco 3. */
void inicializaIluminacao(void);
void atualizaComponentesLuz(void);
void defineLuzDoCenario(void);
void aplicaMaterial(int tipo);
void desenhaDemonstracao(void);
extern int modoDemonstracao, modoComponentesLuz, modoSombreamento;
extern float anguloDemonstracao;

/* Recursos acrescentados: texturas procedurais e shaders de agua/fogo. */
static GLuint texturasBlocos[NUM_TIPOS] = {0};
static int usaTexturasProcedurais = 0;  /* tecla X; 0: atlas */
extern float brilhoDoCeu;
static GLuint programaAgua = 0, programaFogo = 0, programaLava = 0;
static GLint tempoAguaLoc = -1, tempoFogoLoc = -1, luzAguaLoc = -1, tempoLavaLoc = -1;
/* Vento nas folhas e plantas (tecla B): um shader de vértice que balança
   os vértices conforme o peso gravado na coordenada de textura 1 de
   cada vértice (0: parado; ver PESO_VENTO_FOLHA e desenhaPlanta) */
static GLuint programaVento = 0;
static GLint ventoTempoLoc = -1, ventoMundoLoc = -1, ventoLigadaLoc = -1,
             ventoIluminacaoLoc = -1, ventoNeblinaLoc = -1, ventoAtlasLoc = -1;
static int ventoNasPlantas = 1;         /* tecla B */
/* Efeito de tela com o olho dentro da água ou da lava (posProcessamento):
   a imagem da cena é copiada para texturaTela e redesenhada, ondulada e
   tingida, pelo programaTela */
static GLuint programaTela = 0, texturaTela = 0;
static int larguraTexturaTela = 0, alturaTexturaTela = 0;
static GLint telaTempoLoc = -1, telaTamanhoLoc = -1, telaCorLoc = -1,
             telaMisturaLoc = -1, telaOndaLoc = -1, telaImagemLoc = -1;
#define PESO_VENTO_FOLHA 0.4f           /* as folhas balançam menos que as plantas */
static void ligaVento(void);
static void desligaVento(void);
static int shadersDisponiveis = 0;
static int emissaoDemo = 0;
static int texturaDoBloco(int tipo);
static void inicializaTexturas(void);
static void inicializaShaders(void);
static void desenhaAgua(void);
static void desenhaFogo(void);

/* Semana 11: áudio e partículas (ver ÁUDIO E PARTÍCULAS) */
#define S11_CAPACIDADE 768          /* partículas vivas ao mesmo tempo */
int  s11_init(void);
void s11_shutdown(void);
void s11_audio_pause(void);
void s11_update(float dt, float x, float y, float z,
                float cx, float cy, float cz,
                float dx, float dy, float dz, int blocoPes,
                int noChao, float noiteMix, float gravidade,
                float fx, float fy, float fz,
                float ax, float ay, float az);
void s11_draw_opacas(void);
int  s11_posicao_transparente(int i, float *x, float *y, float *z);
void s11_draw_transparente(int i);
void s11_break(int tipo, float x, float y, float z);
void s11_place(int tipo, float x, float y, float z);
void s11_jump(float x, float y, float z);
void s11_collect(float x, float y, float z);
void s11_hit(float x, float y, float z);
void s11_dano_jogador(int fatal);
void s11_splash(float x, float y, float z);
void s11_land(float x, float y, float z, int blocoPes);
void s11_limpa(void);               /* apaga as partículas (nova partida) */
/* billboard: geometria dos itens da semana 8, também usada pelas partículas */
void desenhaBillboard(float meiaLargura, float base, float topo,
                      int texturizado, float s0, float t0, float lado);

/* geração procedural (semana 12) */
static float suave(float t);        /* 3t^2 - 2t^3, definida em CÂMERA */
float espalha(int x, int z, unsigned int canal);
float ruidoValor(float x, float z);
float ruidoValorCanal(float x, float z, unsigned int canal);
float ruidoOitavas(float x, float z);
int   alturaDoTerreno(int x, int z);
int   biomaEm(int x, int z);        /* BIOMA_CAMPO ou BIOMA_DESERTO */
int   vegetacaoEm(int x, int z);
void  ruinaEm(int x, int z);        /* ruína centrada em (x, z) */

/* pedaços e acesso à matriz, sempre em coordenadas de MUNDO */
int  pedacoDe(int c);               /* índice do pedaço da coluna c */
int  localDe(int c);                /* posição de c dentro do pedaço, 0..15 */
Pedaco *pedacoEm(int px, int pz);   /* NULL se não está gerado */
int  dentroDoMundo(int x, int y, int z);
void colocaBloco(int tipo, int x, int y, int z);
int  blocoNoMundo(int x, int y, int z);

/* construção de cada pedaço e do mundo em volta do personagem */
void colunaEm(int x, int z);
void arvoreEm(int x, int z);
void nuvemEm(int x, int z, int largura, int fundo);
void geraPedaco(Pedaco *p, int px, int pz);
void atualizaPedacos(void);
void iniciaMundo(void);
void registraAlteracao(int x, int y, int z, int tipo);
int  topoDaColuna(int x, int z);    /* y do bloco mais alto, ou -1 */
void posicaoInicial(void);          /* põe o personagem no início, no chão */
void saltoDemonstracao(void);       /* tecla K: 4 pedaços à frente */

/*
 * A posição do personagem e a colisão dele com o mundo.
 */
/* posição do personagem; jogadorY é a altura dos PÉS (ver COLISÃO) */
extern float jogadorX, jogadorY, jogadorZ;

extern float velocidadeY;           /* velocidade vertical, blocos/s */
extern int   jogadorNoChao;         /* 1 se está apoiado em um bloco */
extern float picoDaQueda;           /* maior altura dos pés desde o último apoio */

/* resultado de moveCaixa: eixos em que o movimento foi barrado */
#define BLOQ_X     1
#define BLOQ_Z     2
#define BLOQ_BAIXO 4                /* desceu e achou chão */
#define BLOQ_CIMA  8                /* subiu e bateu a cabeça */

int  blocoSolido(int x, int y, int z);
int  caixaLivre(float x, float y, float z, float largura, float altura);
int  posicaoLivre(float x, float y, float z);
int  moveCaixa(float *x, float *y, float *z, float largura, float altura,
               float dx, float dy, float dz);
void moveJogador(float dx, float dy, float dz);

/*
 * Orientação do olhar, lente (projeção), posição da câmera em primeira
 * e terceira pessoa e desenho do personagem.
 */
extern float yaw, pitch;            /* orientação do olhar, em graus */
extern int   modoCamera;            /* PRIMEIRA_PESSOA ou TERCEIRA_PESSOA */

extern int   larguraJanela, alturaJanela;
extern int   projecaoOrtogonal;     /* 0 perspectiva, 1 ortográfica */
extern float campoDeVisao;          /* graus */

void aplicaProjecao(void);
void redimensiona(int largura, int altura);
void direcaoDoOlhar(float *dx, float *dy, float *dz);
void desenhaJogador(void);
void posicionaCamera(void);

/*
 * Semana 9. Seleção do bloco sob a mira: percurso em grade, contorno e
 * a edição do mundo (quebrar e colocar).
 */
typedef struct {
    int   acertou;                  /* 1 se há bloco dentro do alcance */
    int   x, y, z;                  /* célula sólida atingida (quebrar) */
    int   ax, ay, az;               /* célula vazia anterior (colocar) */
    float distancia;                /* do início do raio até a célula, em blocos */
} Alvo;

extern Alvo alvo;                   /* resultado do quadro corrente */
extern int  inimigoMirado;          /* índice do inimigo sob a mira, ou -1 */

int  blocoSelecionavel(int tipo);
int  percursoEmGrade(float ox, float oy, float oz, float dx, float dy, float dz,
                     float inicio, float fim, Alvo *resultado);
void raioDaMira(float *ox, float *oy, float *oz, float *dx, float *dy, float *dz,
                float *inicio, float *fim);
void atualizaMira(void);
void desenhaContorno(void);
void quebraBloco(void);
void colocaBlocoMirado(void);
void cliqueEdicao(int botao);

/*
 * Semana 9. Itens soltos e a contagem recolhida de cada tipo.
 */
typedef struct {
    float x, y, z;                  /* y é a base do cubo */
    float vy;                       /* velocidade vertical */
    float idade;                    /* s desde que apareceu */
    int   tipo;
} Item;

extern Item itens[MAX_ITENS];
extern int  numItens;
extern int  contagem[NUM_TIPOS];    /* itens recolhidos, por tipo */

void criaItem(int tipo, float x, float y, float z);
void atualizaItens(float dt);
void desenhaItens(void);

/*
 * Semana 9. Inimigos: estrutura, atualização, desenho e combate.
 */
typedef struct {
    float x, y, z;                  /* pés, centro da caixa */
    float vy;                       /* velocidade vertical */
    float kx, kz;                   /* velocidade do recuo, decai sozinha */
    float yaw;                      /* orientação, como a da câmera */
    float fase, amplitude;          /* animação das pernas */
    float ferido;                   /* s restantes de vermelho */
    int   vida;
    int   tipo;                     /* INIMIGO_ZUMBI, ... */
    float puxada;                   /* esqueleto: corda do arco, de 0 a 1 */
    float recarga;                  /* esqueleto: s até puxar de novo */
    float pavio;                    /* creeper: s de pavio aceso */
} Inimigo;

extern Inimigo inimigos[MAX_INIMIGOS];
extern int     numInimigos;
extern int     vidaJogador;
extern float   invulnerabilidade;   /* s restantes sem levar dano */

int  raioContraCaixa(float ox, float oy, float oz, float dx, float dy, float dz,
                     const float minimo[3], const float maximo[3], float *entrada);
int  criaInimigo(int tipo, float x, float y, float z);
void atualizaInimigo(Inimigo *e, float dt);
void atualizaInimigos(float dt);
void desenhaInimigo(const Inimigo *e);
void atacaInimigo(int i);
void reapareceJogador(void);

/*
 * Dia e noite: o relógio é o ângulo do sol (semana 8).
 */
extern float anguloSol;             /* graus: 0 nasce, 90 meio-dia, 270 meia-noite */
int  ehNoite(void);

/*
 * Teclado, mouse e roda, e a atualização do movimento a cada quadro.
 * As funções de callback são registradas na GLUT por main().
 */
extern int ultimoTempo;             /* tempo da atualização anterior, em ms */

/* animação de caminhada, atualizada em atualiza() e usada pelo desenho
   do personagem */
extern float faseCaminhada;         /* radianos; avança com a distância */
extern float amplitudeCaminhada;    /* 0 parado, 1 andando */

/* teclado */
void teclado(unsigned char tecla, int x, int y);
void tecladoSolto(unsigned char tecla, int x, int y);
void especial(int tecla, int x, int y);
void especialSolto(int tecla, int x, int y);

/* mouse */
void movimentoMouse(int x, int y);
void capturaCursor(void);
void liberaCursor(void);
void alternaCaptura(void);
void cliqueMouse(int botao, int estado, int x, int y);
void entradaJanela(int estado);
void soltaEntradas(void);           /* esquece teclas e botões segurados */
void mudaZoom(int direcao);
void rodaMouse(int roda, int direcao, int x, int y);

/* atualização */
void atualiza(void);

/* Interface e estados do jogo. */
typedef enum {
    ESTADO_MENU_PRINCIPAL,
    ESTADO_JOGANDO,
    ESTADO_PAUSADO,
    ESTADO_INSTRUCOES,
    ESTADO_MORTO,                   /* tela "Você morreu" */
    ESTADO_VITORIA,                 /* desafio cumprido */
    ESTADO_DERROTA                  /* prazo esgotado */
} EstadoJogo;

extern EstadoJogo estadoJogo;
extern int botaoSelecionado;

void iniciaInterface(void);
void terminaInterface(void);
void abreMenu(void);
void fechaMenu(void);
void alternaMenu(void);
void desenhaInterface(void);
void movimentoInterface(int x, int y);
static int numeroBotoesTela(void);
static void acionaBotaoTela(int indice);
static int pontoNoBotao(int x, int y, int indice);

/*
 * Deserto, lava e luz: blocos que emitem luz, o bioma, as plantas, a
 * lava e os efeitos de shader. Definidos na seção DESERTO, LAVA E LUZ
 * (e o fundo do menu em TEXTURAS E TRANSPARÊNCIA).
 */
void atualizaAmbiente(float dt);    /* a cada quadro de jogo, em atualiza() */
void desenhaAmbiente(void);         /* depois do céu, antes dos opacos */
void posProcessamento(void);        /* depois da cena 3D, antes da mão e da interface */
void alternaVento(void);            /* tecla B */
void desenhaFundoMenuPrincipal(void);   /* atrás do escurecimento do menu principal */
void desenhaLanterna(float x, float y, float z);    /* modelo da lanterna */
int  emiteLuz(int tipo);            /* 1: lanterna e lava */
int  ehPlanta(int tipo);            /* 1: planta em planos cruzados */
int  celulaDaPlanta(int tipo);      /* célula do atlas de cada planta */
extern int fontesDeLuzSujas;        /* 1: refazer a lista das fontes de luz */
void s11_brasa(float x, float y, float z);  /* brasa que sobe da lanterna */
void s11_vento(float alvo, float dt);        /* volume do vento do deserto */
void s11_lava_som(float x, float y, float z);   /* fonte do borbulhar; NAN: longe */
void s11_lava(float x, float y, float z);   /* faísca ou bolha da lava */
void s11_deserto_pausa(void);               /* silencia vento e lava fora do jogo */
void s11_deserto_fim(void);                 /* libera os sons do vento e da lava */
extern float fatorMovimento;        /* 1 normal; menor dentro da lava */
extern float escurecimentoMenuPrincipal;  /* opacidade do escurecimento ali */

/*
 * Combate e objetivo: dano, morte, ferramentas, inimigos novos e o
 * desafio. Definidos na seção COMBATE E OBJETIVO.
 */
void danoJogador(int quantidade, int causa);    /* causa: CAUSA_ */
void danoDeQueda(float altura);     /* blocos caídos até tocar o chão */
void recomecaPartida(void);         /* vida cheia, no início do mundo */
extern int   causaDaMorte;          /* a CAUSA_ do último dano */
extern float clarao;                /* s restantes de tela avermelhada */
extern int   noitesVencidas, abates;
extern float tempoDesafio;          /* s de jogo desde o início da partida */
static float comportaEsqueleto(Inimigo *e, float distancia, float dt);
static void  desenhaEsqueleto(const Inimigo *e);
static float comportaCreeper(Inimigo *e, float distancia, float dt);
static void  desenhaCreeper(const Inimigo *e);
static void  explode(float x, float y, float z);
void s11_explosao(float x, float y, float z);
void desenhaFlechas(void);
void s11_rastro(float x, float y, float z);     /* atrás da flecha */
extern int   ferramenta;            /* FERRAMENTA_ na mão */
extern int   quebrando;             /* 1 com o botão esquerdo segurado */
extern float progressoQuebra;       /* 0 a 1, do bloco sendo quebrado */
void iniciaGolpe(void);
float anguloGolpe(void);            /* graus que o braço avança na animação */
static void desenhaFerramenta(void);    /* em pé, com o cabo na origem */
void s11_efeito(const char *arquivo);       /* um som curto de sons/ */
void atualizaCombate(float dt);     /* a cada quadro de jogo, em atualiza() */
void desenhaMao(void);              /* ferramenta na mão, em primeira pessoa */
void desenhaHudCombate(void);       /* por cima do jogo, em desenhaInterface() */
void desenhaTelaFinal(void);        /* telas de morte, vitória e derrota */
void tecladoTelaFinal(unsigned char tecla); /* teclas nessas telas */
void alternaFerramenta(void);       /* tecla C */
int  relogioLivre(void);            /* 0: N e T desligadas */

/*
 * Mira no centro da tela e informações provisórias no título da janela
 * (a interface completa fica para a semana 10).
 */
extern int tituloSujo;              /* 1: refazer o título no próximo quadro */

void desenhaMira(void);
void atualizaTitulo(int fps);
const char *nomeDoTipo(int tipo);


/* ================================================================== */
/* TEXTURAS E TRANSPARÊNCIA                                           */
/*                                                                    */
/* Tudo o que entrou com a aula de texturas e transparência, reunido  */
/* num lugar só, na ordem em que acontece:                            */
/*   1. atlas: leitura do PPM, canal alfa, envio à placa e filtro     */
/*   2. célula do atlas de cada face e suas coordenadas (s, t)        */
/*   3. passada de cada tipo de bloco e faces que um vizinho esconde  */
/*   4. casinha de vidro                                              */
/*   5. desenho da cena em três passadas                              */
/*   6. posição do olho, para ordenar os semitransparentes            */
/* desenhaBloco(), na seção MUNDO, usa as funções daqui para pôr a    */
/* textura em cada face.                                              */
/* ================================================================== */


/* ------------------------------------------------------------------ */
/* Leitura do atlas: PPM binário                                      */
/* Nenhuma das bibliotecas da disciplina lê arquivos de imagem. O PPM */
/* resolve com poucas linhas: um cabeçalho em texto seguido dos bytes */
/* de cor, R, G, B de cada pixel, linha por linha, de cima para baixo:*/
/*                                                                    */
/*   P6                                                               */
/*   128 128        largura e altura                                  */
/*   255            valor máximo de cada componente                   */
/*   RGB RGB RGB ...                                                  */
/*                                                                    */
/* O leitor assume um cabeçalho sem linhas de comentário (#), como o  */
/* do atlas.ppm. Devolve NULL se o arquivo não abrir ou               */
/* não for um P6 completo, com no máximo 4096 pixels de lado.        */
/* ------------------------------------------------------------------ */

unsigned char *lerPPM(const char *nome, int *l, int *a)
{
    FILE *f = fopen(nome, "rb");
    int max;

    if (f == NULL) return NULL;
    /* o teto nas medidas impede que a conta do malloc estoure com um
       cabeçalho absurdo; o atlas tem 128 x 128 */
    if (fscanf(f, "P6 %d %d %d", l, a, &max) != 3 || max != 255 ||
        *l <= 0 || *a <= 0 || *l > 4096 || *a > 4096) {
        fclose(f);
        return NULL;
    }
    fgetc(f);                               /* o espaço após o cabeçalho */

    unsigned char *rgb = malloc(3 * *l * *a);
    if (rgb != NULL && fread(rgb, 3, *l * *a, f) != (size_t)(*l * *a)) {
        free(rgb);                          /* arquivo cortado */
        rgb = NULL;
    }
    fclose(f);
    return rgb;
}

/* ------------------------------------------------------------------ */
/* RGB para RGBA: o canal alfa (a quarta componente da cor, presente  */
/* desde a semana 1) diz a opacidade de cada texel. O PPM não tem     */
/* alfa, então ele é decidido aqui:                                   */
/*   magenta (255, 0, 255)  alfa 0: a cor-chave, os vazados da folha  */
/*   células de vidro/água  alfa parcial (ALFA_VIDRO, ALFA_AGUA)      */
/*   o resto                alfa 255, opaco                           */
/* O texel transparente também recebe o verde da folha no lugar do    */
/* magenta: com GL_NEAREST não faz diferença, mas um filtro que faça  */
/* média com os vizinhos deixaria uma franja rosa nas bordas.         */
/* ------------------------------------------------------------------ */

unsigned char *converteRGBA(const unsigned char *rgb, int l, int a)
{
    unsigned char *rgba = malloc(4 * l * a);
    int i;

    for (i = 0; i < l * a; i++) {
        unsigned char r = rgb[3*i], g = rgb[3*i+1], b = rgb[3*i+2];
        int x = i % l, y = i / l;           /* coluna e linha do texel */
        int celula = (y / TAMANHO_CELULA) * CELULAS_POR_LADO + x / TAMANHO_CELULA;

        rgba[4*i]   = r;
        rgba[4*i+1] = g;
        rgba[4*i+2] = b;
        rgba[4*i+3] = 255;

        if (r == 255 && g == 0 && b == 255) {
            rgba[4*i] = 59; rgba[4*i+1] = 122; rgba[4*i+2] = 33;   /* verde da folha */
            rgba[4*i+3] = 0;
        }
        else if (celula == CEL_VIDRO) rgba[4*i+3] = ALFA_VIDRO;
        else if (celula == CEL_AGUA)  rgba[4*i+3] = ALFA_AGUA;

    }
    return rgba;
}

/* ------------------------------------------------------------------ */
/* Da imagem lida à textura ativa, uma vez só, na inicialização:      */
/*   glGenTextures   reserva um identificador de textura              */
/*   glBindTexture   torna essa textura parte do estado corrente,     */
/*                   como a cor corrente (semana 1)                   */
/*   glTexImage2D    copia os pixels RGBA para a placa de vídeo       */
/*   GL_NEAREST      o texel mais próximo: o visual pixelado; e sem   */
/*                   misturar células vizinhas do atlas nas arestas   */
/*   GL_MODULATE     cor final = textura x cor do vértice, para o     */
/*                   iluminação calculada pelo pipeline fixo           */
/* Como só existe essa textura, ela fica ativa o tempo todo: nenhum   */
/* bloco exige troca de textura entre um desenho e outro.             */
/* ------------------------------------------------------------------ */

GLuint atlas;

typedef struct {
    GLuint id;
    int largura;
    int altura;
} TexturaUI;

TexturaUI texturaLogo;
TexturaUI texturaSubtitulo;
TexturaUI texturaVersao;
TexturaUI texturaFundoMenu;

void carregaAtlas(void)
{
    int l, a;
    unsigned char *rgb = lerPPM(ARQUIVO_ATLAS, &l, &a);

    if (rgb == NULL || l != CELULAS_POR_LADO * TAMANHO_CELULA ||
                       a != CELULAS_POR_LADO * TAMANHO_CELULA) {
        printf("Erro: não consegui ler %s (rode o jogo de dentro da pasta do projeto)\n",
               ARQUIVO_ATLAS);
        exit(1);
    }
    unsigned char *rgba = converteRGBA(rgb, l, a);

    glGenTextures(1, &atlas);
    glBindTexture(GL_TEXTURE_2D, atlas);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, l, a, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    glEnable(GL_TEXTURE_2D);

    free(rgb);                              /* a placa de vídeo já tem a cópia */
    free(rgba);
}

/* ------------------------------------------------------------------ */
/* Texturas da interface                                              */
/* As imagens do menu ficam fora do atlas: são faixas largas, não     */
/* células 16 x 16 de blocos. O mesmo leitor PPM é reutilizado, mas   */
/* os pixels transparentes vêm como magenta e viram alfa zero; o      */
/* preto real das bordas permanece opaco.                              */
/* ------------------------------------------------------------------ */

static unsigned char *converteUIRGBA(const unsigned char *rgb, int l, int a)
{
    unsigned char *rgba = malloc(4 * l * a);
    int i;

    if (rgba == NULL) return NULL;
    for (i = 0; i < l * a; i++) {
        unsigned char r = rgb[3*i], g = rgb[3*i+1], b = rgb[3*i+2];
        rgba[4*i] = r;
        rgba[4*i+1] = g;
        rgba[4*i+2] = b;
        rgba[4*i+3] = (r == 255 && g == 0 && b == 255) ? 0 : 255;
    }
    return rgba;
}

static TexturaUI carregaUmaTexturaUI(const char *nome)
{
    TexturaUI resultado = { 0, 0, 0 };
    unsigned char *rgb, *rgba;

    rgb = lerPPM(nome, &resultado.largura, &resultado.altura);
    if (rgb == NULL) {
        printf("Erro: não consegui ler %s\n", nome);
        exit(1);
    }
    rgba = converteUIRGBA(rgb, resultado.largura, resultado.altura);
    free(rgb);
    if (rgba == NULL) {
        printf("Erro: memória insuficiente para %s\n", nome);
        exit(1);
    }

    glGenTextures(1, &resultado.id);
    glBindTexture(GL_TEXTURE_2D, resultado.id);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA,
                 resultado.largura, resultado.altura, 0,
                 GL_RGBA, GL_UNSIGNED_BYTE, rgba);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);
    glTexEnvi(GL_TEXTURE_ENV, GL_TEXTURE_ENV_MODE, GL_MODULATE);
    free(rgba);
    return resultado;
}

void carregaTexturasUI(void)
{
    texturaLogo = carregaUmaTexturaUI("assets/ui/ui_logo.ppm");
    texturaSubtitulo = carregaUmaTexturaUI("assets/ui/ui_subtitulo.ppm");
    texturaVersao = carregaUmaTexturaUI("assets/ui/ui_versao.ppm");
    /* o fundo é uma foto ampliada na tela inteira: filtro linear, para
       não ficar serrilhado como os textos em pixel */
    texturaFundoMenu = carregaUmaTexturaUI("assets/ui/ui_fundo_menu.ppm");
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
}

/* Fundo do menu principal, desenhado por desenhaInterface() antes do
   escurecimento, só no menu principal: a imagem de ui_fundo_menu.ppm
   cobrindo a tela inteira. Para não deformar, ela mantém a proporção e
   é cortada no lado que sobra (como "cover" no CSS): com a janela mais
   larga que a imagem, perde um pouco de cima e de baixo; mais estreita,
   dos lados. O escurecimento por cima é leve, porque a imagem já é
   desfocada e o logo e os botões continuam legíveis. */
float escurecimentoMenuPrincipal = 0.25f;

void desenhaFundoMenuPrincipal(void)
{
    float escala, usadoS, usadoT, s0, t0;

    if (!texturaFundoMenu.id || larguraJanela <= 0 || alturaJanela <= 0) return;

    /* a escala que cobre a janela é a maior das duas */
    escala = (float)larguraJanela / texturaFundoMenu.largura;
    if ((float)alturaJanela / texturaFundoMenu.altura > escala)
        escala = (float)alturaJanela / texturaFundoMenu.altura;

    /* que fração da imagem cabe na janela, centrada */
    usadoS = larguraJanela / (texturaFundoMenu.largura * escala);
    usadoT = alturaJanela  / (texturaFundoMenu.altura  * escala);
    s0 = (1.0f - usadoS) / 2.0f;
    t0 = (1.0f - usadoT) / 2.0f;

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, texturaFundoMenu.id);
    glDisable(GL_BLEND);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    glBegin(GL_QUADS);                      /* t invertido: o PPM vem de cima */
    glTexCoord2f(s0,          t0 + usadoT); glVertex2f(0.0f, 0.0f);
    glTexCoord2f(s0 + usadoS, t0 + usadoT); glVertex2f((float)larguraJanela, 0.0f);
    glTexCoord2f(s0 + usadoS, t0);          glVertex2f((float)larguraJanela, (float)alturaJanela);
    glTexCoord2f(s0,          t0);          glVertex2f(0.0f, (float)alturaJanela);
    glEnd();
    glDisable(GL_TEXTURE_2D);
}

/* ------------------------------------------------------------------ */
/* Células por face (atlas)                                           */
/* Cada face de bloco tem a aparência de uma célula do atlas. A       */
/* maioria dos blocos usa a mesma célula nas 6 faces; a grama e o     */
/* tronco usam uma no topo, outra nas laterais e outra na base:       */
/*                                                                    */
/*   bloco    topo         laterais        base                       */
/*   GRAMA    grama topo   grama lateral   terra                      */
/*   TRONCO   anéis        casca           anéis                      */
/*   ARENITO  arenito topo arenito lateral arenito topo               */
/*   CACTO    cacto topo   cacto lateral   cacto topo                 */
/*                                                                    */
/* face é um dos bits FACE_ (ver desenhaBloco). Nuvem e personagem    */
/* não têm célula: devolvem SEM_TEXTURA e ficam com cor sólida.       */
/* ------------------------------------------------------------------ */

int celulaDaFace(int tipo, int face)
{
    switch (tipo) {
        case GRAMA:
            if (face == FACE_TOPO) return CEL_GRAMA_TOPO;
            if (face == FACE_BASE) return CEL_TERRA;
            return CEL_GRAMA_LADO;
        case TRONCO:
            if (face == FACE_TOPO || face == FACE_BASE) return CEL_ANEIS;
            return CEL_CASCA;
        case TERRA: return CEL_TERRA;
        case PEDRA: return CEL_PEDRA;
        case FOLHA: return CEL_FOLHA;
        case AGUA:  return CEL_AGUA;
        case VIDRO: return CEL_VIDRO;
        case AREIA: return CEL_AREIA;
        case NEVE:  return CEL_NEVE;
        case ARENITO:
            if (face == FACE_TOPO || face == FACE_BASE) return CEL_ARENITO_TOPO;
            return CEL_ARENITO_LADO;
        case CACTO:
            if (face == FACE_TOPO || face == FACE_BASE) return CEL_CACTO_TOPO;
            return CEL_CACTO_LADO;
        case TABUAS:   return CEL_TABUAS;
        case TIJOLO:   return CEL_TIJOLO;
        case ARGILA:   return CEL_ARGILA;
        case LANTERNA: return CEL_LANTERNA;
        case LAVA:     return CEL_LAVA;
        default:    return SEM_TEXTURA;
    }
}

/* ------------------------------------------------------------------ */
/* Do índice da célula às coordenadas de textura (s, t).              */
/* Em um atlas de N x N células, a célula i fica na coluna i % N e na */
/* linha i / N (divisão inteira), começa em (s0, t0) e mede 1/N em    */
/* cada direção:                                                      */
/*                                                                    */
/*   s0 = coluna / N      t0 = linha / N      lado = 1 / N            */
/*                                                                    */
/* Exemplo, tijolo (i = 16, N = 8): coluna 0, linha 2, s de 0 a       */
/* 0,125 e t de 0,25 a 0,375.                                         */
/* ------------------------------------------------------------------ */

void coordenadasDaCelula(int celula, float *s0, float *t0, float *lado)
{
    *lado = 1.0f / CELULAS_POR_LADO;
    *s0 = (celula % CELULAS_POR_LADO) * *lado;
    *t0 = (celula / CELULAS_POR_LADO) * *lado;
}

/* ------------------------------------------------------------------ */
/* Transparência: dois casos distintos                                */
/*   recorte            folhas: cada texel é totalmente opaco ou      */
/*                      totalmente transparente (os vazados)          */
/*   semitransparência  vidro e água: a cor do bloco é misturada à    */
/*                      cor do que está atrás, na proporção do alfa   */
/* O resto é opaco. Cada caso é desenhado numa passada própria.       */
/* ------------------------------------------------------------------ */

int passadaDoBloco(int tipo)
{
    /* a lanterna é menor que o cubo e tem a alça vazada: o que fica
       atrás dela precisa aparecer, como nas folhas */
    if (tipo == FOLHA || ehPlanta(tipo) || tipo == LANTERNA)
        return PASSADA_RECORTE;

    if (tipo == VIDRO || tipo == AGUA)
        return PASSADA_TRANSLUCIDA;

    return PASSADA_OPACA;
}

/* 1 se o bloco esconde por completo o que está atrás dele */
int blocoOpaco(int tipo)
{
    return tipo != VAZIO && passadaDoBloco(tipo) == PASSADA_OPACA;
}

/* ------------------------------------------------------------------ */
/* Faces ocultas: uma face encostada num bloco opaco nunca aparece,   */
/* então nem é desenhada. Através do vidro, da água e das folhas, a   */
/* face do vizinho fica à mostra e precisa ser desenhada:             */
/*                                                                    */
/*   face de...     encostada em...          desenhar?                */
/*   qualquer       bloco opaco              não, continua oculta     */
/*   qualquer       vazio, vidro, água,      sim                      */
/*                  folha                                             */
/*   água           água                     não (exceção)            */
/*   vidro          vidro                    não (exceção)            */
/*                                                                    */
/* As exceções evitam as paredes internas de um mar ou de uma janela  */
/* feitos de vários blocos. Entre folhas a face continua: pelos       */
/* vazados se vê o interior da copa. Fora do mundo conta como vazio   */
/* (blocoNoMundo), para as bordas do terreno aparecerem.              */
/* ------------------------------------------------------------------ */

int faceVisivel(int tipo, int vizinho)
{
    if (blocoOpaco(vizinho)) return 0;
    if (vizinho == tipo && (tipo == AGUA || tipo == VIDRO)) return 0;
    return 1;
}

/* As faces do bloco em (x, y, z) que precisam ser desenhadas, como
   soma de bits FACE_, olhando o vizinho de cada lado */
int facesVisiveis(int x, int y, int z)
{
    int tipo = blocoNoMundo(x, y, z);
    int faces = 0;

    if (faceVisivel(tipo, blocoNoMundo(x, y, z + 1))) faces |= FACE_FRENTE;
    if (faceVisivel(tipo, blocoNoMundo(x, y, z - 1))) faces |= FACE_TRAS;
    if (faceVisivel(tipo, blocoNoMundo(x + 1, y, z))) faces |= FACE_DIREITA;
    if (faceVisivel(tipo, blocoNoMundo(x - 1, y, z))) faces |= FACE_ESQUERDA;
    if (faceVisivel(tipo, blocoNoMundo(x, y + 1, z))) faces |= FACE_TOPO;
    if (faceVisivel(tipo, blocoNoMundo(x, y - 1, z))) faces |= FACE_BASE;
    return faces;
}

/* ------------------------------------------------------------------ */
/* Casinha de vidro, oca, com 4 x 4 blocos de base e o canto em       */
/* (x, z). Serve para mostrar a semitransparência: de fora, vê-se o   */
/* terreno através dela; de dentro, o mundo em volta. Vista de cima,  */
/* em cada andar das paredes (V vidro, . vazio, P porta):             */
/*                                                                    */
/*   z           V  V  V  V                                           */
/*   z+1         V  .  .  V                                           */
/*   z+2         V  .  .  V                                           */
/*   z+3         V  P  V  V      parede virada para +z, para o        */
/*               x        x+3    personagem, que começa mais à frente */
/*                                                                    */
/* As paredes vão de chao+1 a chao+3 e o telhado, inteiro, fica em    */
/* chao+4. A porta tem 1 bloco de largura e 2 de altura, para o       */
/* personagem (1.8 de altura) passar.                                 */
/*                                                                    */
/* Semana 12: o terreno agora vem do ruído e não é plano. O chão da   */
/* casinha é a coluna mais alta da base 4 x 4; as mais baixas são     */
/* completadas com terra até ele, e o espaço de dentro é esvaziado    */
/* (uma flor ou folha gerada ali ficaria presa no vidro).             */
/* ------------------------------------------------------------------ */

void casinhaEm(int x, int z)
{
    int chao = 0;
    int y, dx, dz;

    for (dx = 0; dx < 4; dx++)              /* chão = a coluna mais alta */
        for (dz = 0; dz < 4; dz++) {
            int h = alturaDoTerreno(x + dx, z + dz);
            if (h > chao) chao = h;
        }
    if (chao < NIVEL_AGUA) chao = NIVEL_AGUA;   /* nunca debaixo d'água */

    for (dx = 0; dx < 4; dx++)
        for (dz = 0; dz < 4; dz++) {
            for (y = alturaDoTerreno(x + dx, z + dz) + 1; y < chao; y++)
                colocaBloco(TERRA, x + dx, y, z + dz);  /* completa o desnível */
            colocaBloco(GRAMA, x + dx, chao, z + dz);
            for (y = chao + 1; y <= chao + 4; y++)
                colocaBloco(VAZIO, x + dx, y, z + dz);  /* esvazia por dentro */
        }

    for (y = chao + 1; y <= chao + 3; y++)
        for (dx = 0; dx < 4; dx++)
            for (dz = 0; dz < 4; dz++)
                if (dx == 0 || dx == 3 || dz == 0 || dz == 3)   /* só o perímetro */
                    colocaBloco(VIDRO, x + dx, y, z + dz);

    for (dx = 0; dx < 4; dx++)              /* telhado */
        for (dz = 0; dz < 4; dz++)
            colocaBloco(VIDRO, x + dx, chao + 4, z + dz);

    colocaBloco(VAZIO, x + 1, chao + 1, z + 3);     /* porta */
    colocaBloco(VAZIO, x + 1, chao + 2, z + 3);
}

/* ------------------------------------------------------------------ */
/* Itens como imagem e plantas. A função desenhaItem() desenha um     */
/* item que não é bloco (a muda e a maçã) como uma imagem que gira    */
/* conforme a direção horizontal da câmera (yaw), criando um          */
/* billboard. A posição e a flutuação ficam por conta de quem chama   */
/* (desenhaItens, na seção ITENS). O item pode usar uma célula do     */
/* atlas ou uma representação provisória, desenhada com cor sólida.   */
/*                                                                    */
/* A função desenhaPlanta() utiliza a célula da planta (a muda usa a  */
/* da folha; capim, flor amarela e arbusto seco têm a sua) para       */
/* construir dois planos diagonais cruzados, formando um modelo       */
/* tridimensional simples. O descarte de faces traseiras é desativado */
/* temporariamente para que a planta seja visível de ambos os lados.  */
/* Ao final, os estados gráficos utilizados são restaurados.           */
/* ------------------------------------------------------------------ */

/* Desenha um item como uma imagem que acompanha a direção da câmera.
   Liga o teste de alfa, e quem chama (desenhaItens) o desliga no fim. */
/* Semana 11: a geometria do billboard sai de desenhaItem para ser
   reaproveitada pelas partículas. Um quadrado vertical, girado pelo yaw
   da câmera, de base a topo em y e de -meiaLargura a meiaLargura em x. */
void desenhaBillboard(float meiaLargura, float base, float topo,
                      int texturizado, float s0, float t0, float lado)
{
    glPushMatrix();
    glRotatef(-yaw, 0.0f, 1.0f, 0.0f);      /* acompanha a direção da câmera */
    glBegin(GL_QUADS);
    if (texturizado) glTexCoord2f(s0, t0 + lado);
    glVertex3f(-meiaLargura, base, 0.0f);
    if (texturizado) glTexCoord2f(s0 + lado, t0 + lado);
    glVertex3f(meiaLargura, base, 0.0f);
    if (texturizado) glTexCoord2f(s0 + lado, t0);
    glVertex3f(meiaLargura, topo, 0.0f);
    if (texturizado) glTexCoord2f(s0, t0);
    glVertex3f(-meiaLargura, topo, 0.0f);
    glEnd();
    glPopMatrix();
}

void desenhaItem(int celula)
{
    float s0 = 0, t0 = 0, lado = 0;
    int texturizado = celula != SEM_TEXTURA;

    if (texturizado) {
        coordenadasDaCelula(celula, &s0, &t0, &lado);
        glEnable(GL_TEXTURE_2D);
        /* com as texturas procedurais (tecla X), a textura ativa pode ser a
           do item desenhado antes */
        glBindTexture(GL_TEXTURE_2D, atlas);
        glColor3f(1.0f, 1.0f, 1.0f);
    } else {                                /* maçã provisória: vermelha */
        glDisable(GL_TEXTURE_2D);
        glColor3f(0.85f, 0.05f, 0.05f);
    }
    glEnable(GL_ALPHA_TEST);
    glAlphaFunc(GL_GREATER, 0.5f);
    desenhaBillboard(0.45f, 0.0f, 0.7f, texturizado, s0, t0, lado);
    glColor3f(1.0f, 1.0f, 1.0f);
    glEnable(GL_FOG);
    glEnable(GL_LIGHTING);
    glEnable(GL_TEXTURE_2D);
}

/* Plantas: tipos sem volume, desenhados em planos cruzados. Não são
   sólidas (blocoSolido), não servem de apoio nem de topo da coluna, e
   ficam na passada de recorte. */
int ehPlanta(int tipo)
{
    return tipo == PLANTA || tipo == CAPIM || tipo == FLOR_AMARELA ||
           tipo == ARBUSTO_SECO;
}

int celulaDaPlanta(int tipo)
{
    switch (tipo) {
        case CAPIM:        return CEL_CAPIM;
        case FLOR_AMARELA: return CEL_FLOR_AMARELA;
        case ARBUSTO_SECO: return CEL_ARBUSTO_SECO;
        default:           return CEL_FOLHA;   /* a muda */
    }
}

void desenhaPlanta(int x, int y, int z, int celula)
{
    float s0, t0, lado;

    /* Obtém as coordenadas da célula da planta no atlas. O atlas é
       ligado aqui porque, com as texturas procedurais (tecla X), a
       textura ativa pode ser a do bloco desenhado antes */
    coordenadasDaCelula(celula, &s0, &t0, &lado);
    glBindTexture(GL_TEXTURE_2D, atlas);

    /* Desliga o descarte de faces traseiras.
       Assim, a planta aparece dos dois lados. */
    glDisable(GL_CULL_FACE);

    /* Ativa a textura e o teste de transparência */
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_ALPHA_TEST);
    glAlphaFunc(GL_GREATER, 0.5f);

    /* Cor branca para não alterar as cores originais da textura */
    glColor3f(1.0f, 1.0f, 1.0f);

    /* Normal para cima, a mesma do topo do chão: sem ela, os planos
       herdariam a normal do último bloco desenhado e, se ela apontasse
       para longe do sol, a planta ficaria escura */
    glNormal3f(0.0f, 1.0f, 0.0f);

    glPushMatrix();
    glTranslatef((float)x, (float)y, (float)z);

    /* Primeiro plano: diagonal de um canto ao outro */
    glBegin(GL_QUADS);

        glMultiTexCoord1f(GL_TEXTURE1, 0.0f);   /* base: presa ao chão */
        glTexCoord2f(s0,       t0 + lado);
        glVertex3f(0.15f, 0.0f, 0.15f);

        glTexCoord2f(s0 + lado, t0 + lado);
        glVertex3f(0.85f, 0.0f, 0.85f);

        glMultiTexCoord1f(GL_TEXTURE1, 1.0f);   /* topo: balança */
        glTexCoord2f(s0 + lado, t0);
        glVertex3f(0.85f, 0.9f, 0.85f);

        glTexCoord2f(s0,       t0);
        glVertex3f(0.15f, 0.9f, 0.15f);

    glEnd();

    /* Segundo plano: diagonal cruzada com o primeiro */
    glBegin(GL_QUADS);

        glMultiTexCoord1f(GL_TEXTURE1, 0.0f);
        glTexCoord2f(s0,       t0 + lado);
        glVertex3f(0.15f, 0.0f, 0.85f);

        glTexCoord2f(s0 + lado, t0 + lado);
        glVertex3f(0.85f, 0.0f, 0.15f);

        glMultiTexCoord1f(GL_TEXTURE1, 1.0f);
        glTexCoord2f(s0 + lado, t0);
        glVertex3f(0.85f, 0.9f, 0.15f);

        glTexCoord2f(s0,       t0);
        glVertex3f(0.15f, 0.9f, 0.85f);

    glEnd();
    glMultiTexCoord1f(GL_TEXTURE1, 0.0f);       /* o resto não balança */

    glPopMatrix();

    /* Restaura o descarte de faces. O teste de alfa continua ligado: a
       planta é desenhada no meio da passada de recorte, e desligá-lo aqui
       deixaria sem os vazados as folhas desenhadas depois dela */
    glEnable(GL_CULL_FACE);
}


/* ------------------------------------------------------------------ */
/* A cena inteira, em três passadas. Percorre a matriz de cada pedaço */
/* ativo, que geraPedaco() já preencheu, e desenha cada bloco na      */
/* passada do seu tipo (passadaDoBloco). A matriz é lida com índices  */
/* locais (0..15), e o bloco é desenhado na posição de MUNDO:         */
/* x = px * LADO_PEDACO + lx (semana 12).                             */
/*                                                                    */
/*                                                                    */
/*   1. opacos            estado normal                               */
/*   2. recorte (folhas)  teste de alfa: o fragmento com alfa até 0,5 */
/*                        é descartado, e o resto é desenhado como    */
/*                        opaco. Sem mistura, a ordem não importa     */
/*   3. semitransparentes vidro e água, com mistura (desenhaTranspa-  */
/*                        rentes), do mais distante ao mais próximo   */
/*                                                                    */
/* A mistura usa a cor que JÁ está no buffer, então tudo o que fica   */
/* atrás do vidro precisa ter sido desenhado antes dele. Por isso os  */
/* opacos vêm primeiro, e o personagem é desenhado entre as passadas  */
/* 2 e 3 (ver desenha). Se o vidro viesse antes, a mistura usaria o   */
/* azul do fundo, e o terreno atrás falharia no teste de profundidade */
/* contra o vidro: desapareceria.                                     */
/* ------------------------------------------------------------------ */

#if !USA_LISTAS
/* desenha os blocos de uma passada que estão no pedaço p, um a um
   (sem listas: o caminho de antes, para comparar o desempenho) */
static void desenhaBlocosDoPedaco(Pedaco *p, int passada)
{
    int lx, y, lz, tipo;
    int x0 = p->px * LADO_PEDACO;           /* canto do pedaço, no mundo */
    int z0 = p->pz * LADO_PEDACO;

    for (lx = 0; lx < LADO_PEDACO; lx++)
        for (y = 0; y < ALTURA_MUNDO; y++)
            for (lz = 0; lz < LADO_PEDACO; lz++) {

#if DEMO_PCG_TRUNCA
                /* no modo do defeito, o desenho também passa pela
                   conversão mundo -> pedaço, para o erro aparecer */
                tipo = blocoNoMundo(x0 + lx, y, z0 + lz);
#else
                tipo = p->blocos[lx][y][lz];
#endif

                if (tipo == VAZIO)
                    continue;

                if (passadaDoBloco(tipo) != passada)
                    continue;

                if (tipo == LAVA && programaLava)   /* lavaDoPedaco */
                    continue;

                if (ehPlanta(tipo))
                    desenhaPlanta(x0 + lx, y, z0 + lz, celulaDaPlanta(tipo));
                else {
                    if (tipo == FOLHA)      /* peso do vento (ver ligaVento) */
                        glMultiTexCoord1f(GL_TEXTURE1, PESO_VENTO_FOLHA);
                    blocoEm(tipo, x0 + lx, y, z0 + lz);
                    glMultiTexCoord1f(GL_TEXTURE1, 0.0f);
                }
            }
}
#endif

/* Faces visíveis da lava do pedaço p. A lava é opaca para as faces
   ocultas (esconde os vizinhos e as faces entre dois blocos de lava),
   mas sai da lista opaca quando há shader: estas faces são desenhadas
   à parte, com o programa da lava ligado (desenhaLava). */
static void lavaDoPedaco(Pedaco *p)
{
    int lx, y, lz, faces;

    glBegin(GL_QUADS);
    for (lx = 0; lx < LADO_PEDACO; lx++)
        for (y = 0; y < ALTURA_MUNDO; y++)
            for (lz = 0; lz < LADO_PEDACO; lz++) {
                int x = p->px * LADO_PEDACO + lx, z = p->pz * LADO_PEDACO + lz;
                if (p->blocos[lx][y][lz] != LAVA) continue;
                faces = facesVisiveis(x, y, z);
                if (faces) facesDoBloco(LAVA, 1.0f, faces, (float)x, (float)y, (float)z);
            }
    glEnd();
}

/* Superfície da água do pedaço p (água sem água em cima), subdividida
   em 4 x 4 para as ondas do shader. Só a geometria: o programa GLSL é
   ligado por desenhaAgua. */
static void superficieAguaDoPedaco(Pedaco *p)
{
    int lx, y, lz, i, j;

    for (lx = 0; lx < LADO_PEDACO; lx++)
        for (y = 0; y < ALTURA_MUNDO; y++)
            for (lz = 0; lz < LADO_PEDACO; lz++)
                if (p->blocos[lx][y][lz] == AGUA &&
                    (y + 1 >= ALTURA_MUNDO || p->blocos[lx][y + 1][lz] != AGUA)) {
                    int x = p->px * LADO_PEDACO + lx;   /* local -> mundo */
                    int z = p->pz * LADO_PEDACO + lz;

                    glBegin(GL_QUADS);
                    for (i = 0; i < 4; i++)
                        for (j = 0; j < 4; j++) {
                            float xa = x + i / 4.0f, xb = x + (i + 1) / 4.0f;
                            float za = z + j / 4.0f, zb = z + (j + 1) / 4.0f;
                            glTexCoord2f(i / 4.0f, j / 4.0f);             glVertex3f(xa, y + 1, za);
                            glTexCoord2f(i / 4.0f, (j + 1) / 4.0f);       glVertex3f(xa, y + 1, zb);
                            glTexCoord2f((i + 1) / 4.0f, (j + 1) / 4.0f); glVertex3f(xb, y + 1, zb);
                            glTexCoord2f((i + 1) / 4.0f, j / 4.0f);       glVertex3f(xb, y + 1, za);
                        }
                    glEnd();
                }
}

#if USA_LISTAS
/* O mesmo que desenhaBlocosDoPedaco, mas agrupado por TIPO: o material
   e a textura são trocados uma vez por tipo, e todos os blocos daquele
   tipo saem num só glBegin/glEnd, com as coordenadas já deslocadas (em
   vez de glPushMatrix/glTranslatef por bloco). A imagem é a mesma; a
   placa de vídeo só recebe muito menos trocas de estado. */
static void desenhaAgrupadoDoPedaco(Pedaco *p, int passada)
{
    int tipo, lx, y, lz;
    int x0 = p->px * LADO_PEDACO, z0 = p->pz * LADO_PEDACO;

    for (tipo = 1; tipo < NUM_TIPOS; tipo++) {
        int aberto = 0;                     /* já houve glBegin deste tipo? */

        if (passadaDoBloco(tipo) != passada) continue;
        if (tipo == LAVA && programaLava) continue;     /* lavaDoPedaco */

        for (lx = 0; lx < LADO_PEDACO; lx++)
            for (y = 0; y < ALTURA_MUNDO; y++)
                for (lz = 0; lz < LADO_PEDACO; lz++) {
                    int x = x0 + lx, z = z0 + lz, faces;
#if DEMO_PCG_TRUNCA
                    if (blocoNoMundo(x, y, z) != tipo) continue;
#else
                    if (p->blocos[lx][y][lz] != tipo) continue;
#endif
                    if (ehPlanta(tipo)) {       /* planos cruzados: à parte */
                        desenhaPlanta(x, y, z, celulaDaPlanta(tipo));
                        continue;
                    }
                    if (tipo == LANTERNA) {     /* modelo próprio: à parte */
                        if (aberto) { glEnd(); aberto = 0; }
                        desenhaLanterna((float)x, (float)y, (float)z);
                        continue;
                    }
                    faces = facesVisiveis(x, y, z);
                    if (faces == 0) continue;   /* enterrado */
                    if (!aberto) {
                        estadoDoBloco(tipo);
                        /* peso do vento: fica valendo para os vértices
                           seguintes (gravado na lista) */
                        glMultiTexCoord1f(GL_TEXTURE1,
                                          tipo == FOLHA ? PESO_VENTO_FOLHA : 0.0f);
                        glBegin(GL_QUADS);
                        aberto = 1;
                    }
                    facesDoBloco(tipo, (((x + y + z) & 1) == 0) ? 1.0f : 0.92f,
                                 faces, (float)x, (float)y, (float)z);
                }
        if (aberto) glEnd();
        glMultiTexCoord1f(GL_TEXTURE1, 0.0f);   /* o resto não balança */
    }
}

/* Grava as quatro listas do pedaço p: passada opaca, passada de
   recorte, superfície da água e faces da lava. GL_COMPILE só grava,
   não desenha. */
static void gravaListas(Pedaco *p)
{
    if (p->listas == 0) p->listas = glGenLists(4);  /* reaproveitadas */

    glNewList(p->listas + PASSADA_OPACA, GL_COMPILE);
    desenhaAgrupadoDoPedaco(p, PASSADA_OPACA);
    glEndList();

    glNewList(p->listas + PASSADA_RECORTE, GL_COMPILE);
    desenhaAgrupadoDoPedaco(p, PASSADA_RECORTE);
    glEndList();

    glNewList(p->listas + 2, GL_COMPILE);
    superficieAguaDoPedaco(p);
    glEndList();

    glNewList(p->listas + 3, GL_COMPILE);
    lavaDoPedaco(p);
    glEndList();

    p->sujo = 0;
}
#endif

/* marca o pedaço (px, pz) e os 4 vizinhos para regravar: as faces da
   borda de um dependem dos blocos do outro (facesVisiveis) */
void sujaPedacoEVizinhos(int px, int pz)
{
    int i;

    for (i = 0; i < MAX_PEDACOS; i++)
        if (pedacos[i].ativo &&
            abs(pedacos[i].px - px) + abs(pedacos[i].pz - pz) <= 1)
            pedacos[i].sujo = 1;
}

void sujaTodosOsPedacos(void)
{
    int i;
    for (i = 0; i < MAX_PEDACOS; i++) pedacos[i].sujo = 1;
}

/* desenha todos os blocos de uma passada, pedaço por pedaço */
static void desenhaPassada(int passada)
{
    int i;

    for (i = 0; i < MAX_PEDACOS; i++) {
        Pedaco *p = &pedacos[i];

        if (!p->ativo) continue;
#if USA_LISTAS
        if (p->sujo) gravaListas(p);
        glCallList(p->listas + passada);
#else
        desenhaBlocosDoPedaco(p, passada);
#endif
    }
}
/* passadas 1 e 2 */
void desenhaOpacos(void)
{
    glDisable(GL_BLEND);                    /* o menu deixa a mistura ligada */

    desenhaPassada(PASSADA_OPACA);

    glEnable(GL_ALPHA_TEST);
    glAlphaFunc(GL_GREATER, 0.5f);          /* só passa o que tem alfa > 0,5 */
    ligaVento();                            /* folhas e plantas balançam */
    desenhaPassada(PASSADA_RECORTE);
    desligaVento();
    glDisable(GL_ALPHA_TEST);
}

/* ------------------------------------------------------------------ */
/* Ordem dos semitransparentes. Um vidro desenhado antes de outro que */
/* está atrás dele não se mistura com ele, então os blocos de vidro e */
/* água são ordenados do mais distante ao mais próximo do olho, a     */
/* cada quadro (o olho muda). A distância é a do centro do bloco, ao  */
/* quadrado: para comparar, a raiz não faz diferença.                 */
/* ------------------------------------------------------------------ */

static int maisDistantePrimeiro(const void *a, const void *b)
{
    float da = ((const BlocoTransparente *)a)->distancia;
    float db = ((const BlocoTransparente *)b)->distancia;

    return (da < db) - (da > db);           /* maior distância antes */
}

int listaTransparentes(float olhoX, float olhoY, float olhoZ,
                       BlocoTransparente *lista)
{
    int i, lx, y, lz, n = 0;

    for (i = 0; i < MAX_PEDACOS; i++) {
        Pedaco *p = &pedacos[i];

        if (!p->ativo) continue;
        for (lx = 0; lx < LADO_PEDACO; lx++)
            for (y = 0; y < ALTURA_MUNDO; y++)
                for (lz = 0; lz < LADO_PEDACO; lz++) {
                    int tipo = p->blocos[lx][y][lz];

                    if (passadaDoBloco(tipo) == PASSADA_TRANSLUCIDA &&
                        !(tipo == AGUA && shadersDisponiveis && programaAgua)) {
                        int x = p->px * LADO_PEDACO + lx;   /* local -> mundo */
                        int z = p->pz * LADO_PEDACO + lz;
                        float dx = x + 0.5f - olhoX;
                        float dy = y + 0.5f - olhoY;
                        float dz = z + 0.5f - olhoZ;

                        lista[n].x = x;
                        lista[n].y = y;
                        lista[n].z = z;
                        lista[n].distancia = dx * dx + dy * dy + dz * dz;
                        n++;
                    }
                }
    }

    qsort(lista, n, sizeof(BlocoTransparente), maisDistantePrimeiro);
    return n;
}

/* ------------------------------------------------------------------ */
/* Passada 3: mistura proporcional ao alfa,                           */
/*                                                                    */
/*   cor = alfa x nova + (1 - alfa) x existente                       */
/*                                                                    */
/* (glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA)). A escrita no  */
/* buffer de profundidade fica desligada (glDepthMask), para um bloco */
/* transparente não esconder o que está atrás dele; o TESTE de        */
/* profundidade continua ligado, para o vidro atrás de uma montanha   */
/* continuar escondido. Ao final, a escrita volta.                    */
/* ------------------------------------------------------------------ */

/* Semana 11: uma fila só para tudo o que é semitransparente e não é a
   superfície da água: blocos (vidro, e a água sem shader), partículas e
   a fogueira, ordenados pela profundidade do centro no espaço da câmera,
   do mais distante ao mais próximo. A superfície da água com shader vem
   antes, pelas listas de cada pedaço (desenhaAgua): ordená-la célula a
   célula, com milhares de células no mundo sem borda, custaria caro.
   Centros são uma aproximação para superfícies que se cruzam. */

#define FILA_BLOCO     0
#define FILA_PARTICULA 1
#define FILA_FOGUEIRA  2

typedef struct { float profundidade; int tipo, x, y, z, indice; } ItemTransparente;

static BlocoTransparente transparentes[MAX_TRANSPARENTES];
static ItemTransparente filaTransparente[MAX_TRANSPARENTES + S11_CAPACIDADE + 1];

static int maisFundoPrimeiro(const void *a, const void *b)
{
    float da = ((const ItemTransparente *)a)->profundidade;
    float db = ((const ItemTransparente *)b)->profundidade;
    return (da < db) - (da > db);
}

/* distância à frente da câmera: -z no espaço da câmera */
static float profundidadeNaCamera(const GLfloat *m, float x, float y, float z)
{
    return -(m[2] * x + m[6] * y + m[10] * z + m[14]);
}

void desenhaTransparentes(void)
{
    float olhoX, olhoY, olhoZ, px, py, pz;
    GLfloat m[16];
    int n, i, total = 0;

    glGetFloatv(GL_MODELVIEW_MATRIX, m);
    posicaoDoOlho(&olhoX, &olhoY, &olhoZ);
    n = listaTransparentes(olhoX, olhoY, olhoZ, transparentes);

    for (i = 0; i < n; i++) {
        ItemTransparente *q = &filaTransparente[total++];
        q->tipo = FILA_BLOCO;
        q->x = transparentes[i].x; q->y = transparentes[i].y; q->z = transparentes[i].z;
        q->profundidade = profundidadeNaCamera(m, q->x + .5f, q->y + .5f, q->z + .5f);
    }
    for (i = 0; i < S11_CAPACIDADE; i++)
        if (s11_posicao_transparente(i, &px, &py, &pz)) {
            ItemTransparente *q = &filaTransparente[total++];
            q->tipo = FILA_PARTICULA;
            q->indice = i;
            q->profundidade = profundidadeNaCamera(m, px, py, pz);
        }
    if (shadersDisponiveis && programaFogo) {
        ItemTransparente *q = &filaTransparente[total++];
        q->tipo = FILA_FOGUEIRA;
        q->profundidade = profundidadeNaCamera(m, 10.5f,
                              (float)alturaDoTerreno(10, 10) + 1.8f, 10.5f);
    }
    qsort(filaTransparente, total, sizeof filaTransparente[0], maisFundoPrimeiro);

    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT |
                 GL_CURRENT_BIT | GL_TEXTURE_BIT);
    for (i = 0; i < total; i++) {
        ItemTransparente *q = &filaTransparente[i];

        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glDepthMask(GL_FALSE);
        if (q->tipo == FILA_BLOCO)
            blocoEm(blocoNoMundo(q->x, q->y, q->z), q->x, q->y, q->z);
        else if (q->tipo == FILA_PARTICULA)
            s11_draw_transparente(q->indice);
        else
            desenhaFogo();
    }
    glPopAttrib();
}

/* ------------------------------------------------------------------ */
/* Onde está o olho da câmera (ver CÂMERA): na altura dos olhos em    */
/* primeira pessoa; atrás e acima do personagem em terceira. Usada    */
/* pelo gluLookAt e para ordenar os semitransparentes do mais         */
/* distante ao mais próximo.                                          */
/* ------------------------------------------------------------------ */

void posicaoDoOlho(float *x, float *y, float *z)
{
    *x = jogadorX;                                      /* olhos do personagem */
    *y = jogadorY + ALTURA_OLHOS;
    *z = jogadorZ;

    if (modoCamera == TERCEIRA_PESSOA) {
        float ry = yaw * PI / 180.0f;
        float frenteX = sinf(ry), frenteZ = -cosf(ry);  /* só o plano do chão */
        float recuo = recuoDaCamera();

        *x -= frenteX * DISTANCIA_CAMERA * recuo;       /* atrás */
        *y += ELEVACAO_CAMERA * recuo;                  /* acima */
        *z -= frenteZ * DISTANCIA_CAMERA * recuo;
    }
}

/* ------------------------------------------------------------------ */
/* Colisão da câmera em terceira pessoa. Uma caixa pequena anda da    */
/* cabeça até o lugar da câmera, em passos curtos, e para antes do    */
/* primeiro bloco sólido. O resultado é a fração do caminho livre, de */
/* RECUO_MINIMO a 1. Na projeção ortográfica o recuo é inteiro: ali a */
/* distância não muda o tamanho das coisas, só o que é cortado.       */
/* ------------------------------------------------------------------ */

float recuoDaCamera(void)
{
    float ry = yaw * PI / 180.0f;
    float dx = -sinf(ry) * DISTANCIA_CAMERA, dz = cosf(ry) * DISTANCIA_CAMERA;
    float cabeca = jogadorY + ALTURA_OLHOS - LADO_CAMERA / 2.0f;
    int passos = (int)(DISTANCIA_CAMERA / 0.1f), i;

    if (modoCamera != TERCEIRA_PESSOA || projecaoOrtogonal) return 1.0f;

    for (i = 1; i <= passos; i++) {
        float t = (float)i / passos;
        if (!caixaLivre(jogadorX + dx * t, cabeca + ELEVACAO_CAMERA * t,
                        jogadorZ + dz * t, LADO_CAMERA, LADO_CAMERA))
            return fmaxf(RECUO_MINIMO, (float)(i - 1) / passos);
    }
    return 1.0f;
}

/* O ponto que a câmera em terceira pessoa olha: a cabeça, deslocada na
   vertical pelo pitch. O deslocamento encolhe junto com o recuo, então a
   direção do olhar não muda quando a câmera encosta numa parede. */
void alvoDaCamera(float *x, float *y, float *z)
{
    *x = jogadorX;
    *y = jogadorY + ALTURA_OLHOS +
         sinf(pitch * PI / 180.0f) * DISTANCIA_CAMERA * recuoDaCamera();
    *z = jogadorZ;
}


/* ================================================================== */
/* ILUMINAÇÃO FIXA E DEMONSTRAÇÃO (BLOCOS 3 E 4)                      */
/*                                                                    */
/* Tudo aqui usa a API clássica do OpenGL 1.0: luzes, materiais,      */
/* normais e glShadeModel. A posição da luz do mundo é enviada depois */
/* de gluLookAt, portanto fica fixa no cenário, não na câmera.        */
/* ================================================================== */

int modoDemonstracao = 0;          /* 0: mundo; 1: cubo e coluna isolados */
int modoComponentesLuz = 3;        /* 1: ambiente; 2: ambiente+difusa; 3: todas */
int modoLuzPontual = 0;             /* 1: lâmpada pontual sobre o mapa; 0: sol ou lua (direcional) */
int modoSombreamento = GL_SMOOTH;  /* GL_FLAT ou GL_SMOOTH */
float anguloDemonstracao = 0.0f;

void atualizaComponentesLuz(void)
{
    /* a luz ambiente vem do modelo de iluminação, que o ciclo de dia e
       noite muda a cada quadro (atualizaCeuELuz); a da LIGHT0 fica zerada
       para a noite não ficar clara */
    const GLfloat ambiente[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    const GLfloat difusa[]   = { 0.90f, 0.90f, 0.90f, 1.0f };
    const GLfloat especular[] = { 0.85f, 0.85f, 0.85f, 1.0f };
    const GLfloat desligada[] = { 0.0f, 0.0f, 0.0f, 1.0f };

    glLightfv(GL_LIGHT0, GL_AMBIENT, ambiente);
    glLightfv(GL_LIGHT0, GL_DIFFUSE,
              modoComponentesLuz >= 2 ? difusa : desligada);
    glLightfv(GL_LIGHT0, GL_SPECULAR,
              modoComponentesLuz >= 3 ? especular : desligada);
}

void inicializaIluminacao(void)
{
    const GLfloat ambienteGlobal[] = { 0.12f, 0.12f, 0.12f, 1.0f };
    const GLfloat especularLuz[] = { 0.85f, 0.85f, 0.85f, 1.0f };
    const GLfloat atenuacao[] = { 1.0f, 0.015f, 0.002f };

    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_NORMALIZE);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, ambienteGlobal);
    glLightModeli(GL_LIGHT_MODEL_LOCAL_VIEWER, GL_TRUE);
#ifdef GL_LIGHT_MODEL_COLOR_CONTROL
    /* Mantem o brilho especular separado da modulacao da textura. */
    glLightModeli(GL_LIGHT_MODEL_COLOR_CONTROL, GL_SEPARATE_SPECULAR_COLOR);
#else
    fprintf(stderr, "Aviso: GL_SEPARATE_SPECULAR_COLOR nao esta disponivel nos headers.\n");
#endif
    glLightfv(GL_LIGHT0, GL_SPECULAR, especularLuz);
    glLightf(GL_LIGHT0, GL_CONSTANT_ATTENUATION, atenuacao[0]);
    glLightf(GL_LIGHT0, GL_LINEAR_ATTENUATION, atenuacao[1]);
    glLightf(GL_LIGHT0, GL_QUADRATIC_ATTENUATION, atenuacao[2]);
    glShadeModel(modoSombreamento);
    atualizaComponentesLuz();
}

/* Chamada depois de posicionaCamera()/gluLookAt: a luz pertence ao mundo. */
void defineLuzDoCenario(void)
{
    /* a lâmpada fica acima do relevo mais alto (semana 12) */
    const GLfloat posicao[] = { 8.0f, ALTURA_MUNDO - 6.0f, 8.0f,
                                modoLuzPontual ? 1.0f : 0.0f };
    glLightfv(GL_LIGHT0, GL_POSITION, posicao);
}

/* Material branco difuso preserva as cores do atlas com GL_MODULATE.
   Água e vidro recebem uma componente especular mais forte; no OpenGL
   1.0 ela continua sendo modulada pela textura, sem separação
   posterior. A lanterna tem emissão: fica clara mesmo sem luz nenhuma
   chegando nela (a luz que ela joga nos vizinhos é outra coisa, ver
   DESERTO, LAVA E LUZ). */
void aplicaMaterial(int tipo)
{
    const GLfloat ambiente[] = { 0.28f, 0.28f, 0.28f, 1.0f };
    const GLfloat difusa[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    GLfloat especular[] = { 0.12f, 0.12f, 0.12f, 1.0f };
    GLfloat emissao[] = { 0.0f, 0.0f, 0.0f, 1.0f };
    GLfloat brilho = 12.0f;

    if (tipo == VIDRO) {
        especular[0] = especular[1] = especular[2] = 0.75f;
        brilho = 72.0f;
    } else if (tipo == AGUA) {
        especular[0] = 0.65f; especular[1] = 0.75f; especular[2] = 0.85f;
        brilho = 64.0f;
    } else if (tipo == PEDRA || tipo == TIJOLO || tipo == ARENITO ||
               tipo == ARGILA) {
        especular[0] = especular[1] = especular[2] = 0.22f;
        brilho = 18.0f;
    } else if (tipo == LANTERNA) {
        emissao[0] = 0.75f; emissao[1] = 0.55f; emissao[2] = 0.30f;
    } else if (tipo == LAVA) {              /* sem shader: clara pela emissão */
        emissao[0] = 0.95f; emissao[1] = 0.45f; emissao[2] = 0.12f;
    } else if (tipo == NUVEM) {
        especular[0] = especular[1] = especular[2] = 0.18f;
        brilho = 18.0f;
    }

    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, ambiente);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, difusa);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, especular);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, brilho);
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emissao);
}

/* Coluna de 12 lados. Em GL_SMOOTH, a normal varia em cada vértice;
   em GL_FLAT, cada quadrilátero recebe uma normal constante. */
static void desenhaColunaDemonstracao(float raio, float altura, int lados)
{
    int i;
    if (modoSombreamento == GL_SMOOTH) {
        glBegin(GL_QUAD_STRIP);
        for (i = 0; i <= lados; i++) {
            float a = 2.0f * PI * (float)i / (float)lados;
            float nx = cosf(a), nz = sinf(a);
            glNormal3f(nx, 0.0f, nz);
            glVertex3f(raio * nx, 0.0f, raio * nz);
            glVertex3f(raio * nx, altura, raio * nz);
        }
        glEnd();
    } else {
        for (i = 0; i < lados; i++) {
            float a0 = 2.0f * PI * (float)i / (float)lados;
            float a1 = 2.0f * PI * (float)(i + 1) / (float)lados;
            float am = (a0 + a1) * 0.5f;
            glNormal3f(cosf(am), 0.0f, sinf(am));
            glBegin(GL_QUADS);
            glVertex3f(raio * cosf(a0), 0.0f, raio * sinf(a0));
            glVertex3f(raio * cosf(a0), altura, raio * sinf(a0));
            glVertex3f(raio * cosf(a1), altura, raio * sinf(a1));
            glVertex3f(raio * cosf(a1), 0.0f, raio * sinf(a1));
            glEnd();
        }
    }
}

void desenhaDemonstracao(void)
{
    const GLfloat especularColuna[] = { 0.90f, 0.90f, 0.90f, 1.0f };
    const GLfloat materialAmbiente[] = { 0.22f, 0.22f, 0.22f, 1.0f };
    const GLfloat materialDifuso[] = { 1.0f, 1.0f, 1.0f, 1.0f };

    const GLfloat emissaoAmarela[] = {0.75f,0.48f,0.08f,1.0f};
    const GLfloat semEmissao[] = {0,0,0,1};
    glDisable(GL_TEXTURE_2D);
    glEnable(GL_LIGHTING);
    glShadeModel(modoSombreamento);

    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, emissaoDemo ? emissaoAmarela : semEmissao);
    /* Cubo: normais constantes por face; FLAT e SMOOTH ficam iguais. */
    glPushMatrix();
    glTranslatef(-1.45f, 0.0f, 0.0f);
    glTranslatef(0.0f, 0.5f, 0.0f);
    glRotatef(anguloDemonstracao, 0.6f, 1.0f, 0.3f);
    glTranslatef(0.0f, -0.5f, 0.0f);
    glColor3f(0.85f, 0.38f, 0.20f);
    glutSolidCube(1.0);
    glPopMatrix();
    glMaterialfv(GL_FRONT_AND_BACK, GL_EMISSION, semEmissao);

    /* Coluna: normais por vértice em Gouraud, por face em FLAT. */
    glPushMatrix();
    glTranslatef(1.35f, 0.0f, 0.0f);
    glTranslatef(0.0f, 1.25f, 0.0f);
    glRotatef(anguloDemonstracao, 0.0f, 1.0f, 0.0f);
    glTranslatef(0.0f, -1.25f, 0.0f);
    glMaterialfv(GL_FRONT_AND_BACK, GL_AMBIENT, materialAmbiente);
    glMaterialfv(GL_FRONT_AND_BACK, GL_DIFFUSE, materialDifuso);
    glMaterialfv(GL_FRONT_AND_BACK, GL_SPECULAR, especularColuna);
    glMaterialf(GL_FRONT_AND_BACK, GL_SHININESS, 72.0f);
    glColor3f(0.20f, 0.68f, 0.82f);
    desenhaColunaDemonstracao(0.62f, 2.5f, 12);
    glPopMatrix();

    glEnable(GL_TEXTURE_2D);
}


/* ================================================================== */
/* TEXTURAS PROCEDURAIS E SHADERS GLSL                                */
/* ================================================================== */

static int texturaDoBloco(int tipo)
{
    switch (tipo) {
        case GRAMA: case TERRA: case PEDRA: case TRONCO:
        case FOLHA: case AREIA: case NEVE: case NUVEM:
        case ARENITO: case CACTO: case TABUAS: case TIJOLO:
        case ARGILA:
            return tipo;
        default: return -1;
    }
}

static void corBaseTextura(int tipo, int *r, int *g, int *b)
{
    switch (tipo) {
        case GRAMA: *r=75; *g=145; *b=48; break;
        case TERRA: *r=125; *g=78; *b=43; break;
        case PEDRA: *r=112; *g=116; *b=122; break;
        case TRONCO: *r=112; *g=72; *b=35; break;
        case FOLHA: *r=45; *g=112; *b=38; break;
        case AREIA: *r=218; *g=199; *b=135; break;
        case NEVE: *r=225; *g=238; *b=248; break;
        case ARENITO: *r=214; *g=196; *b=136; break;
        case CACTO: *r=78; *g=144; *b=60; break;
        case TABUAS: *r=170; *g=128; *b=78; break;
        case TIJOLO: *r=150; *g=70; *b=56; break;
        case ARGILA: *r=152; *g=94; *b=67; break;
        default: *r=220; *g=232; *b=240; break;
    }
}

static void inicializaTexturas(void)
{
    const int tipos[] = {GRAMA,TERRA,PEDRA,TRONCO,FOLHA,AREIA,NEVE,NUVEM,
                         ARENITO,CACTO,TABUAS,TIJOLO,ARGILA};
    unsigned char pixels[16*16*4];
    int t,x,y,k;
    for (t=0; t<(int)(sizeof(tipos)/sizeof(tipos[0])); ++t) {
        int tipo=tipos[t], br,bg,bb;
        corBaseTextura(tipo,&br,&bg,&bb);
        for (y=0; y<16; ++y) for (x=0; x<16; ++x) {
            int variacao=((x*17+y*29+tipo*13)%23)-11;
            if (tipo==TRONCO) variacao += ((x%4)==0 ? 18 : -3);
            if (tipo==GRAMA && y<4) variacao += 12;
            if (tipo==FOLHA && ((x+y)%5)==0) variacao -= 22;
            if (tipo==PEDRA && ((x*3+y*5)%11)==0) variacao -= 18;
            if (tipo==AREIA) variacao /= 2;
            if (tipo==NEVE || tipo==NUVEM) variacao /= 3;
            if (tipo==ARENITO) variacao = variacao/2 + ((y%8)==3 ? -20 : 0);
            if (tipo==CACTO) variacao += ((x%4)==2 ? -18 : 4);
            if (tipo==TABUAS) variacao += ((y%4)==3 ? -40 : 0);
            if (tipo==TIJOLO && ((y%4)==3 || ((x+((y/4)%2)*4)%8)==7))
                variacao = 70;              /* argamassa clara */
            if (tipo==ARGILA) variacao /= 3;
            k=(y*16+x)*4;
            pixels[k]=(unsigned char)fmaxf(0,fminf(255,br+variacao));
            pixels[k+1]=(unsigned char)fmaxf(0,fminf(255,bg+variacao));
            pixels[k+2]=(unsigned char)fmaxf(0,fminf(255,bb+variacao));
            /* Mascara alfa irregular para os vazados da folhagem. */
            pixels[k+3]=(unsigned char)(tipo==FOLHA &&
                (((x*7+y*11+tipo*3)%9)==0 || ((x+y*2)%13)==0) ? 0 : 255);
        }
        glGenTextures(1,&texturasBlocos[tipo]);
        glBindTexture(GL_TEXTURE_2D,texturasBlocos[tipo]);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MIN_FILTER,GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_MAG_FILTER,GL_NEAREST);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_S,GL_REPEAT);
        glTexParameteri(GL_TEXTURE_2D,GL_TEXTURE_WRAP_T,GL_REPEAT);
        glTexImage2D(GL_TEXTURE_2D,0,GL_RGBA,16,16,0,GL_RGBA,GL_UNSIGNED_BYTE,pixels);
    }
    glBindTexture(GL_TEXTURE_2D,0);
}

static GLuint compilaShader(GLenum tipo, const char *fonte)
{
    GLuint shader=glCreateShader(tipo);
    GLint sucesso=GL_FALSE, tamanhoLog=0;
    GLchar log[2048];
    glShaderSource(shader,1,&fonte,NULL);
    glCompileShader(shader);
    glGetShaderiv(shader,GL_COMPILE_STATUS,&sucesso);
    if (!sucesso) {
        glGetShaderInfoLog(shader,sizeof(log),&tamanhoLog,log);
        fprintf(stderr,"Erro ao compilar shader: %s\n",log);
        glDeleteShader(shader); return 0;
    }
    return shader;
}

static GLuint criaPrograma(const char *vert,const char *frag)
{
    GLuint vs=compilaShader(GL_VERTEX_SHADER,vert);
    GLuint fs=compilaShader(GL_FRAGMENT_SHADER,frag);
    GLuint programa; GLint sucesso=GL_FALSE, tamanhoLog=0; GLchar log[2048];
    if (!vs || !fs) { if(vs)glDeleteShader(vs); if(fs)glDeleteShader(fs); return 0; }
    programa=glCreateProgram(); glAttachShader(programa,vs); glAttachShader(programa,fs);
    glLinkProgram(programa); glGetProgramiv(programa,GL_LINK_STATUS,&sucesso);
    if (!sucesso) {
        glGetProgramInfoLog(programa,sizeof(log),&tamanhoLog,log);
        fprintf(stderr,"Erro ao vincular programa: %s\n",log);
        glDeleteProgram(programa); programa=0;
    }
    glDeleteShader(vs); glDeleteShader(fs); return programa;
}

static void inicializaShaders(void)
{
    const char *vertAgua=
        "#version 120\n"
        "uniform float uTempo; varying vec2 vUV; varying vec3 vNormal;\n"
        "void main(){ vec4 p=gl_Vertex; float a=p.x*2.2+uTempo*1.5;"
        " float b=p.z*2.8-uTempo*1.1; float o=sin(a)*0.07+cos(b)*0.05;"
        " float dx=0.154*cos(a); float dz=-0.14*sin(b); p.y+=o;"
        " vNormal=normalize(vec3(-dx,1.0,-dz));"
        " gl_Position=gl_ModelViewProjectionMatrix*p; vUV=gl_MultiTexCoord0.st; }\n";
    const char *fragAgua=
        "#version 120\n"
        "uniform float uTempo; uniform float uLuz; varying vec2 vUV; varying vec3 vNormal;"
        "void main(){ float b=0.5+0.5*sin(vUV.x*18.0+vUV.y*13.0+uTempo*2.0);"
        " vec3 c=mix(vec3(0.025,0.20,0.48),vec3(0.12,0.62,0.88),b);"
        " float d=0.45+0.55*max(dot(normalize(vNormal),normalize(vec3(0.3,0.8,0.4))),0.0);"
        " gl_FragColor=vec4(c*d*uLuz,0.62); }\n";
    const char *vertFogo=
        "#version 120\n varying vec2 vUV; void main(){"
        " vec4 olho=gl_ModelViewMatrix*gl_Vertex; gl_FogFragCoord=abs(olho.z);"
        " gl_Position=gl_ProjectionMatrix*olho; vUV=gl_MultiTexCoord0.st; }\n";
    const char *fragFogo=
        "#version 120\n uniform float uTempo; varying vec2 vUV; void main(){"
        " float s=0.08*sin(uTempo*5.0+vUV.y*8.0);"
        " float w=(0.48*(1.0-vUV.y)+0.04)*(1.0+s);"
        " float f=1.0-smoothstep(w*0.55,w,abs(vUV.x-0.5));"
        " float p=0.82+0.18*sin(uTempo*8.0+vUV.y*12.0);"
        " float a=f*(1.0-vUV.y)*p;"
        " a*=clamp((gl_Fog.end-gl_FogFragCoord)*gl_Fog.scale,0.0,1.0);"  /* some na neblina */
        " vec3 c=mix(vec3(1.0,0.08,0.01),vec3(1.0,0.88,0.12),1.0-vUV.y);"
        " gl_FragColor=vec4(c,a); }\n";
    /* Lava: a cor vem só do tempo e da posição no mundo, sem as luzes,
       por isso continua clara à noite. A posição é arredondada para a
       grade de 16 x 16 texels do bloco, para o brilho andar em pixels,
       como nas texturas do atlas. Soma de senos em direções diferentes
       e velocidades diferentes: manchas que se deslocam e se misturam.
       A neblina do pipeline fixo é refeita aqui (gl_Fog, linear), para a
       lava sumir na distância junto com o resto. */
    const char *vertLava=
        "#version 120\n varying vec3 vPos; void main(){ vPos=gl_Vertex.xyz;"
        " vec4 olho=gl_ModelViewMatrix*gl_Vertex; gl_FogFragCoord=length(olho.xyz);"
        " gl_Position=gl_ProjectionMatrix*olho; }\n";
    const char *fragLava=
        "#version 120\n uniform float uTempo; varying vec3 vPos; void main(){"
        " vec2 p=vPos.xz+vec2(vPos.y*0.7,-vPos.y*0.4);"
        " p=(floor(p*16.0)+0.5)/16.0;"
        " float n=sin(p.x*3.1+uTempo*0.9)*sin(p.y*2.7-uTempo*0.7)"
        "        +0.5*sin((p.x+p.y)*5.3+uTempo*1.7)"
        "        +0.25*sin(p.x*9.1-p.y*7.3+uTempo*2.3);"
        " n=n*0.33+0.5;"
        " vec3 c=mix(vec3(0.50,0.06,0.02),vec3(1.0,0.42,0.04),smoothstep(0.25,0.65,n));"
        " c=mix(c,vec3(1.0,0.88,0.35),smoothstep(0.78,0.97,n));"
        " float f=clamp((gl_Fog.end-gl_FogFragCoord)*gl_Fog.scale,0.0,1.0);"
        " gl_FragColor=vec4(mix(gl_Fog.color.rgb,c,f),1.0); }\n";
    /* Vento: o deslocamento é calculado no mundo (uMundo leva do olho ao
       mundo), para o balanço não girar junto com a câmera, e depende só
       da posição: dois vértices no mesmo lugar andam juntos, e as folhas
       vizinhas não se separam. A iluminação refaz a do pipeline fixo
       (por vértice, com a cor como material ambiente e difuso, a
       especular separada e as luzes ligadas em uLigada), e a neblina
       também, para as folhas não destoarem do resto. */
    const char *vertVento=
        "#version 120\n"
        "uniform float uTempo; uniform mat4 uMundo; uniform float uLigada[5];"
        " uniform float uIluminacao; varying vec2 vUV; varying vec4 vCor; varying vec3 vEsp;\n"
        "void main(){ vec4 olho=gl_ModelViewMatrix*gl_Vertex; vec3 w=(uMundo*olho).xyz;"
        " float peso=gl_MultiTexCoord1.x*(0.75+0.25*sin(uTempo*0.45+w.x*0.05));"
        " vec3 d=vec3(sin(uTempo*1.7+w.x*0.55+w.z*0.35)*0.07+sin(uTempo*3.3+w.z*1.1)*0.025,0.0,"
        "             cos(uTempo*1.3+w.z*0.5-w.x*0.2)*0.05);"
        " olho.xyz+=transpose(mat3(uMundo))*(d*peso);"
        " gl_Position=gl_ProjectionMatrix*olho; gl_FogFragCoord=abs(olho.z);"
        " vUV=gl_MultiTexCoord0.st; vEsp=vec3(0.0);"
        " if(uIluminacao<0.5){ vCor=gl_Color; return; }"
        " vec3 n=normalize(gl_NormalMatrix*gl_Normal); vec3 v=normalize(-olho.xyz);"
        " vec3 c=gl_FrontMaterial.emission.rgb+gl_LightModel.ambient.rgb*gl_Color.rgb;"
        " for(int i=0;i<5;i++){ if(uLigada[i]<0.5) continue;"
        "  vec4 p=gl_LightSource[i].position; vec3 l; float at=1.0;"
        "  if(p.w==0.0) l=normalize(p.xyz); else { vec3 dl=p.xyz-olho.xyz; float r=length(dl); l=dl/r;"
        "   at=1.0/(gl_LightSource[i].constantAttenuation+gl_LightSource[i].linearAttenuation*r"
        "          +gl_LightSource[i].quadraticAttenuation*r*r); }"
        "  float nl=max(dot(n,l),0.0);"
        "  c+=at*(gl_LightSource[i].ambient.rgb+nl*gl_LightSource[i].diffuse.rgb)*gl_Color.rgb;"
        "  if(nl>0.0) vEsp+=at*pow(max(dot(n,normalize(l+v)),0.0),gl_FrontMaterial.shininess)"
        "                  *gl_LightSource[i].specular.rgb*gl_FrontMaterial.specular.rgb; }"
        " vCor=vec4(clamp(c,0.0,1.0),gl_Color.a); }\n";
    const char *fragVento=
        "#version 120\n uniform sampler2D uAtlas; uniform float uNeblina;"
        " varying vec2 vUV; varying vec4 vCor; varying vec3 vEsp; void main(){"
        " vec4 c=texture2D(uAtlas,vUV)*vCor; if(c.a<=0.5) discard;"
        " c.rgb=clamp(c.rgb+vEsp,0.0,1.0);"
        " if(uNeblina>0.5){ float f=clamp((gl_Fog.end-gl_FogFragCoord)*gl_Fog.scale,0.0,1.0);"
        "  c.rgb=mix(gl_Fog.color.rgb,c.rgb,f); }"
        " gl_FragColor=c; }\n";
    programaAgua=criaPrograma(vertAgua,fragAgua);
    programaFogo=criaPrograma(vertFogo,fragFogo);
    programaVento=criaPrograma(vertVento,fragVento);
    /* Tela (efeito com o olho dentro da água ou da lava): cada pixel lê
       a imagem da cena um pouco deslocado por ondas que andam com o
       tempo (a onda), mistura a cor do líquido (a mistura) e escurece
       as bordas, mais longe do centro (a vinheta). */
    {
        const char *vertTela=
            "#version 120\n void main(){ gl_Position=gl_Vertex; }\n";
        const char *fragTela=
            "#version 120\n uniform sampler2D uImagem; uniform vec2 uTamanho;"
            " uniform float uTempo; uniform vec3 uCor; uniform float uMistura;"
            " uniform float uOnda; void main(){"
            " vec2 uv=gl_FragCoord.xy/uTamanho;"
            " vec2 d=vec2(sin(uv.y*22.0+uTempo*2.1)+0.5*sin(uv.y*41.0-uTempo*3.3),"
            "             cos(uv.x*18.0+uTempo*1.7)+0.5*cos(uv.x*37.0+uTempo*2.9));"
            " uv=clamp(uv+d*uOnda,vec2(0.001),vec2(0.999));"
            " vec3 c=texture2D(uImagem,uv).rgb;"
            " c=mix(c,c*uCor*1.6,uMistura)+uCor*uMistura*0.25;"
            " vec2 m=gl_FragCoord.xy/uTamanho-0.5;"
            " c*=1.0-smoothstep(0.30,0.80,length(m))*0.65;"
            " gl_FragColor=vec4(c,1.0); }\n";
        programaTela=criaPrograma(vertTela,fragTela);
        if (programaTela) {
            telaTempoLoc=glGetUniformLocation(programaTela,"uTempo");
            telaTamanhoLoc=glGetUniformLocation(programaTela,"uTamanho");
            telaCorLoc=glGetUniformLocation(programaTela,"uCor");
            telaMisturaLoc=glGetUniformLocation(programaTela,"uMistura");
            telaOndaLoc=glGetUniformLocation(programaTela,"uOnda");
            telaImagemLoc=glGetUniformLocation(programaTela,"uImagem");
        } else fprintf(stderr,"Aviso: efeito embaixo da agua indisponivel.\n");
    }
    if (programaVento) {
        ventoTempoLoc=glGetUniformLocation(programaVento,"uTempo");
        ventoMundoLoc=glGetUniformLocation(programaVento,"uMundo");
        ventoLigadaLoc=glGetUniformLocation(programaVento,"uLigada");
        ventoIluminacaoLoc=glGetUniformLocation(programaVento,"uIluminacao");
        ventoNeblinaLoc=glGetUniformLocation(programaVento,"uNeblina");
        ventoAtlasLoc=glGetUniformLocation(programaVento,"uAtlas");
    } else fprintf(stderr,"Aviso: shader do vento indisponivel; folhas paradas.\n");
    programaLava=criaPrograma(vertLava,fragLava);
    if (programaLava) tempoLavaLoc=glGetUniformLocation(programaLava,"uTempo");
    else fprintf(stderr,"Aviso: shader da lava indisponivel; lava sem animacao.\n");
    if (programaAgua && programaFogo) {
        tempoAguaLoc=glGetUniformLocation(programaAgua,"uTempo");
        luzAguaLoc=glGetUniformLocation(programaAgua,"uLuz");
        tempoFogoLoc=glGetUniformLocation(programaFogo,"uTempo");
        shadersDisponiveis=1;
        printf("Shaders de agua e fogo compilados com sucesso.\n");
    } else fprintf(stderr,"Aviso: nao foi possivel iniciar todos os shaders.\n");
}

static void desenhaAgua(void)
{
    int k;
    float tempo=glutGet(GLUT_ELAPSED_TIME)/1000.0f;
    if (!shadersDisponiveis || !programaAgua) return;
    glUseProgram(programaAgua); glUniform1f(tempoAguaLoc,tempo);
    glUniform1f(luzAguaLoc,brilhoDoCeu);
    glDisable(GL_LIGHTING); glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA,GL_ONE_MINUS_SRC_ALPHA); glDepthMask(GL_FALSE);
    /* só a superfície, em cada pedaço ativo (ver superficieAguaDoPedaco) */
    for(k=0;k<MAX_PEDACOS;k++) if(pedacos[k].ativo) {
#if USA_LISTAS
        if(pedacos[k].sujo) gravaListas(&pedacos[k]);
        glCallList(pedacos[k].listas + 2);
#else
        superficieAguaDoPedaco(&pedacos[k]);
#endif
    }
    glDepthMask(GL_TRUE); glDisable(GL_BLEND); glUseProgram(0); glEnable(GL_LIGHTING);
}

/* Liga o programa do vento para a passada de recorte (desenhaOpacos).
   A matriz do modelo e da vista, neste ponto, é só a da câmera: a
   inversa dela leva do olho ao mundo. Como a câmera só gira e anda, a
   inversa é a rotação transposta e a translação desfeita. */
static void ligaVento(void)
{
    GLfloat v[16], m[16], ligada[5];
    int i, j;

    if (!ventoNasPlantas || !programaVento) return;
    glGetFloatv(GL_MODELVIEW_MATRIX, v);
    for (i = 0; i < 3; i++)
        for (j = 0; j < 3; j++) m[j * 4 + i] = v[i * 4 + j];  /* transposta */
    for (i = 0; i < 3; i++)
        m[12 + i] = -(m[i] * v[12] + m[4 + i] * v[13] + m[8 + i] * v[14]);
    m[3] = m[7] = m[11] = 0.0f; m[15] = 1.0f;
    for (i = 0; i < 5; i++) ligada[i] = glIsEnabled(GL_LIGHT0 + i) ? 1.0f : 0.0f;

    glUseProgram(programaVento);
    glUniform1f(ventoTempoLoc, glutGet(GLUT_ELAPSED_TIME) / 1000.0f);
    glUniformMatrix4fv(ventoMundoLoc, 1, GL_FALSE, m);
    glUniform1fv(ventoLigadaLoc, 5, ligada);
    glUniform1f(ventoIluminacaoLoc, glIsEnabled(GL_LIGHTING) ? 1.0f : 0.0f);
    glUniform1f(ventoNeblinaLoc, glIsEnabled(GL_FOG) ? 1.0f : 0.0f);
    glUniform1i(ventoAtlasLoc, 0);
}

static void desligaVento(void)
{
    if (programaVento) glUseProgram(0);
}

/* Faces da lava, com o programa da lava. A lava é opaca: escreve na
   profundidade como os outros blocos, então a ordem não importa. */
static void desenhaLava(void)
{
    int k;
    if (!programaLava) return;              /* sem shader: vai na lista opaca */
    glUseProgram(programaLava);
    glUniform1f(tempoLavaLoc, glutGet(GLUT_ELAPSED_TIME) / 1000.0f);
    for (k = 0; k < MAX_PEDACOS; k++) if (pedacos[k].ativo) {
#if USA_LISTAS
        if (pedacos[k].sujo) gravaListas(&pedacos[k]);
        glCallList(pedacos[k].listas + 3);
#else
        lavaDoPedaco(&pedacos[k]);
#endif
    }
    glUseProgram(0);
}

static void desenhaFogo(void)
{
    float tempo=glutGet(GLUT_ELAPSED_TIME)/1000.0f;
    float x=10.5f,y=(float)alturaDoTerreno(10,10)+1.0f,z=10.5f;
    int plano;
    if(!shadersDisponiveis || !programaFogo) return;
    glUseProgram(programaFogo); glUniform1f(tempoFogoLoc,tempo);
    glDisable(GL_LIGHTING); glEnable(GL_BLEND); glBlendFunc(GL_SRC_ALPHA,GL_ONE);
    glDisable(GL_CULL_FACE); glDepthMask(GL_FALSE); glColor4f(1,1,1,1);
    glPushMatrix(); glTranslatef(x,y,z);
    for(plano=0;plano<2;plano++) {
        glPushMatrix(); glRotatef(plano*90.0f,0,1,0); glBegin(GL_QUADS);
        glTexCoord2f(0,0); glVertex3f(-0.42f,0,0);
        glTexCoord2f(1,0); glVertex3f(0.42f,0,0);
        glTexCoord2f(1,1); glVertex3f(0.42f,1.65f,0);
        glTexCoord2f(0,1); glVertex3f(-0.42f,1.65f,0);
        glEnd(); glPopMatrix();
    }
    glPopMatrix(); glDepthMask(GL_TRUE); glDisable(GL_BLEND);
    glEnable(GL_CULL_FACE); glUseProgram(0); glEnable(GL_LIGHTING);
}

/* ================================================================== */
/* MUNDO                                                              */
/*                                                                    */
/* O cenário: cores e desenho dos blocos, o mapa de alturas, a matriz */
/* 3D do mundo e a construção do terreno, da árvore e das nuvens. A   */
/* casinha de vidro e o desenho da cena em três passadas ficam em     */
/* TEXTURAS E TRANSPARÊNCIA.                                          */
/* ================================================================== */


/* ------------------------------------------------------------------ */
/* Cores sólidas: só para o que não tem textura (nuvem e as partes do */
/* personagem). Escolhe a cor de UMA face a partir de:                */
/*   tipo    qual peça é, define a cor base                           */
/*   brilho  parâmetro mantido por compatibilidade com a função antiga */
/*   tom     pequena variação entre blocos vizinhos (xadrez), para    */
/*           dar para enxergar os blocos de uma nuvem                 */
/* A iluminação real substitui o antigo brilho manual por face.       */
/* ------------------------------------------------------------------ */

void corDaFace(int tipo, float brilho, float tom)
{
    float r, g, b;                          /* vermelho, verde, azul, de 0 a 1 */

    switch (tipo) {
        case NUVEM:   r = 1.00f; g = 1.00f; b = 1.00f; break;
        case PELE:    r = 0.80f; g = 0.60f; b = 0.47f; break;   /* personagem: */
        case CABELO:  r = 0.30f; g = 0.20f; b = 0.12f; break;
        case CAMISA:  r = 0.00f; g = 0.62f; b = 0.66f; break;
        case CALCA:   r = 0.22f; g = 0.22f; b = 0.55f; break;
        case SAPATO:  r = 0.35f; g = 0.35f; b = 0.35f; break;
        case OLHO_BRANCO: r = 0.95f; g = 0.95f; b = 0.95f; break;
        case OLHO:    r = 0.30f; g = 0.25f; b = 0.65f; break;
        case ZUMBI_PELE:   r = 0.30f; g = 0.55f; b = 0.25f; break;  /* inimigo: */
        case ZUMBI_CAMISA: r = 0.15f; g = 0.35f; b = 0.45f; break;
        case ZUMBI_CALCA:  r = 0.25f; g = 0.20f; b = 0.45f; break;
        case ZUMBI_DANO:   r = 0.90f; g = 0.15f; b = 0.15f; break;
        case ESQUELETO_OSSO:   r = 0.86f; g = 0.85f; b = 0.80f; break;
        case ESQUELETO_SOMBRA: r = 0.30f; g = 0.30f; b = 0.30f; break;
        case ARCO:             r = 0.45f; g = 0.30f; b = 0.15f; break;
        case CREEPER_PELE:     r = 0.36f; g = 0.72f; b = 0.30f; break;
        case CREEPER_ROSTO:    r = 0.05f; g = 0.10f; b = 0.05f; break;
        case CREEPER_PAVIO:    r = 0.95f; g = 0.95f; b = 0.95f; break;
        case FLECHA_HASTE:     r = 0.55f; g = 0.40f; b = 0.22f; break;
        case FLECHA_PENA:      r = 0.92f; g = 0.92f; b = 0.92f; break;
        default:    r = 1.00f; g = 0.00f; b = 1.00f; break;   /* rosa = tipo desconhecido */
    }

    (void)brilho; /* a iluminação real substitui o brilho manual por face */
    glColor3f(r * tom, g * tom, b * tom);
}

/* ------------------------------------------------------------------ */
/* Um bloco: cubo de lado 1, do canto (0,0,0) ao canto (1,1,1).       */
/* São 6 faces, cada uma um GL_QUADS de 4 vértices, descritas na      */
/* tabela abaixo. Os vértices de cada face estão em sentido           */
/* anti-horário quando vistos de fora do cubo, começando pelo canto   */
/* de baixo à esquerda. É assim que o OpenGL sabe qual lado da face é */
/* a frente, e o GL_CULL_FACE pode pular as faces viradas de costas   */
/* para a câmera (semanas 2 e 3).                                     */
/*                                                                    */
/* faces diz quais faces desenhar (soma de bits FACE_): blocoEm()     */
/* pula as que um vizinho esconde; o personagem pede TODAS_FACES.     */
/*                                                                    */
/* Iluminação: cada face informa sua normal geométrica. O pipeline    */
/* fixo calcula a intensidade a partir da normal e da fonte de luz.   */
/*                                                                    */
/* Textura: antes de cada glVertex3f vai um glTexCoord2f, com o canto */
/* correspondente da célula da face. A coordenada de textura é estado */
/* corrente aplicado ao próximo vértice, como a cor. Com GL_MODULATE, */
/* cor final = texel x cor iluminada do vértice. O vértice recebe    */
/* branco para preservar a cor original do atlas sob a iluminação.   */
/* A primeira linha do arquivo de imagem corresponde a t = 0, então o */
/* alto da célula é t0 e o pé é t0 + lado: invertido em relação ao y  */
/* da face (t' = 1 - t). Sem isso a grama ficaria embaixo da lateral. */
/* ------------------------------------------------------------------ */

static const int bitDaFace[6] = {
    FACE_FRENTE, FACE_TRAS, FACE_DIREITA, FACE_ESQUERDA, FACE_TOPO, FACE_BASE
};

static const float normaisDaFace[6][3] = {
    { 0.0f, 0.0f, 1.0f },   /* frente */
    { 0.0f, 0.0f,-1.0f },   /* trás */
    { 1.0f, 0.0f, 0.0f },   /* direita */
    {-1.0f, 0.0f, 0.0f },   /* esquerda */
    { 0.0f, 1.0f, 0.0f },   /* topo */
    { 0.0f,-1.0f, 0.0f }    /* base */
};

static const float verticesDaFace[6][4][3] = {
    { {0,0,1}, {1,0,1}, {1,1,1}, {0,1,1} },     /* frente (z = 1) */
    { {1,0,0}, {0,0,0}, {0,1,0}, {1,1,0} },     /* trás (z = 0) */
    { {1,0,1}, {1,0,0}, {1,1,0}, {1,1,1} },     /* direita (x = 1) */
    { {0,0,0}, {0,0,1}, {0,1,1}, {0,1,0} },     /* esquerda (x = 0) */
    { {0,1,1}, {1,1,1}, {1,1,0}, {0,1,0} },     /* topo (y = 1) */
    { {0,0,0}, {1,0,0}, {1,0,1}, {0,0,1} },     /* base (y = 0) */
};

/* Estado de um tipo de bloco: material e textura. Separado das faces
   para que o desenho de um pedaço (gravaListas) troque de estado uma
   vez por TIPO, e não uma vez por bloco. */
static void estadoDoBloco(int tipo)
{
    int tipoProcedural = usaTexturasProcedurais ? texturaDoBloco(tipo) : -1;
    int texturizado = (tipoProcedural >= 0) ||
                      (celulaDaFace(tipo, FACE_TOPO) != SEM_TEXTURA);

    aplicaMaterial(tipo);
    if (tipoProcedural >= 0) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, texturasBlocos[tipoProcedural]);
    } else if (texturizado) {
        glEnable(GL_TEXTURE_2D);
        glBindTexture(GL_TEXTURE_2D, atlas);
    } else glDisable(GL_TEXTURE_2D);
}

/* As faces pedidas do cubo, deslocado de (ox, oy, oz). Só vértices:
   precisa estar entre glBegin(GL_QUADS) e glEnd. */
static void facesDoBloco(int tipo, float tom, int faces,
                         float ox, float oy, float oz)
{
    int tipoProcedural = usaTexturasProcedurais ? texturaDoBloco(tipo) : -1;
    int texturizado = (tipoProcedural >= 0) ||
                      (celulaDaFace(tipo, FACE_TOPO) != SEM_TEXTURA);
    int f, v;

    for (f = 0; f < 6; f++) {
        if (!(faces & bitDaFace[f])) continue;
        glNormal3f(normaisDaFace[f][0], normaisDaFace[f][1],
                   normaisDaFace[f][2]);

        if (texturizado) {
            float s[4], t[4];
            if (tipoProcedural >= 0) {
                s[0]=0; s[1]=1; s[2]=1; s[3]=0;
                t[0]=1; t[1]=1; t[2]=0; t[3]=0;
            } else {
                float s0, t0, lado;
                coordenadasDaCelula(celulaDaFace(tipo, bitDaFace[f]), &s0, &t0, &lado);
                s[0]=s0; s[1]=s0+lado; s[2]=s0+lado; s[3]=s0;
                t[0]=t0+lado; t[1]=t0+lado; t[2]=t0; t[3]=t0;
            }
            glColor3f(1.0f, 1.0f, 1.0f);
            for (v = 0; v < 4; v++) {
                glTexCoord2f(s[v], t[v]);
                glVertex3f(ox + verticesDaFace[f][v][0], oy + verticesDaFace[f][v][1],
                           oz + verticesDaFace[f][v][2]);
            }
        } else {
            corDaFace(tipo, 1.0f, tom);
            for (v = 0; v < 4; v++)
                glVertex3f(ox + verticesDaFace[f][v][0], oy + verticesDaFace[f][v][1],
                           oz + verticesDaFace[f][v][2]);
        }
    }
}

/* ------------------------------------------------------------------ */
/* Lanterna: em vez do cubo inteiro, três peças empilhadas, medidas   */
/* em 1/16 de bloco (o tamanho de um texel do atlas):                 */
/*                                                                    */
/*   alça    dois planos cruzados de 3 x 2, com o meio vazado         */
/*   tampa   caixa de 4 x 2 x 4                                       */
/*   corpo   caixa de 6 x 7 x 6, apoiada no chão                      */
/*                                                                    */
/* Cada face recebe só o retalho da célula CEL_LANTERNA que tem o     */
/* tamanho dela, texel por texel (ver o desenho da célula):           */
/*                                                                    */
/*   retalho           x, y na célula   largura x altura              */
/*   lado do corpo     0, 0             6 x 7                         */
/*   topo do corpo     0, 9             6 x 6                         */
/*   lado da tampa     6, 0             4 x 2                         */
/*   topo da tampa     6, 2             4 x 4                         */
/*   alça              11, 0            3 x 2                         */
/* ------------------------------------------------------------------ */

/* coordenada de textura do texel p (0..16) da célula, em s ou em t */
static float texelDaLanterna(float inicio, float p)
{
    return inicio + p * (1.0f / CELULAS_POR_LADO) / TAMANHO_CELULA;
}

/* caixa de (x0, y0, z0) a (x1, y1, z1), em 1/16; o retalho lado vai nas
   quatro laterais e o retalho topo no topo e na base (u, v, largura e
   altura, em texels) */
static void caixaDaLanterna(float x0, float y0, float z0, float x1, float y1, float z1,
                            const float lado[4], const float topo[4])
{
    float s0, t0, l;
    int f, v;

    coordenadasDaCelula(CEL_LANTERNA, &s0, &t0, &l);
    for (f = 0; f < 6; f++) {
        const float *r = f < 4 ? lado : topo;
        float u0 = texelDaLanterna(s0, r[0]), u1 = texelDaLanterna(s0, r[0] + r[2]);
        float vc = texelDaLanterna(t0, r[1]), vb = texelDaLanterna(t0, r[1] + r[3]);
        const float s[4] = { u0, u1, u1, u0 }, t[4] = { vb, vb, vc, vc };

        glNormal3f(normaisDaFace[f][0], normaisDaFace[f][1], normaisDaFace[f][2]);
        for (v = 0; v < 4; v++) {
            glTexCoord2f(s[v], t[v]);
            glVertex3f((x0 + verticesDaFace[f][v][0] * (x1 - x0)) / 16.0f,
                       (y0 + verticesDaFace[f][v][1] * (y1 - y0)) / 16.0f,
                       (z0 + verticesDaFace[f][v][2] * (z1 - z0)) / 16.0f);
        }
    }
}

void desenhaLanterna(float x, float y, float z)
{
    static const float ladoCorpo[4] = { 0, 0, 6, 7 }, topoCorpo[4] = { 0, 9, 6, 6 };
    static const float ladoTampa[4] = { 6, 0, 4, 2 }, topoTampa[4] = { 6, 2, 4, 4 };
    float s0, t0, l, u0, u1, vc, vb;
    int plano;

    aplicaMaterial(LANTERNA);               /* com emissão: acesa no escuro */
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, atlas);    /* também com a tecla X */
    glColor3f(1.0f, 1.0f, 1.0f);

    glPushMatrix();
    glTranslatef(x, y, z);
    glBegin(GL_QUADS);
    caixaDaLanterna(5, 0, 5, 11, 7, 11, ladoCorpo, topoCorpo);
    caixaDaLanterna(6, 7, 6, 10, 9, 10, ladoTampa, topoTampa);
    glEnd();

    /* alça: planos cruzados, vistos dos dois lados */
    coordenadasDaCelula(CEL_LANTERNA, &s0, &t0, &l);
    u0 = texelDaLanterna(s0, 11); u1 = texelDaLanterna(s0, 14);
    vc = texelDaLanterna(t0, 0);  vb = texelDaLanterna(t0, 2);
    glDisable(GL_CULL_FACE);
    glNormal3f(0.0f, 1.0f, 0.0f);
    for (plano = 0; plano < 2; plano++) {
        glPushMatrix();
        glTranslatef(0.5f, 0.0f, 0.5f);
        glRotatef(45.0f + 90.0f * plano, 0.0f, 1.0f, 0.0f);
        glBegin(GL_QUADS);
        glTexCoord2f(u0, vb); glVertex3f(-1.5f / 16.0f,  9.0f / 16.0f, 0.0f);
        glTexCoord2f(u1, vb); glVertex3f( 1.5f / 16.0f,  9.0f / 16.0f, 0.0f);
        glTexCoord2f(u1, vc); glVertex3f( 1.5f / 16.0f, 11.0f / 16.0f, 0.0f);
        glTexCoord2f(u0, vc); glVertex3f(-1.5f / 16.0f, 11.0f / 16.0f, 0.0f);
        glEnd();
        glPopMatrix();
    }
    glEnable(GL_CULL_FACE);
    glPopMatrix();

    aplicaMaterial(VAZIO);                  /* sem emissão no que vem depois */
}

void desenhaBloco(int tipo, float tom, int faces)
{
    if (tipo == LANTERNA) {                 /* itens, barra e blocoEm */
        desenhaLanterna(0.0f, 0.0f, 0.0f);
        return;
    }
    estadoDoBloco(tipo);

    glBegin(GL_QUADS);
    facesDoBloco(tipo, tom, faces, 0.0f, 0.0f, 0.0f);   /* a normal é estado
                                                           corrente: vale para
                                                           os 4 vértices */
    glEnd();
}


/* ------------------------------------------------------------------ */
/* Instância (semana 3): desenha um bloco do tipo pedido na posição   */
/* (x, y, z) do mundo. Todos os blocos da cena acabam aqui.           */
/*                                                                    */
/*   glPushMatrix   guarda a transformação atual                      */
/*   glTranslatef   desloca a origem para (x, y, z)                   */
/*   desenhaBloco   desenha o cubo de sempre, agora na nova origem    */
/*   glPopMatrix    desfaz o deslocamento, para o próximo bloco       */
/*                  partir do mesmo ponto                             */
/*                                                                    */
/* Como o cubo tem lado 1 e as posições são inteiras, cada bloco      */
/* termina exatamente onde o vizinho começa: eles se encaixam numa    */
/* grade, sem buracos.                                                */
/* ------------------------------------------------------------------ */

void blocoEm(int tipo, int x, int y, int z)
{
    /* soma par: tom normal; soma ímpar: um pouco mais escuro (xadrez).
       Só vale para o que tem cor sólida: a textura já mostra onde cada
       bloco termina */
    float tom = (((x + y + z) & 1) == 0) ? 1.0f : 0.92f;   /* & 1: vale também
                                                              para negativos */
    int faces = facesVisiveis(x, y, z);     /* sem as que um vizinho esconde */

    if (faces == 0) return;                 /* bloco enterrado: nada a desenhar */

    glPushMatrix();
    glTranslatef((float)x, (float)y, (float)z);
    desenhaBloco(tipo, tom, faces);
    glPopMatrix();
}

/* ================================================================== */
/* GERAÇÃO PROCEDURAL (semana 12)                                     */
/*                                                                    */
/* O terreno não é mais uma tabela escrita à mão: a altura de cada    */
/* coluna é calculada por uma função, altura = f(x, z), a partir de   */
/* uma SEMENTE. O mundo não fica guardado em lugar nenhum; cada       */
/* região é recalculada quando é preciso, e sai igual porque a        */
/* função é determinística: mesma semente, mesmo mundo.               */
/*                                                                    */
/*   semente -> espalha -> ruidoValor -> ruidoOitavas                 */
/*           -> alturaDoTerreno -> colunaEm                           */
/*                                                                    */
/* Por que não rand(): o valor do rand() depende de quantas vezes ele */
/* já foi chamado. Gerando as regiões A e B na ordem A, B, a região B */
/* recebe outros números que na ordem B, A; com pedaços gerados       */
/* conforme o jogador anda, o mundo mudaria a cada partida. A função  */
/* de espalhamento (hash) depende só da posição e da semente.         */
/*                                                                    */
/* Sozinho, o hash ainda é ruído branco (espetos): resolve a ORDEM,   */
/* não a SUAVIDADE. A suavidade vem do ruído de valor, e o detalhe    */
/* das oitavas.                                                       */
/* ================================================================== */

unsigned int semente = SEMENTE_PADRAO;  /* lida de argv em main */

/* ------------------------------------------------------------------ */
/* Função de espalhamento: um número "com cara de aleatório" em       */
/* [0, 1) para a coluna (x, z) e a semente.                           */
/*                                                                    */
/*   - determinística: a mesma entrada dá sempre a mesma saída, em    */
/*     qualquer ordem, ao contrário do rand();                        */
/*   - colunas vizinhas dão saídas sem relação entre si;              */
/*   - não guarda estado.                                             */
/*                                                                    */
/* Multiplica as coordenadas por constantes ímpares grandes e         */
/* embaralha os bits com deslocamentos e XOR. O canal separa usos     */
/* independentes: CANAL_TERRENO e CANAL_VEGETACAO dão sorteios        */
/* diferentes na mesma coluna, e a árvore não fica presa ao relevo.   */
/* ------------------------------------------------------------------ */

float espalha(int x, int z, unsigned int canal)
{
    unsigned int h = (unsigned int)x * 374761393u
                   + (unsigned int)z * 668265263u
                   + (semente + canal * 1013904223u) * 2246822519u;

    h = (h ^ (h >> 13)) * 1274126177u;
    h ^= h >> 16;
    return (h & 0xFFFFFF) / 16777216.0f;    /* 24 bits -> [0, 1) */
}

/* ------------------------------------------------------------------ */
/* Ruído de valor 2D: contínuo, sem espetos.                          */
/* Cada vértice inteiro da grade recebe um valor do espalhamento. Um  */
/* ponto dentro de uma célula usa os 4 vértices em volta:             */
/*                                                                    */
/*      v01 ---------- v11      (z0 + 1)                              */
/*       |      .p      |       interpola em x embaixo (v00 -> v10)   */
/*       |              |       e em cima (v01 -> v11); depois        */
/*      v00 ---------- v10      (z0)  interpola os dois em z          */
/*     (x0)         (x0 + 1)                                          */
/*                                                                    */
/* É a interpolação bilinear da rasterização (semana 2). O parâmetro  */
/* passa antes pela curva de suavização suave(t) = 3t^2 - 2t^3, a     */
/* mesma que o céu já usava: inclinação zero nas pontas, sem quinas   */
/* nos vértices. floorf, e não (int), acha a célula: (int)(-0.5) dá   */
/* 0, floorf dá -1. O ruído de Perlin trocaria só esta função.        */
/* ------------------------------------------------------------------ */

float ruidoValorCanal(float x, float z, unsigned int canal)
{
    float fx = floorf(x), fz = floorf(z);
    int   x0 = (int)fx, z0 = (int)fz;
    float tx = suave(x - fx), tz = suave(z - fz);

    float v00 = espalha(x0,     z0,     canal);
    float v10 = espalha(x0 + 1, z0,     canal);
    float v01 = espalha(x0,     z0 + 1, canal);
    float v11 = espalha(x0 + 1, z0 + 1, canal);

    float baixo = v00 + tx * (v10 - v00);
    float cima  = v01 + tx * (v11 - v01);
    return baixo + tz * (cima - baixo);
}

/* o ruído do relevo; o dos biomas usa outro canal (biomaEm) */
float ruidoValor(float x, float z)
{
    return ruidoValorCanal(x, z, CANAL_TERRENO);
}

/* ------------------------------------------------------------------ */
/* Oitavas: soma de OITAVAS camadas de ruído de valor. Cada camada    */
/* multiplica a frequência por LACUNARIDADE e a amplitude por         */
/* PERSISTENCIA. As primeiras fazem montanhas e vales; as últimas,    */
/* as irregularidades. Com os valores padrão:                         */
/*                                                                    */
/*   oitava   frequência   amplitude                                  */
/*     1          1          1                                        */
/*     2          2          0,5                                      */
/*     3          4          0,25                                     */
/*     4          8          0,125      soma das amplitudes: 1,875    */
/*                                                                    */
/* O total é dividido pela soma das amplitudes para voltar a [0, 1].  */
/* Cada oitava é deslocada um pouco, para que os vértices das grades  */
/* não coincidam na origem.                                           */
/* ------------------------------------------------------------------ */

float ruidoOitavas(float x, float z)
{
    float total = 0.0f, soma = 0.0f;
    float frequencia = 1.0f, amplitude = 1.0f;
    int o;

    for (o = 0; o < OITAVAS; o++) {
        total += amplitude * ruidoValor(x * frequencia + o * 31.7f,
                                        z * frequencia + o * 47.3f);
        soma  += amplitude;
        frequencia *= LACUNARIDADE;
        amplitude  *= PERSISTENCIA;
    }
    return total / soma;
}

/* ------------------------------------------------------------------ */
/* Mapa de altura: a altura da coluna (x, z), em coordenadas de MUNDO.*/
/*                                                                    */
/*   altura = ALTURA_BASE + AMPLITUDE * ruido(x * FREQ, z * FREQ)     */
/*                                                                    */
/* com o ruído levado de [0, 1] para [-1, 1]. FREQUENCIA pequena      */
/* "estica" o ruído: com 0,03, uma célula da grade vira cerca de 33   */
/* blocos. O resultado é limitado para caber a árvore mais alta.      */
/* ------------------------------------------------------------------ */

int alturaDoTerreno(int x, int z)
{
    float r;
    int h;

#if DEMO_PCG_LOCAL
    /* DEFEITO: o ruído recebe a posição DENTRO do pedaço (0..15), e
       todos os pedaços saem iguais. O certo é usar sempre a de mundo. */
    x = localDe(x);
    z = localDe(z);
#endif

    /* (float): -DFREQUENCIA=0.06 chega como double; a conta fica em
       float, como no valor padrão. */
    r = ruidoOitavas(x * (float)(FREQUENCIA),
                     z * (float)(FREQUENCIA));                 /* 0..1 */
    h = ALTURA_BASE + (int)floorf(AMPLITUDE * (r - 0.5f) * 2.0f + 0.5f);

    if (h < 1) h = 1;
    if (h > ALTURA_MUNDO - 10) h = ALTURA_MUNDO - 10;   /* cabe a árvore */
    return h;
}

/* ------------------------------------------------------------------ */
/* Uma coluna do terreno na posição (x, z) do mundo.                  */
/* Calcula a altura h e coloca blocos de y = 0 até o topo. Para cada  */
/* andar y, a sequência de if escolhe o tipo comparando y com h:      */
/*                                                                    */
/*   y > h, até NIVEL_AGUA            AGUA   lagos e mar: onde o      */
/*                                           terreno fica abaixo do   */
/*                                           nível do mar             */
/*   h <= NIVEL_AGUA + FAIXA_AREIA                                    */
/*   e y >= h - 2                     AREIA  margens e fundo          */
/*   y == h e h >= NIVEL_NEVE         NEVE   picos                    */
/*   y == h                           GRAMA  o topo das demais        */
/*   y >= h - 3                       TERRA  algumas camadas          */
/*   o resto, mais embaixo            PEDRA                           */
/*                                                                    */
/* No deserto (biomaEm) a sequência é outra, sem grama nem neve:      */
/*                                                                    */
/*   y > h, até NIVEL_AGUA            AGUA     oásis                  */
/*   y >= h - 2                       AREIA    três camadas           */
/*   y >= h - 6                       ARENITO  a areia compactada     */
/*   o resto                          PEDRA                           */
/*                                                                    */
/* A ordem dos if importa: o primeiro que for verdadeiro decide. Por  */
/* isso a NEVE vem antes da GRAMA; se viesse depois, nunca seria      */
/* escolhida, porque o topo já teria virado grama.                    */
/* ------------------------------------------------------------------ */

void colunaEm(int x, int z)
{
#if DEMO_PCG_RAND
    /* DEFEITO: cada coluna sorteada sozinha, com rand(). Ruído branco:
       espetos; e, como depende da ordem das chamadas, o terreno muda
       quando o pedaço é descartado e gerado de novo. */
    int h = ALTURA_BASE - (int)AMPLITUDE / 2 + rand() % (int)AMPLITUDE;
#else
    int h = alturaDoTerreno(x, z);
#endif
    int y;

    if (biomaEm(x, z) == BIOMA_DESERTO) {
        for (y = 0; y <= h || y <= NIVEL_AGUA; y++) {
            if (y > h)            colocaBloco(AGUA,    x, y, z);
            else if (y >= h - 2)  colocaBloco(AREIA,   x, y, z);
            else if (y >= h - 6)  colocaBloco(ARENITO, x, y, z);
            else                  colocaBloco(PEDRA,   x, y, z);
        }
        return;
    }

    /* sobe até o topo da coluna, ou até o nível da água se ela for mais
       baixa, para preencher lagos e mar */
    for (y = 0; y <= h || y <= NIVEL_AGUA; y++) {
        if (y > h)                                colocaBloco(AGUA,  x, y, z);
        else if (h <= NIVEL_AGUA + FAIXA_AREIA &&
                 y >= h - 2)                      colocaBloco(AREIA, x, y, z);
        else if (y == h && h >= NIVEL_NEVE)       colocaBloco(NEVE,  x, y, z);
        else if (y == h)                          colocaBloco(GRAMA, x, y, z);
        else if (y >= h - 3)                      colocaBloco(TERRA, x, y, z);
        else                                      colocaBloco(PEDRA, x, y, z);
    }
}

/* ------------------------------------------------------------------ */
/* Bioma da coluna (x, z): um ruído de valor de duas oitavas no canal */
/* CANAL_BIOMA, com frequência bem menor que a do relevo. Assim cada  */
/* bioma ocupa uma região grande e contínua, e não colunas soltas. Os */
/* valores acima de LIMIAR_DESERTO são deserto.                       */
/*                                                                    */
/* O relevo não muda com o bioma; muda só o que cobre a coluna        */
/* (colunaEm) e o que nasce nela (vegetacaoEm). DESLOCA_BIOMA_X move  */
/* o mapa de biomas para o lado, para a semente padrão começar no     */
/* campo com o deserto à vista.                                       */
/* ------------------------------------------------------------------ */

int biomaEm(int x, int z)
{
    float bx = (x + DESLOCA_BIOMA_X) * FREQUENCIA_BIOMA;
    float bz = z * FREQUENCIA_BIOMA;
    float r = (ruidoValorCanal(bx, bz, CANAL_BIOMA) +
               0.5f * ruidoValorCanal(bx * 2.0f + 31.7f, bz * 2.0f + 47.3f,
                                      CANAL_BIOMA)) / 1.5f;

    return r > LIMIAR_DESERTO ? BIOMA_DESERTO : BIOMA_CAMPO;
}

/* ------------------------------------------------------------------ */
/* Ruínas. O mundo é dividido em regiões de LADO_REGIAO_RUINA x       */
/* LADO_REGIAO_RUINA colunas; cada região sorteia (pelo espalhamento, */
/* como tudo aqui) UM lugar candidato e se ele recebe a ruína. Assim  */
/* duas ruínas nunca se encostam, e qualquer pedaço sabe calcular     */
/* onde estão as ruínas vizinhas sem depender da ordem de geração.    */
/*                                                                    */
/* O candidato só vira ruína se o terreno em volta for todo deserto,  */
/* fora da água e quase plano (desnível de até 3 blocos).             */
/* ------------------------------------------------------------------ */

/* 1 se a região (rx, rz) tem ruína; o centro dela vai em *cx e *cz */
static int ruinaDaRegiao(int rx, int rz, int *cx, int *cz)
{
    int x, z, h, dx, dz;
    int util = LADO_REGIAO_RUINA - 2 * (RAIO_RUINA + 2);   /* longe da borda */

    if (espalha(rx, rz, CANAL_RUINA) >= PROB_RUINA) return 0;
    x = rx * LADO_REGIAO_RUINA + RAIO_RUINA + 2 +
        (int)(espalha(rx + 7, rz, CANAL_RUINA) * util);
    z = rz * LADO_REGIAO_RUINA + RAIO_RUINA + 2 +
        (int)(espalha(rx, rz + 7, CANAL_RUINA) * util);

    h = alturaDoTerreno(x, z);
    if (h <= NIVEL_AGUA + FAIXA_AREIA) return 0;
    for (dx = -RAIO_RUINA; dx <= RAIO_RUINA; dx++)
        for (dz = -RAIO_RUINA; dz <= RAIO_RUINA; dz++) {
            if (biomaEm(x + dx, z + dz) != BIOMA_DESERTO) return 0;
            if (abs(alturaDoTerreno(x + dx, z + dz) - h) > 3) return 0;
        }
    *cx = x;
    *cz = z;
    return 1;
}

/* divisão que arredonda para baixo também nos negativos (como pedacoDe) */
static int regiaoDe(int c)
{
    return c >= 0 ? c / LADO_REGIAO_RUINA : (c + 1) / LADO_REGIAO_RUINA - 1;
}

/* 1 se (x, z) é o centro de uma ruína */
static int centroDeRuina(int x, int z)
{
    int cx, cz;
    return ruinaDaRegiao(regiaoDe(x), regiaoDe(z), &cx, &cz) && cx == x && cz == z;
}

/* 1 se (x, z) fica dentro de uma ruína ou encostado nela: ali não
   nasce cacto. A ruína é menor que a região, então basta olhar as
   regiões das quatro quinas em volta. */
static int pertoDeRuina(int x, int z)
{
    int d = RAIO_RUINA + 1, i, cx, cz;

    for (i = 0; i < 4; i++) {
        int qx = x + (i & 1 ? d : -d), qz = z + (i & 2 ? d : -d);
        if (ruinaDaRegiao(regiaoDe(qx), regiaoDe(qz), &cx, &cz) &&
            abs(x - cx) <= d && abs(z - cz) <= d)
            return 1;
    }
    return 0;
}

/* ------------------------------------------------------------------ */
/* Uma ruína de 5 x 5 centrada em (x, z), vista de cima:              */
/*                                                                    */
/*     P P P P P      P  parede quebrada de tijolo ou arenito, com    */
/*     P . . . P         0 a 3 blocos de altura (sorteio por coluna)  */
/*     P . L . P      L  lanterna no meio, sobre o piso               */
/*     P . . A P      A  um bloco de argila                           */
/*     P P P P P      .  piso de arenito, livre por cima              */
/*                                                                    */
/* O piso fica na altura h do centro: as colunas mais baixas são      */
/* completadas com arenito e as mais altas, cortadas.                 */
/* ------------------------------------------------------------------ */

void ruinaEm(int x, int z)
{
    int h = alturaDoTerreno(x, z), dx, dz, y;

    for (dx = -RAIO_RUINA; dx <= RAIO_RUINA; dx++)
        for (dz = -RAIO_RUINA; dz <= RAIO_RUINA; dz++) {
            int cx = x + dx, cz = z + dz;
            int borda = abs(dx) == RAIO_RUINA || abs(dz) == RAIO_RUINA;
            int topo = alturaDoTerreno(cx, cz);
            float r = espalha(cx, cz, CANAL_PAREDE);
            int altura = borda ? (int)(r * 4.0f) : 0;           /* 0 a 3 */
            int material = espalha(cz, cx, CANAL_PAREDE) < 0.5f ? TIJOLO : ARENITO;

            for (y = topo + 1; y < h; y++) colocaBloco(ARENITO, cx, y, cz);
            colocaBloco(ARENITO, cx, h, cz);                    /* piso */
            for (y = h + 1; y <= h + 4; y++)                    /* limpa */
                colocaBloco(y <= h + altura ? material : VAZIO, cx, y, cz);
        }
    colocaBloco(LANTERNA, x, h + 1, z);
    colocaBloco(ARGILA, x + 1, h + 1, z + 1);
}

/* ------------------------------------------------------------------ */
/* Lagos de lava. Como as ruínas: regiões de LADO_REGIAO_LAGO, cada   */
/* uma sorteia um lugar, o tamanho (3 a 6 blocos em x e em z) e se    */
/* tem o lago. Ele só fica onde é tudo deserto, quase plano (desnível */
/* de até 2) e longe das ruínas.                                      */
/*                                                                    */
/* A lava tem UM bloco de profundidade, no lugar do topo da coluna:   */
/* quem cai nela consegue pular para fora (o pulo sobe 1,22 bloco).   */
/* Os cantos dos lagos de 4 ou mais são cortados, para não ficarem    */
/* retângulos. Visto de lado, na altura h da lava:                    */
/*                                                                    */
/*      P L L L L P        P  borda de pedra, em volta de todo o lago */
/*      P P P P P P        L  lava                                    */
/*      . . . . . .           embaixo, pedra até o chão               */
/*                                                                    */
/* A lava nunca fica com ar embaixo ou do lado: o fundo e a borda são */
/* de pedra, completados para baixo até o terreno.                    */
/* ------------------------------------------------------------------ */

typedef struct { int x0, z0, largura, fundo, h; } Lago;

static int regiaoDoLago(int c)
{
    return c >= 0 ? c / LADO_REGIAO_LAGO : (c + 1) / LADO_REGIAO_LAGO - 1;
}

/* 1 se a coluna (dx, dz) do lago faz parte dele (cantos cortados) */
static int dentroDoLago(const Lago *l, int dx, int dz)
{
    int canto = (dx == 0 || dx == l->largura - 1) && (dz == 0 || dz == l->fundo - 1);
    return !(canto && l->largura >= 4 && l->fundo >= 4);
}

/* 1 se a região (rx, rz) tem lago; os dados dele vão em *l */
static int lagoDaRegiao(int rx, int rz, Lago *l)
{
    int util = LADO_REGIAO_LAGO - 12, dx, dz, i, cx, cz;

    if (espalha(rx, rz, CANAL_LAGO) >= PROB_LAGO) return 0;
    l->largura = 3 + (int)(espalha(rx + 3, rz, CANAL_LAGO) * 4.0f);   /* 3 a 6 */
    l->fundo   = 3 + (int)(espalha(rx, rz + 3, CANAL_LAGO) * 4.0f);
    l->x0 = rx * LADO_REGIAO_LAGO + 6 + (int)(espalha(rx + 7, rz, CANAL_LAGO) * util);
    l->z0 = rz * LADO_REGIAO_LAGO + 6 + (int)(espalha(rx, rz + 7, CANAL_LAGO) * util);
    l->h  = alturaDoTerreno(l->x0 + l->largura / 2, l->z0 + l->fundo / 2);
    if (l->h <= NIVEL_AGUA + FAIXA_AREIA) return 0;

    for (dx = -1; dx <= l->largura; dx++)          /* o lago e a borda */
        for (dz = -1; dz <= l->fundo; dz++) {
            int x = l->x0 + dx, z = l->z0 + dz;
            if (biomaEm(x, z) != BIOMA_DESERTO) return 0;
            if (abs(alturaDoTerreno(x, z) - l->h) > 2) return 0;
        }
    for (i = 0; i < 4; i++) {                       /* nenhuma ruína perto */
        int qx = l->x0 + (i & 1 ? l->largura + 6 : -6);
        int qz = l->z0 + (i & 2 ? l->fundo + 6 : -6);
        if (ruinaDaRegiao(regiaoDe(qx), regiaoDe(qz), &cx, &cz) &&
            cx >= l->x0 - 6 && cx <= l->x0 + l->largura + 6 &&
            cz >= l->z0 - 6 && cz <= l->z0 + l->fundo + 6)
            return 0;
    }
    return 1;
}

/* 1 se a coluna (dx, dz) é da borda: fora do lago, encostada nele
   (também na diagonal, para a borda fechar nos cantos) */
static int bordaDoLago(const Lago *l, int dx, int dz)
{
    int a, b;

    if (dx >= 0 && dx < l->largura && dz >= 0 && dz < l->fundo &&
        dentroDoLago(l, dx, dz))
        return 0;                           /* é lava */
    for (a = dx - 1; a <= dx + 1; a++)
        for (b = dz - 1; b <= dz + 1; b++)
            if (a >= 0 && a < l->largura && b >= 0 && b < l->fundo &&
                dentroDoLago(l, a, b))
                return 1;
    return 0;
}

/* Põe um lago: lava na altura h, com pedra embaixo, completada para
   baixo até o terreno, e nada por cima (tira cactos, arbustos e a areia
   que sobrava acima de h). Na borda, a pedra vai da altura h até o topo
   da coluna: onde o terreno é mais alto, a borda sobe com ele, e a lava
   nunca encosta na areia. */
static void lagoEm(const Lago *l)
{
    int dx, dz, y;

    for (dx = -1; dx <= l->largura; dx++)
        for (dz = -1; dz <= l->fundo; dz++) {
            int x = l->x0 + dx, z = l->z0 + dz, topo;
            int lava = dx >= 0 && dx < l->largura && dz >= 0 && dz < l->fundo &&
                       dentroDoLago(l, dx, dz);
            if (!lava && !bordaDoLago(l, dx, dz)) continue;
            topo = alturaDoTerreno(x, z);
            for (y = topo + 1; y < l->h; y++) colocaBloco(PEDRA, x, y, z);
            colocaBloco(PEDRA, x, l->h - 1, z);             /* fundo */
            if (lava) {
                colocaBloco(LAVA, x, l->h, z);
                for (y = l->h + 1; y <= l->h + 4; y++) colocaBloco(VAZIO, x, y, z);
            } else {
                int alto = topo > l->h ? topo : l->h;
                for (y = l->h; y <= alto; y++) colocaBloco(PEDRA, x, y, z);
                for (y = alto + 1; y <= alto + 3; y++) colocaBloco(VAZIO, x, y, z);
            }
        }
}

/* os lagos que tocam o pedaço com canto (x0, z0): basta olhar as
   regiões que cruzam o pedaço, com folga do tamanho máximo do lago */
static void lagosDoPedaco(int x0, int z0)
{
    int rx, rz;
    Lago l;

    for (rx = regiaoDoLago(x0 - 7); rx <= regiaoDoLago(x0 + LADO_PEDACO + 7); rx++)
        for (rz = regiaoDoLago(z0 - 7); rz <= regiaoDoLago(z0 + LADO_PEDACO + 7); rz++)
            if (lagoDaRegiao(rx, rz, &l)) lagoEm(&l);
}

/* ------------------------------------------------------------------ */
/* Vegetação: decide, só pela posição e pela semente, o que nasce na  */
/* coluna (x, z). Só na grama: nem na areia, nem na neve. Usa o canal */
/* da vegetação, independente do relevo.                              */
/*                                                                    */
/*   r < PROB_ARVORE                  TRONCO  uma árvore (arvoreEm)   */
/*   r < PROB_ARVORE + PROB_FLOR      PLANTA  uma muda, em planos     */
/*                                            cruzados (semana 8)     */
/*   ... + PROB_CAPIM                 CAPIM         também em planos  */
/*   ... + PROB_FLOR_AMARELA          FLOR_AMARELA  cruzados          */
/*   o resto                          VAZIO   nada                    */
/*                                                                    */
/* No deserto, em vez disso:                                          */
/*                                                                    */
/*   centro de uma ruína              TIJOLO  a ruína (ruinaEm)       */
/*   r < PROB_CACTO                   CACTO   um cacto de 1 a 3       */
/*                                            blocos (geraPedaco)     */
/*   r < PROB_CACTO + PROB_ARBUSTO    ARBUSTO_SECO                    */
/* ------------------------------------------------------------------ */

int vegetacaoEm(int x, int z)
{
    int h = alturaDoTerreno(x, z);
    float r;

    if (biomaEm(x, z) == BIOMA_DESERTO) {
        if (centroDeRuina(x, z)) return TIJOLO;
        if (h <= NIVEL_AGUA + FAIXA_AREIA || pertoDeRuina(x, z)) return VAZIO;
        r = espalha(x, z, CANAL_VEGETACAO);
        if (r < PROB_CACTO)                return CACTO;
        if (r < PROB_CACTO + PROB_ARBUSTO) return ARBUSTO_SECO;
        return VAZIO;
    }
    if (h <= NIVEL_AGUA + FAIXA_AREIA || h >= NIVEL_NEVE) return VAZIO;
    if (abs(x - (int)INICIO_X) <= RAIO_CLAREIRA &&
        abs(z - (int)INICIO_Z) <= RAIO_CLAREIRA)
        return VAZIO;   /* clareira no início: nada tapa a câmera de trás */
    r = espalha(x, z, CANAL_VEGETACAO);
    if (r < PROB_ARVORE)             return TRONCO;
    r -= PROB_ARVORE;
    if (r < PROB_FLOR)               return PLANTA;
    r -= PROB_FLOR;
    if (r < PROB_CAPIM)              return CAPIM;
    r -= PROB_CAPIM;
    if (r < PROB_FLOR_AMARELA)       return FLOR_AMARELA;
    return VAZIO;
}


/* ================================================================== */
/* PEDAÇOS DO MUNDO (semana 12)                                       */
/*                                                                    */
/* Uma matriz infinita não existe. O mundo é dividido em pedaços de   */
/* LADO_PEDACO x LADO_PEDACO colunas, cada um com a sua matriz        */
/* [x][y][z]. Só os pedaços em volta do personagem existem na         */
/* memória, numa tabela; a cada quadro, os que saíram do raio são     */
/* descartados e os que entraram são gerados. Vista de cima, com      */
/* RAIO_PEDACOS = 2 (J é o pedaço do personagem):                     */
/*                                                                    */
/*      .  .  .  .  .                                                 */
/*      .  .  .  .  .       25 pedaços ativos; ao andar para a        */
/*      .  .  J  .  .       direita, a coluna da esquerda sai e uma   */
/*      .  .  .  .  .       nova entra pela direita                   */
/*      .  .  .  .  .                                                 */
/*                                                                    */
/* Um pedaço descartado volta idêntico porque é recalculado pela      */
/* semente. Só o que o jogador MUDOU (blocos quebrados e colocados)   */
/* precisa ser guardado à parte: as alterações.                       */
/* ================================================================== */

Pedaco pedacos[MAX_PEDACOS];            /* a tabela dos pedaços ativos */
static Pedaco *pedacoGerando = NULL;    /* durante geraPedaco: onde gravar */

/* ------------------------------------------------------------------ */
/* Conversão mundo -> pedaço. O índice do pedaço é a divisão por 16   */
/* arredondada PARA BAIXO; a posição local é o que sobra, 0..15.      */
/*                                                                    */
/*   coluna c     -17   -16    -1     0    15    16                   */
/*   pedaço        -2    -1    -1     0     0     1                   */
/*   local         15     0    15     0    15     0                   */
/*                                                                    */
/* Em C, a divisão inteira arredonda RUMO A ZERO: -1 / 16 dá 0, e as  */
/* colunas -1 e 0 cairiam no mesmo pedaço (coluna duplicada perto da  */
/* origem). Por isso as negativas são tratadas à parte.               */
/* ------------------------------------------------------------------ */

int pedacoDe(int c)
{
#if DEMO_PCG_TRUNCA
    return c / LADO_PEDACO;     /* DEFEITO: trunca rumo a zero */
#else
    return c >= 0 ? c / LADO_PEDACO : (c + 1) / LADO_PEDACO - 1;
#endif
}

int localDe(int c)
{
    int r = c % LADO_PEDACO;    /* em C, -1 % 16 dá -1 */
    return r < 0 ? r + LADO_PEDACO : r;     /* sempre 0..15 */
}

/* Busca o pedaço (px, pz) na tabela; NULL se não está gerado. A busca
   é linear (são poucos); guarda o último achado, que quase sempre é o
   da próxima consulta (blocos vizinhos). */
Pedaco *pedacoEm(int px, int pz)
{
    static int ultimo = 0;
    int i;

    if (pedacos[ultimo].ativo &&
        pedacos[ultimo].px == px && pedacos[ultimo].pz == pz)
        return &pedacos[ultimo];

    for (i = 0; i < MAX_PEDACOS; i++)
        if (pedacos[i].ativo && pedacos[i].px == px && pedacos[i].pz == pz) {
            ultimo = i;
            return &pedacos[i];
        }
    return NULL;
}

/* ------------------------------------------------------------------ */
/* Acesso à matriz, sempre em coordenadas de MUNDO. As três funções   */
/* mantêm o nome e a assinatura de antes da semana 12; só passam a    */
/* converter mundo -> pedaço. Assim o resto do jogo (faces ocultas,   */
/* colisão, mira, edição) não precisou mudar.                         */
/* ------------------------------------------------------------------ */

/* 1 se (x, y, z) está num pedaço gerado e dentro da altura */
int dentroDoMundo(int x, int y, int z)
{
    return y >= 0 && y < ALTURA_MUNDO &&
           pedacoEm(pedacoDe(x), pedacoDe(z)) != NULL;
}

/* Grava um bloco. Durante a geração, grava SÓ no pedaço em geração e
   ignora o que cai fora dele: é o que recorta a copa de uma árvore
   plantada perto da borda (a outra parte aparece quando o vizinho for
   gerado, igual, porque a decisão é determinística). */
void colocaBloco(int tipo, int x, int y, int z)
{
    Pedaco *p;

    if (y < 0 || y >= ALTURA_MUNDO) return;

    if (pedacoGerando) {
        p = pedacoGerando;
        if (x <  p->px * LADO_PEDACO || x >= (p->px + 1) * LADO_PEDACO ||
            z <  p->pz * LADO_PEDACO || z >= (p->pz + 1) * LADO_PEDACO)
            return;                         /* fora do pedaço em geração */
    } else {
        p = pedacoEm(pedacoDe(x), pedacoDe(z));
        if (!p) return;                     /* pedaço não gerado */
        sujaPedacoEVizinhos(p->px, p->pz);  /* edição: regravar o desenho */
        if (emiteLuz(tipo) || emiteLuz(p->blocos[localDe(x)][y][localDe(z)]))
            fontesDeLuzSujas = 1;           /* colocou ou quebrou uma luz */
    }
    p->blocos[localDe(x)][y][localDe(z)] = (unsigned char)tipo;
}

/* Lê um bloco; fora do mundo gerado não há bloco */
int blocoNoMundo(int x, int y, int z)
{
    Pedaco *p;

    if (y < 0 || y >= ALTURA_MUNDO) return VAZIO;
    p = pedacoEm(pedacoDe(x), pedacoDe(z));
    if (!p) return VAZIO;
    return p->blocos[localDe(x)][y][localDe(z)];
}

/* y do bloco mais alto da coluna (sem contar nuvens e plantas), ou -1
   se a coluna está vazia ou o pedaço não está gerado */
int topoDaColuna(int x, int z)
{
    int y;

    for (y = ALTURA_MUNDO - 1; y >= 0; y--) {
        int tipo = blocoNoMundo(x, y, z);
        if (tipo != VAZIO && tipo != NUVEM && !ehPlanta(tipo)) return y;
    }
    return -1;
}

/* ------------------------------------------------------------------ */
/* Árvore no formato do Minecraft, plantada no quadrado (x, z).       */
/* Primeiro descobre a altura do chão ali, para a árvore nascer em    */
/* cima da grama. Depois empilha, a partir do chão:                   */
/*                                                                    */
/*   chao+7          F            1 folha no topo                     */
/*   chao+6       F  F  F         camada 3 x 3                        */
/*   chao+5    F  F  T  F  F      camada 5 x 5, tronco no meio        */
/*   chao+4    F  F  T  F  F      camada 5 x 5, tronco no meio        */
/*   chao+3          T                                                */
/*   chao+2          T                                                */
/*   chao+1          T            tronco: 5 blocos                    */
/*   chao      (grama do mapa)                                        */
/*                                                                    */
/* dx e dz são deslocamentos em relação ao tronco: dx = -2 é dois     */
/* blocos à esquerda, dx = 2 é dois à direita, e assim por diante.    */
/* ------------------------------------------------------------------ */

void arvoreEm(int x, int z)
{
    int chao = alturaDoTerreno(x, z);
    int y, dx, dz;

    /* tronco: mesma posição (x, z), subindo 5 andares */
    for (y = chao + 1; y <= chao + 5; y++)
        colocaBloco(TRONCO, x, y, z);

    /* duas camadas largas de folhas, de 2 para cada lado do tronco */
    for (y = chao + 4; y <= chao + 5; y++)
        for (dx = -2; dx <= 2; dx++)
            for (dz = -2; dz <= 2; dz++)
                if (dx != 0 || dz != 0)     /* pula o centro: ali está o tronco */
                    colocaBloco(FOLHA, x + dx, y, z + dz);

    /* camada menor, de 1 para cada lado; o tronco já acabou, então o
       centro também recebe folha */
    for (dx = -1; dx <= 1; dx++)
        for (dz = -1; dz <= 1; dz++)
            colocaBloco(FOLHA, x + dx, chao + 6, z + dz);

    /* folha do topo, bem em cima do tronco */
    colocaBloco(FOLHA, x, chao + 7, z);
}

/* ------------------------------------------------------------------ */
/* Nuvem: uma placa retangular de blocos brancos, sempre na altura    */
/* y = ALTURA_NUVEM, como as nuvens achatadas do Minecraft.           */
/*   (x, z)    canto da nuvem no mapa                                 */
/*   largura   quantos blocos ela ocupa em x                          */
/*   fundo     quantos blocos ela ocupa em z                          */
/* Exemplo: nuvemEm(1, 2, 5, 3) ocupa x de 1 a 5 e z de 2 a 4.        */
/* ------------------------------------------------------------------ */

void nuvemEm(int x, int z, int largura, int fundo)
{
    int dx, dz;

    for (dx = 0; dx < largura; dx++)
        for (dz = 0; dz < fundo; dz++)
            colocaBloco(NUVEM, x + dx, ALTURA_NUVEM, z + dz);
}

/* ------------------------------------------------------------------ */
/* Alterações do jogador, guardadas à parte. O terreno, as árvores e  */
/* as flores voltam iguais ao regerar um pedaço; o que o jogador      */
/* quebrou ou colocou, não. Por isso só isso é guardado: uma lista de */
/* (posição, tipo novo), reaplicada no fim de geraPedaco. Guardar só  */
/* as diferenças gasta muito menos memória que guardar os pedaços.    */
/* ------------------------------------------------------------------ */

typedef struct {
    int x, y, z;                /* posição no mundo */
    unsigned char tipo;         /* o que ficou ali (VAZIO se quebrou) */
} Alteracao;

static Alteracao *alteracoes = NULL;    /* cresce conforme a necessidade */
static int numAlteracoes = 0, capacidadeAlteracoes = 0;

/* Registra que (x, y, z) passou a ser tipo; se a posição já foi
   alterada antes, só troca o tipo. Com a lista cheia, ela dobra de
   tamanho, para nenhuma construção ser esquecida. */
void registraAlteracao(int x, int y, int z, int tipo)
{
    int i;

    for (i = 0; i < numAlteracoes; i++)
        if (alteracoes[i].x == x && alteracoes[i].y == y && alteracoes[i].z == z) {
            alteracoes[i].tipo = (unsigned char)tipo;
            return;
        }

    if (numAlteracoes >= capacidadeAlteracoes) {
        int nova = capacidadeAlteracoes > 0 ? 2 * capacidadeAlteracoes : 1024;
        Alteracao *maior = realloc(alteracoes, nova * sizeof *maior);
        if (!maior) {
            printf("Aviso: sem memoria; esta alteracao nao sera lembrada.\n");
            return;
        }
        alteracoes = maior;
        capacidadeAlteracoes = nova;
    }
    alteracoes[numAlteracoes].x = x;
    alteracoes[numAlteracoes].y = y;
    alteracoes[numAlteracoes].z = z;
    alteracoes[numAlteracoes].tipo = (unsigned char)tipo;
    numAlteracoes++;
}

/* ------------------------------------------------------------------ */
/* O cenário fixo de antes da semana 12, perto do ponto inicial: a    */
/* casinha de vidro, a fogueira e as duas nuvens. É chamado na        */
/* geração de TODO pedaço, mas colocaBloco recorta o que cai fora do  */
/* pedaço em geração, então cada parte aparece só no pedaço dela.     */
/* ------------------------------------------------------------------ */

static void cenarioFixo(void)
{
    int y, h = alturaDoTerreno(10, 10);

    casinhaEm(4, 7);                        /* à esquerda de onde o personagem começa */

    for (y = h + 1; y <= h + 8; y++)        /* lugar livre para a fogueira */
        colocaBloco(VAZIO, 10, y, 10);      /* (desenhaFogo), sem árvore ou flor */

    nuvemEm(1, 2, 5, 3);                    /* duas nuvens perto do início */
    nuvemEm(10, 0, 4, 2);
}

/* ------------------------------------------------------------------ */
/* Gera o pedaço (px, pz) na entrada p da tabela:                     */
/*                                                                    */
/*   1. zera a matriz e marca p como o pedaço em geração;             */
/*   2. as 16 x 16 colunas do terreno, com coordenadas de MUNDO       */
/*      (px * 16 + lx). Com as locais (lx, 0..15), todos os pedaços   */
/*      sairiam iguais;                                               */
/*   3. a vegetação, olhando também 2 colunas ALÉM da borda: a copa   */
/*      tem raio 2, e uma árvore plantada no vizinho pode ter folhas  */
/*      dentro deste pedaço. colocaBloco grava só o que cai dentro;   */
/*   4. o cenário fixo perto do início;                               */
/*   5. as alterações do jogador que caem neste pedaço.               */
/* ------------------------------------------------------------------ */

#define MARGEM_COPA 2               /* raio da copa da árvore (arvoreEm) */

void geraPedaco(Pedaco *p, int px, int pz)
{
    int x0 = px * LADO_PEDACO, z0 = pz * LADO_PEDACO;
    int lx, y, lz, i;

    for (lx = 0; lx < LADO_PEDACO; lx++)                    /* 1 */
        for (y = 0; y < ALTURA_MUNDO; y++)
            for (lz = 0; lz < LADO_PEDACO; lz++)
                p->blocos[lx][y][lz] = VAZIO;
    p->px = px;
    p->pz = pz;
    pedacoGerando = p;

    for (lx = 0; lx < LADO_PEDACO; lx++)                    /* 2 */
        for (lz = 0; lz < LADO_PEDACO; lz++)
            colunaEm(x0 + lx, z0 + lz);

#if !DEMO_PCG_RAND      /* com rand() o relevo não bate com alturaDoTerreno */
    int x, z;
    for (x = x0 - MARGEM_COPA; x < x0 + LADO_PEDACO + MARGEM_COPA; x++)   /* 3 */
        for (z = z0 - MARGEM_COPA; z < z0 + LADO_PEDACO + MARGEM_COPA; z++) {
            int v = vegetacaoEm(x, z);
            if (v == TRONCO)      arvoreEm(x, z);
            else if (ehPlanta(v)) colocaBloco(v, x, alturaDoTerreno(x, z) + 1, z);
            else if (v == TIJOLO) ruinaEm(x, z);
            else if (v == CACTO) {          /* 1 a 3 blocos de altura */
                int h = alturaDoTerreno(x, z), k;
                int altura = 1 + (int)(espalha(x, z, CANAL_CACTO) * 3.0f);
                for (k = 1; k <= altura; k++) colocaBloco(CACTO, x, h + k, z);
            }
        }
#endif

#if !DEMO_PCG_RAND
    lagosDoPedaco(x0, z0);          /* depois da vegetação: tira o que nasceu ali */
#endif

    cenarioFixo();                                          /* 4 */

    for (i = 0; i < numAlteracoes; i++)                     /* 5 */
        colocaBloco(alteracoes[i].tipo,
                    alteracoes[i].x, alteracoes[i].y, alteracoes[i].z);

    pedacoGerando = NULL;
    p->ativo = 1;
    fontesDeLuzSujas = 1;           /* as luzes dele entram na lista */
    sujaPedacoEVizinhos(px, pz);    /* o novo e as bordas dos vizinhos */
}

/* ------------------------------------------------------------------ */
/* A cada quadro: descarta os pedaços que saíram do raio em volta do  */
/* personagem e gera os que entraram. A neblina esconde a borda do    */
/* mundo gerado (ver main).                                           */
/* ------------------------------------------------------------------ */

void atualizaPedacos(void)
{
    int jx = pedacoDe((int)floorf(jogadorX));   /* pedaço do personagem */
    int jz = pedacoDe((int)floorf(jogadorZ));
    int i, px, pz;

    for (i = 0; i < MAX_PEDACOS; i++)           /* descarta */
        if (pedacos[i].ativo &&
            (abs(pedacos[i].px - jx) > RAIO_PEDACOS ||
             abs(pedacos[i].pz - jz) > RAIO_PEDACOS))
        {
            pedacos[i].ativo = 0;
            fontesDeLuzSujas = 1;               /* as luzes dele saem da lista */
        }

    for (px = jx - RAIO_PEDACOS; px <= jx + RAIO_PEDACOS; px++)     /* gera */
        for (pz = jz - RAIO_PEDACOS; pz <= jz + RAIO_PEDACOS; pz++)
            if (!pedacoEm(px, pz))
                for (i = 0; i < MAX_PEDACOS; i++)
                    if (!pedacos[i].ativo) {
                        geraPedaco(&pedacos[i], px, pz);
                        break;
                    }
}

/* ------------------------------------------------------------------ */
/* Põe o personagem no início, de pé sobre o chão. A altura vem do    */
/* terreno gerado. Se a coluna inicial for água, lava, árvore ou      */
/* vidro, procura em anéis em volta a primeira coluna de terra firme. */
/* Se não houver nenhuma até RAIO_INICIO, aceita qualquer topo que    */
/* não seja lava.                                                     */
/* ------------------------------------------------------------------ */

#define RAIO_INICIO 20              /* cabe nos pedaços gerados em volta */

/* Leva o personagem a um lugar, parado, sem contar como queda */
static void levaJogador(float x, float y, float z)
{
    jogadorX = x;
    jogadorY = y;
    jogadorZ = z;
    velocidadeY = 0.0f;
    picoDaQueda = y;
}

void posicaoInicial(void)
{
    int cx = (int)floorf(INICIO_X), cz = (int)floorf(INICIO_Z);
    int r, dx, dz, exigente;

    levaJogador(INICIO_X, ALTURA_MUNDO - 2.0f, INICIO_Z);
    atualizaPedacos();                      /* garante o chão gerado */

#if DEMO_PCG_RAND
    /* nos espetos, começa no topo do mais alto por perto, para ver o
       defeito de cima (no chão, a câmera ficaria presa num poço) */
    {
        int melhor = -1;
        for (dx = -6; dx <= 6; dx++)
            for (dz = -6; dz <= 6; dz++) {
                int y = topoDaColuna(cx + dx, cz + dz);
                if (y > melhor) {
                    melhor = y;
                    levaJogador(cx + dx + 0.5f, (float)(y + 1), cz + dz + 0.5f);
                }
            }
        return;
    }
#endif

    for (exigente = 1; exigente >= 0; exigente--)
        for (r = 0; r <= RAIO_INICIO; r++)
            for (dx = -r; dx <= r; dx++)
                for (dz = -r; dz <= r; dz++) {
                    int x = cx + dx, z = cz + dz, y, tipo;

                    if (abs(dx) != r && abs(dz) != r) continue;     /* só o anel */
                    y = topoDaColuna(x, z);
                    if (y < 0) continue;
                    tipo = blocoNoMundo(x, y, z);
                    if (tipo == LAVA) continue;
                    if (exigente && (tipo == AGUA || tipo == FOLHA ||
                                     tipo == TRONCO || tipo == VIDRO))
                        continue;
                    if (!posicaoLivre(x + 0.5f, (float)(y + 1), z + 0.5f))
                        continue;
                    levaJogador(x + 0.5f, (float)(y + 1), z + 0.5f);
                    return;
                }
}

/* ------------------------------------------------------------------ */
/* Atalho para as demonstrações da aula (tecla K): leva o personagem  */
/* 4 pedaços (64 blocos) à frente, na direção do olhar, de pé sobre o */
/* chão. Os pedaços de antes saem do raio e são descartados. Com H    */
/* (posicaoInicial) ele volta ao início: o mundo volta igual, porque  */
/* é recalculado pela semente, e as alterações do jogador continuam   */
/* lá. No modo DEMO_PCG_RAND, volta diferente.                        */
/* ------------------------------------------------------------------ */

void saltoDemonstracao(void)
{
    float dx, dy, dz, n;
    int y;

    direcaoDoOlhar(&dx, &dy, &dz);
    n = sqrtf(dx * dx + dz * dz);           /* só a direção horizontal */
    if (n < 0.01f) return;                  /* olhando reto para cima ou baixo */

    jogadorX += dx / n * 4 * LADO_PEDACO;
    jogadorZ += dz / n * 4 * LADO_PEDACO;
    atualizaPedacos();                      /* gera o chão de destino */

    y = topoDaColuna((int)floorf(jogadorX), (int)floorf(jogadorZ));
    levaJogador(jogadorX, y < 0 ? ALTURA_MUNDO - 2.0f : (float)(y + 1), jogadorZ);
}

/* ------------------------------------------------------------------ */
/* Começo do jogo: gera os pedaços em volta do início, põe o          */
/* personagem no chão e solta os itens iniciais para recolher.        */
/* ------------------------------------------------------------------ */

/* itens soltos perto do início (semana 8); caem até o chão. Também
   voltam a cada nova partida (recomecaPartida). */
static void soltaItensIniciais(void)
{
    criaItem(PLANTA, 11.5f, topoDaColuna(11, 10) + 1.05f, 10.5f);  /* muda */
    criaItem(TERRA,  12.5f, topoDaColuna(12, 10) + 1.05f, 10.5f);
    criaItem(MACA,   13.5f, topoDaColuna(13, 10) + 1.05f, 10.5f);
}

void iniciaMundo(void)
{
    posicaoInicial();
    soltaItensIniciais();
}

/* terra, folha, areia, água e neve saem da barra, mas continuam no mundo
   e podem ser quebradas */
const int tiposItens[NUM_ITENS] = {
    GRAMA, PEDRA, TRONCO, TABUAS, TIJOLO, ARENITO, VIDRO, ARGILA, LANTERNA
};
int itemSelecionado = 0;


/* ================================================================== */
/* DESERTO, LAVA E LUZ                                                */
/*                                                                    */
/* O que o mundo ganha além do terreno: blocos que emitem luz, o      */
/* bioma do deserto, a lava e os efeitos de shader do ambiente (vento */
/* e distorção debaixo d'água). As funções abaixo são chamadas uma    */
/* vez por quadro, por atualiza() e por desenha().                    */
/* ================================================================== */


/* ------------------------------------------------------------------ */
/* Blocos que emitem luz                                              */
/* A lanterna (e a lava, no deserto) iluminam o que está em volta com */
/* luzes pontuais do pipeline fixo, as mesmas da lâmpada da tecla O:  */
/* posição com w = 1 e atenuação com a distância d,                   */
/*                                                                    */
/*   intensidade = 1 / (constante + linear x d + quadrática x d^2)    */
/*                                                                    */
/* O OpenGL tem só 8 luzes (GL_LIGHT0 a GL_LIGHT7). A LIGHT0 continua */
/* sendo o sol, a lua ou a lâmpada; as fontes de luz MAIS PRÓXIMAS do */
/* personagem ganham GL_LIGHT1 a GL_LIGHT4. As outras ficam apagadas  */
/* até ele chegar perto.                                              */
/*                                                                    */
/* Procurar as fontes na matriz a cada quadro custaria caro (são      */
/* 25 pedaços de 16 x 32 x 16 células). Por isso elas ficam numa      */
/* lista, refeita só quando algo muda: um pedaço gerado ou            */
/* descartado, ou uma luz colocada ou quebrada (fontesDeLuzSujas).    */
/* ------------------------------------------------------------------ */

#define MAX_FONTES_LUZ   256
#define LUZES_DE_BLOCO   4          /* GL_LIGHT1 a GL_LIGHT4 */
#define INTERVALO_BRASA  0.35f      /* s entre brasas de cada lanterna */
#define RAIO_BRASA       16.0f      /* só lanternas a até isto soltam brasas */

typedef struct { int x, y, z, tipo; } FonteLuz;

static FonteLuz fontesDeLuz[MAX_FONTES_LUZ];
static int numFontesDeLuz = 0;
int fontesDeLuzSujas = 1;

int emiteLuz(int tipo)
{
    return tipo == LANTERNA || tipo == LAVA;
}

/* percorre os pedaços ativos e guarda onde estão as fontes de luz */
static void refazFontesDeLuz(void)
{
    int i, lx, y, lz;

    numFontesDeLuz = 0;
    for (i = 0; i < MAX_PEDACOS; i++) {
        Pedaco *p = &pedacos[i];
        if (!p->ativo) continue;
        for (lx = 0; lx < LADO_PEDACO; lx++)
            for (y = 0; y < ALTURA_MUNDO; y++)
                for (lz = 0; lz < LADO_PEDACO; lz++) {
                    int tipo = p->blocos[lx][y][lz];
                    if (!emiteLuz(tipo) || numFontesDeLuz >= MAX_FONTES_LUZ) continue;
                    /* da lava, só a superfície */
                    if (tipo == LAVA && y + 1 < ALTURA_MUNDO &&
                        p->blocos[lx][y + 1][lz] == LAVA) continue;
                    fontesDeLuz[numFontesDeLuz].x = p->px * LADO_PEDACO + lx;
                    fontesDeLuz[numFontesDeLuz].y = y;
                    fontesDeLuz[numFontesDeLuz].z = p->pz * LADO_PEDACO + lz;
                    fontesDeLuz[numFontesDeLuz].tipo = tipo;
                    numFontesDeLuz++;
                }
    }
    fontesDeLuzSujas = 0;
}

/* Centro da luz de uma fonte. A iluminação é calculada só nos vértices
   (cantos dos blocos): com a luz rente ao chão, ela chegaria quase de
   lado e o chão em volta ficaria escuro. Por isso ela fica um pouco
   acima do bloco que emite. */
static void centroDaFonte(const FonteLuz *f, float *x, float *y, float *z)
{
    *x = f->x + 0.5f;
    *y = f->y + 1.0f;
    *z = f->z + 0.5f;
}

/* índices das até LUZES_DE_BLOCO fontes mais próximas do personagem,
   da mais próxima à mais distante; devolve quantas achou */
static int fontesMaisProximas(int escolhidas[LUZES_DE_BLOCO])
{
    float distancia[LUZES_DE_BLOCO];
    int n = 0, i, k;

    for (i = 0; i < numFontesDeLuz; i++) {
        float x, y, z, d;
        centroDaFonte(&fontesDeLuz[i], &x, &y, &z);
        d = (x - jogadorX) * (x - jogadorX) + (y - jogadorY) * (y - jogadorY) +
            (z - jogadorZ) * (z - jogadorZ);
        /* inserção ordenada: só fica se for melhor que a última */
        if (n == LUZES_DE_BLOCO && d >= distancia[n - 1]) continue;
        k = n < LUZES_DE_BLOCO ? n++ : n - 1;
        while (k > 0 && distancia[k - 1] > d) {
            distancia[k] = distancia[k - 1];
            escolhidas[k] = escolhidas[k - 1];
            k--;
        }
        distancia[k] = d;
        escolhidas[k] = i;
    }
    return n;
}

/* ------------------------------------------------------------------ */
/* Lava e personagem. Com os pés ou o corpo numa célula de lava:      */
/*                                                                    */
/*   - o passo fica mais curto (fatorMovimento, lido em atualizaJogo) */
/*   - a cada INTERVALO_DANO_LAVA, perde DANO_LAVA de vida            */
/*     (danoJogador, com a causa CAUSA_LAVA)                          */
/*   - solta faíscas em volta do personagem                           */
/*                                                                    */
/* As faíscas e o som da lava vêm da lista das fontes de luz: só as   */
/* superfícies entram nela, e já sabemos onde estão.                  */
/* ------------------------------------------------------------------ */

#define FATOR_LAVA          0.35f   /* fração da velocidade dentro da lava */
#define DANO_LAVA           2       /* um coração */
#define INTERVALO_DANO_LAVA 0.5f    /* s entre um dano e outro */
#define INTERVALO_BOLHA     0.12f   /* s entre faíscas da lava */
#define RAIO_LAVA           14.0f   /* faíscas e som só até esta distância */

float fatorMovimento = 1.0f;

/* 1 se a caixa do personagem encosta numa célula de lava */
static int jogadorNaLava(void)
{
    int x = (int)floorf(jogadorX), z = (int)floorf(jogadorZ);
    return blocoNoMundo(x, (int)floorf(jogadorY + 0.1f), z) == LAVA ||
           blocoNoMundo(x, (int)floorf(jogadorY + 1.0f), z) == LAVA;
}

static void atualizaLava(float dt)
{
    static float acumuladorDano = 0.0f, acumuladorBolha = 0.0f;
    float melhor = RAIO_LAVA * RAIO_LAVA, sx = NAN, sy = NAN, sz = NAN;
    int i, sorteio = -1, perto = 0;

    if (jogadorNaLava()) {
        fatorMovimento = FATOR_LAVA;
        acumuladorDano += dt;
        if (acumuladorDano >= INTERVALO_DANO_LAVA) {
            acumuladorDano -= INTERVALO_DANO_LAVA;
            s11_lava(jogadorX, jogadorY + 0.4f, jogadorZ);
            danoJogador(DANO_LAVA, CAUSA_LAVA);
        }
    } else {
        fatorMovimento = 1.0f;
        acumuladorDano = INTERVALO_DANO_LAVA;   /* o primeiro dano é imediato */
    }

    /* a superfície mais próxima (som) e uma sorteada entre as próximas
       (faísca); a contagem vira o sorteio por "reservatório": a k-ésima
       candidata substitui a escolhida com chance 1/k */
    for (i = 0; i < numFontesDeLuz; i++) {
        const FonteLuz *f = &fontesDeLuz[i];
        float dx, dy, dz, d;
        if (f->tipo != LAVA) continue;
        dx = f->x + 0.5f - jogadorX; dy = f->y + 1.0f - jogadorY; dz = f->z + 0.5f - jogadorZ;
        d = dx * dx + dy * dy + dz * dz;
        if (d >= RAIO_LAVA * RAIO_LAVA) continue;
        if (d < melhor) { melhor = d; sx = f->x + 0.5f; sy = f->y + 1.0f; sz = f->z + 0.5f; }
        perto++;
        if (espalha(perto, (int)(acumuladorBolha * 1000.0f) + i, CANAL_LAGO) * perto < 1.0f)
            sorteio = i;
    }
    s11_lava_som(sx, sy, sz);

    acumuladorBolha += dt;
    if (acumuladorBolha >= INTERVALO_BOLHA) {
        acumuladorBolha -= INTERVALO_BOLHA;
        if (sorteio >= 0) {
            const FonteLuz *f = &fontesDeLuz[sorteio];
            s11_lava(f->x + 0.5f, f->y + 1.0f, f->z + 0.5f);
        }
    }
}

/* a cada quadro de jogo, com o tempo de quadro: brasas das lanternas,
   vento do deserto e lava */
void atualizaAmbiente(float dt)
{
    static float acumulador = 0.0f;
    int i;

    if (fontesDeLuzSujas) refazFontesDeLuz();
    atualizaLava(dt);

    /* vento: forte no deserto, um pouco mais à noite */
    s11_vento(biomaEm((int)floorf(jogadorX), (int)floorf(jogadorZ)) == BIOMA_DESERTO
              ? VOLUME_VENTO + VOLUME_VENTO_NOITE * ehNoite() : 0.0f, dt);

    acumulador += dt;
    if (acumulador < INTERVALO_BRASA) return;
    acumulador -= INTERVALO_BRASA;
    for (i = 0; i < numFontesDeLuz; i++) {
        const FonteLuz *f = &fontesDeLuz[i];
        float dx = f->x + 0.5f - jogadorX, dz = f->z + 0.5f - jogadorZ;
        if (f->tipo == LANTERNA && dx * dx + dz * dz < RAIO_BRASA * RAIO_BRASA)
            s11_brasa(f->x + 0.5f, f->y + 0.62f, f->z + 0.5f);
    }
}

/* Depois do céu e antes dos blocos, com a câmera já posicionada: a
   posição de uma luz é transformada pela MODELVIEW do momento em que é
   enviada, então ela precisa vir depois do gluLookAt para ficar presa
   ao mundo (como a do sol, em atualizaCeuELuz). */
void desenhaAmbiente(void)
{
    static const GLfloat lanterna[] = { 1.00f, 0.72f, 0.38f, 1.0f };
    static const GLfloat lava[]     = { 0.80f, 0.34f, 0.09f, 1.0f };  /* várias juntas */
    static const GLfloat nada[]     = { 0.0f, 0.0f, 0.0f, 1.0f };
    int escolhidas[LUZES_DE_BLOCO], n, i;

    desenhaLava();                          /* opaca: a ordem não importa */

    if (fontesDeLuzSujas) refazFontesDeLuz();
    n = fontesMaisProximas(escolhidas);

    for (i = 0; i < LUZES_DE_BLOCO; i++) {
        GLenum luz = GL_LIGHT1 + i;
        GLfloat posicao[4];
        const FonteLuz *f;

        if (i >= n) { glDisable(luz); continue; }
        f = &fontesDeLuz[escolhidas[i]];
        centroDaFonte(f, &posicao[0], &posicao[1], &posicao[2]);
        posicao[3] = 1.0f;                  /* w = 1: pontual */

        glLightfv(luz, GL_POSITION, posicao);
        glLightfv(luz, GL_AMBIENT, nada);
        glLightfv(luz, GL_DIFFUSE, f->tipo == LANTERNA ? lanterna : lava);
        glLightfv(luz, GL_SPECULAR, nada);
        /* alcance de uns 6 blocos: a 1 bloco, 0,8; a 3, 0,4; a 6, 0,15 */
        glLightf(luz, GL_CONSTANT_ATTENUATION, 1.0f);
        glLightf(luz, GL_LINEAR_ATTENUATION, 0.15f);
        glLightf(luz, GL_QUADRATIC_ATTENUATION, 0.12f);
        glEnable(luz);
    }
}

/* depois da cena 3D, sobre a imagem já desenhada. As luzes dos blocos
   valem só para a cena: apagadas aqui, não acendem a demonstração da
   tecla I nem a interface. */
void posProcessamento(void)
{
    int i, tipo;
    float ox, oy, oz;
    GLint texturaAntes = 0;

    for (i = 0; i < LUZES_DE_BLOCO; i++) glDisable(GL_LIGHT1 + i);

    /* o olho está dentro da água ou da lava? */
    posicaoDoOlho(&ox, &oy, &oz);
    tipo = blocoNoMundo((int)floorf(ox), (int)floorf(oy), (int)floorf(oz));
    if ((tipo != AGUA && tipo != LAVA) || !programaTela) return;

    /* copia a imagem da cena (o buffer de trás) para a textura; ela é
       refeita só quando a janela muda de tamanho */
    glGetIntegerv(GL_TEXTURE_BINDING_2D, &texturaAntes);
    if (!texturaTela) glGenTextures(1, &texturaTela);
    glBindTexture(GL_TEXTURE_2D, texturaTela);
    if (larguraTexturaTela != larguraJanela || alturaTexturaTela != alturaJanela) {
        larguraTexturaTela = larguraJanela; alturaTexturaTela = alturaJanela;
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGB, larguraJanela, alturaJanela, 0,
                     GL_RGB, GL_UNSIGNED_BYTE, NULL);
    }
    glCopyTexSubImage2D(GL_TEXTURE_2D, 0, 0, 0, 0, 0, larguraJanela, alturaJanela);

    /* redesenha a imagem na tela inteira: o vértice já sai em
       coordenadas de recorte (-1 a 1), sem matrizes */
    glPushAttrib(GL_ENABLE_BIT | GL_DEPTH_BUFFER_BIT);
    glDisable(GL_DEPTH_TEST); glDepthMask(GL_FALSE);
    glDisable(GL_LIGHTING); glDisable(GL_FOG); glDisable(GL_BLEND);
    glDisable(GL_ALPHA_TEST); glDisable(GL_CULL_FACE);
    glUseProgram(programaTela);
    glUniform1i(telaImagemLoc, 0);
    glUniform1f(telaTempoLoc, glutGet(GLUT_ELAPSED_TIME) / 1000.0f);
    glUniform2f(telaTamanhoLoc, (float)larguraJanela, (float)alturaJanela);
    if (tipo == AGUA) {                     /* azul, ondulação suave */
        glUniform3f(telaCorLoc, 0.20f, 0.45f, 0.85f);
        glUniform1f(telaMisturaLoc, 0.55f);
        glUniform1f(telaOndaLoc, 0.004f);
    } else {                                /* lava: laranja, o calor tremendo */
        glUniform3f(telaCorLoc, 1.00f, 0.42f, 0.08f);
        glUniform1f(telaMisturaLoc, 0.80f);
        glUniform1f(telaOndaLoc, 0.009f);
    }
    glBegin(GL_QUADS);
    glVertex2f(-1, -1); glVertex2f(1, -1); glVertex2f(1, 1); glVertex2f(-1, 1);
    glEnd();
    glUseProgram(0);
    glPopAttrib();
    glBindTexture(GL_TEXTURE_2D, (GLuint)texturaAntes);
}

/* tecla B: liga e desliga o balanço das folhas e plantas */
void alternaVento(void)
{
    ventoNasPlantas = !ventoNasPlantas;
}


/* ================================================================== */
/* COLISÃO                                                            */
/*                                                                    */
/* A posição do personagem e a colisão com o mundo: que blocos são    */
/* sólidos, se a caixa do personagem cabe numa posição e como aplicar */
/* um deslocamento sem atravessar paredes.                            */
/* ================================================================== */


/* ------------------------------------------------------------------ */
/* Posição do personagem                                              */
/* jogadorY é a altura dos PÉS; os olhos ficam ALTURA_OLHOS acima.    */
/* Só moveJogador() a altera, sempre depois de testar a colisão.      */
/* ------------------------------------------------------------------ */

float jogadorX = INICIO_X;  /* começa perto da casinha de vidro; a */
float jogadorY = 0.0f;      /* altura vem do terreno gerado        */
float jogadorZ = INICIO_Z;  /* (posicaoInicial, chamada em main)   */

/* Física vertical (semana 9). A altura deixa de ser controlada por
   teclas: velocidadeY (blocos/s) muda com a gravidade e jogadorNoChao
   diz se há um bloco sob os pés. Ambos são atualizados em moveJogador()
   e lidos em atualiza(). */
float velocidadeY = 0.0f;
int   jogadorNoChao = 0;
float picoDaQueda = 0.0f;       /* a queda é medida daqui até o chão */

/* ------------------------------------------------------------------ */
/* Uma célula impede a passagem? Abaixo do fundo e em pedaço ainda    */
/* não gerado conta como sólido, para ninguém cair por um buraco que  */
/* ainda não existe; acima do teto deixa passar. Dentro, VAZIO, AGUA  */
/* e as plantas (ehPlanta) deixam passar.                             */
/* ------------------------------------------------------------------ */

int blocoSolido(int x, int y, int z)
{
    int tipo;

    if (y < 0) return 1;                    /* abaixo do fundo: piso */
    if (y >= ALTURA_MUNDO) return 0;        /* acima do teto: ar */
    if (!pedacoEm(pedacoDe(x), pedacoDe(z))) return 1;  /* não gerado */

    tipo = blocoNoMundo(x, y, z);
    return tipo != VAZIO && tipo != AGUA && tipo != LAVA && !ehPlanta(tipo);
}

/* ------------------------------------------------------------------ */
/* Detecção de colisão: a caixa do personagem (AABB, alinhada aos     */
/* eixos, sem girar) com os pés em (x, y, z) toca algum bloco sólido? */
/* Em cada eixo a caixa cobre as células de floor(min) a floor(max),  */
/* e basta consultar essas células na matriz (no máximo 12).          */
/*                                                                    */
/* floorf, e não (int), porque o cast erra para coordenadas           */
/* negativas. FOLGA para que encostar numa face não conte como        */
/* sobrepor.                                                          */
/* ------------------------------------------------------------------ */

#define FOLGA 0.001f    /* encostar não é sobrepor */

/* Caixa qualquer, de largura x altura x largura, com os pés em
   (x, y, z). Serve ao personagem, aos inimigos e aos itens. */
int caixaLivre(float x, float y, float z, float largura, float altura)
{
    float meia = largura / 2.0f;
    int x0 = (int)floorf(x - meia), x1 = (int)floorf(x + meia - FOLGA);
    int y0 = (int)floorf(y),        y1 = (int)floorf(y + altura - FOLGA);
    int z0 = (int)floorf(z - meia), z1 = (int)floorf(z + meia - FOLGA);
    int cx, cy, cz;

    for (cx = x0; cx <= x1; cx++)
        for (cy = y0; cy <= y1; cy++)
            for (cz = z0; cz <= z1; cz++)
                if (blocoSolido(cx, cy, cz))
                    return 0;               /* a caixa toca um bloco sólido */
    return 1;
}

/* A caixa do personagem */
int posicaoLivre(float x, float y, float z)
{
    return caixaLivre(x, y, z, LARGURA_JOGADOR, ALTURA_JOGADOR);
}

/* ------------------------------------------------------------------ */
/* Resposta à colisão: o movimento é testado antes de ser aplicado,   */
/* um eixo por vez (x, z, y). Se um eixo bloqueia, os outros          */
/* continuam, e a caixa desliza rente à parede em vez de travar       */
/* na diagonal.                                                       */
/*                                                                    */
/* Deslocamentos maiores que PASSO_MAXIMO são divididos em pedaços,   */
/* para nenhum teste saltar por cima de uma parede (tunelamento).     */
/*                                                                    */
/* No eixo vertical (semana 9) o teste é o mesmo, mas a resposta diz  */
/* mais: descendo e bloqueado, há chão sob os pés, e a caixa é        */
/* apoiada no topo do bloco; subindo e bloqueado, a cabeça bateu no   */
/* teto. moveCaixa devolve os eixos bloqueados (BLOQ_), e quem chama  */
/* zera a velocidade vertical.                                        */
/* ------------------------------------------------------------------ */

/* Aplica um pedaço do deslocamento, já pequeno o bastante para não
   atravessar paredes */
static int movePedaco(float *x, float *y, float *z, float largura, float altura,
                      float dx, float dy, float dz)
{
    int bloqueios = 0;

    if (caixaLivre(*x + dx, *y, *z, largura, altura)) *x += dx;
    else if (dx != 0.0f) bloqueios |= BLOQ_X;

    if (caixaLivre(*x, *y, *z + dz, largura, altura)) *z += dz;
    else if (dz != 0.0f) bloqueios |= BLOQ_Z;

    if (caixaLivre(*x, *y + dy, *z, largura, altura)) {
        *y += dy;
    } else if (dy < 0.0f) {
        /* o passo é menor que 1 bloco, então os pés entraram só na célula
           de y = floor(y + dy): o topo dela é o novo chão */
        *y = floorf(*y + dy) + 1.0f;
        bloqueios |= BLOQ_BAIXO;
    } else if (dy > 0.0f) {
        bloqueios |= BLOQ_CIMA;
    }
    return bloqueios;
}

int moveCaixa(float *x, float *y, float *z, float largura, float altura,
              float dx, float dy, float dz)
{
    float comprimento = sqrtf(dx * dx + dy * dy + dz * dz);
    int pedacos = (int)ceilf(comprimento / PASSO_MAXIMO);
    int bloqueios = 0, i;

    if (pedacos < 1) pedacos = 1;           /* parado: um pedaço nulo */

    for (i = 0; i < pedacos; i++)
        bloqueios |= movePedaco(x, y, z, largura, altura,
                                dx / pedacos, dy / pedacos, dz / pedacos);
    return bloqueios;
}

void moveJogador(float dx, float dy, float dz)
{
    int b, pes;

    if (jogadorNoChao) picoDaQueda = jogadorY;      /* estava apoiado aqui */

    b = moveCaixa(&jogadorX, &jogadorY, &jogadorZ,
                  LARGURA_JOGADOR, ALTURA_JOGADOR, dx, dy, dz);

    pes = blocoNoMundo((int)floorf(jogadorX), (int)floorf(jogadorY + 0.1f),
                       (int)floorf(jogadorZ));
    if (jogadorY > picoDaQueda || pes == AGUA || pes == LAVA)
        picoDaQueda = jogadorY;             /* subindo, ou o líquido amorteceu */

    jogadorNoChao = (b & BLOQ_BAIXO) != 0;
    if (b & (BLOQ_BAIXO | BLOQ_CIMA))
        velocidadeY = 0.0f;                 /* pisou ou bateu a cabeça */
    if (jogadorNoChao) danoDeQueda(picoDaQueda - jogadorY);
}

/* ================================================================== */
/* CÂMERA                                                             */
/*                                                                    */
/* Tudo o que decide COMO a cena é vista: a lente (projeção), a       */
/* direção do olhar a partir de yaw e pitch, a posição da câmera em   */
/* primeira e terceira pessoa e o desenho do personagem, que só aparece */
/* em terceira pessoa.                                                */
/* ================================================================== */


/* ------------------------------------------------------------------ */
/* Orientação e modo de câmera                                        */
/* yaw é o giro em torno do eixo vertical (0 olha para -z) e pitch a  */
/* inclinação (0 olha na horizontal, positivo para cima). O teclado   */
/* e o mouse os alteram; posicionaCamera() os usa a cada quadro.      */
/* ------------------------------------------------------------------ */

float yaw   = 0.0f;
float pitch = 0.0f;
int modoCamera = TERCEIRA_PESSOA;    /* começa vendo o personagem */

/* ------------------------------------------------------------------ */
/* Janela e projeção                                                  */
/* ------------------------------------------------------------------ */

int larguraJanela = 1024;       /* atualizados em redimensiona() */
int alturaJanela  = 768;
int projecaoOrtogonal = 0;      /* 0 perspectiva, 1 ortográfica (tecla P) */
float campoDeVisao = 60.0f;     /* graus; alterado pela roda do mouse */

/* ------------------------------------------------------------------ */
/* Projeção: monta a "lente" da câmera na matriz GL_PROJECTION.       */
/* Perspectiva (gluPerspective): campo de visão, proporção da janela, */
/* plano próximo e distante; o que está longe fica menor. Ortográfica */
/* (glOrtho): uma caixa, em que o tamanho não depende da distância. A */
/* proporção evita a imagem esticada. O plano próximo é 0.1 nos dois  */
/* modos: positivo, senão blocos atrás do olho entrariam na imagem.   */
/* Chamada ao redimensionar, na tecla P e no zoom.                    */
/* ------------------------------------------------------------------ */

void aplicaProjecao(void)
{
    double aspecto = (double)larguraJanela / alturaJanela;

    glMatrixMode(GL_PROJECTION);            /* as próximas operações mexem na lente */
    glLoadIdentity();

    if (projecaoOrtogonal)
        glOrtho(-10.0 * aspecto, 10.0 * aspecto, -10.0, 10.0, 0.1, 200.0);
    else
        gluPerspective(campoDeVisao, aspecto, 0.1, 200.0);

    glMatrixMode(GL_MODELVIEW);             /* volta para a matriz dos objetos */
}

/* ------------------------------------------------------------------ */
/* Redimensionamento (semana 4)                                       */
/* A GLUT chama esta função ao abrir a janela e sempre que ela muda   */
/* de tamanho. Guarda o tamanho (a projeção e o centro do mouse       */
/* dependem dele), ajusta a área de desenho e refaz a lente.          */
/* ------------------------------------------------------------------ */

void redimensiona(int largura, int altura)
{
    if (altura == 0) altura = 1;            /* evita divisão por zero */

    larguraJanela = largura;
    alturaJanela  = altura;

    glViewport(0, 0, largura, altura);      /* desenha na janela inteira */
    aplicaProjecao();
}

/* ------------------------------------------------------------------ */
/* Direção do olhar a partir de yaw e pitch (coordenadas esféricas).  */
/* O pitch divide o vetor unitário entre vertical, sen(pitch), e      */
/* horizontal, cos(pitch); o yaw distribui a parte horizontal entre x */
/* e z, com yaw 0 olhando para -z. Quem chama soma o vetor ao olho    */
/* para obter o alvo do gluLookAt.                                    */
/* ------------------------------------------------------------------ */

void direcaoDoOlhar(float *dx, float *dy, float *dz)
{
    float ry = yaw   * PI / 180.0f;
    float rp = pitch * PI / 180.0f;

    *dx =  sinf(ry) * cosf(rp);
    *dy =  sinf(rp);
    *dz = -cosf(ry) * cosf(rp);
}

/* ------------------------------------------------------------------ */
/* Personagem, desenhado só em terceira pessoa, como modelo           */
/* hierárquico. O corpo é levado aos pés do jogador e girado por      */
/* -yaw, para a frente local (-z) coincidir com a do olhar. Cada      */
/* braço e perna é desenhado pendurado abaixo da origem, girado ali e */
/* só então levado à articulação, para girar em torno do ombro ou do  */
/* quadril.                                                           */
/*                                                                    */
/* O balanço é BALANCO_MAXIMO x amplitude x sen(fase); a fase avança  */
/* com a distância andada (ver atualiza). Tudo fica a menos de 0.3 do */
/* eixo vertical, dentro da caixa de colisão em qualquer giro.        */
/* ------------------------------------------------------------------ */

/* Uma peça do boneco: caixa com o canto mínimo em (x, y, z) do sistema
   local atual e as medidas dadas */
static void caixa(int tipo, float x, float y, float z,
                  float largura, float altura, float profundidade)
{
    glPushMatrix();
    glTranslatef(x, y, z);
    glScalef(largura, altura, profundidade);
    desenhaBloco(tipo, 1.0f, TODAS_FACES);
    glPopMatrix();
}

/* Braço ou perna pendurado na articulação (x, y), girado 'angulo' graus
   em torno do eixo x (positivo: para a frente). A parte de cima tem a
   cor tipoCima; os últimos alturaBaixo, a cor tipoBaixo. */
static void membro(float x, float y, float angulo, float largura,
                   int tipoCima, int tipoBaixo, float alturaBaixo)
{
    float meiaLargura = largura / 2.0f;
    float meiaProf = PROFUNDIDADE_CORPO / 2.0f;
    float alturaCima = COMPRIMENTO_MEMBRO - alturaBaixo;

    glPushMatrix();
    glTranslatef(x, y, 0.0f);                   /* 3. até a articulação */
    glRotatef(angulo, 1.0f, 0.0f, 0.0f);        /* 2. gira em torno dela */
    caixa(tipoCima,  -meiaLargura, -alturaCima, -meiaProf,       /* 1. pendurado */
          largura, alturaCima, PROFUNDIDADE_CORPO);
    caixa(tipoBaixo, -meiaLargura, -COMPRIMENTO_MEMBRO, -meiaProf,
          largura, alturaBaixo, PROFUNDIDADE_CORPO);
    glPopMatrix();
}

void desenhaJogador(void)
{
    float quadril = COMPRIMENTO_MEMBRO;                 /* altura das articulações */
    float ombro   = 2.0f * COMPRIMENTO_MEMBRO;
    float meiaProf = PROFUNDIDADE_CORPO / 2.0f;
    float meiaCabeca = LADO_CABECA / 2.0f;
    float xPerna = LARGURA_PERNA / 2.0f;                /* centro de cada perna */
    float xBraco = (LARGURA_TRONCO + LARGURA_BRACO) / 2.0f;
    float angulo = BALANCO_MAXIMO * amplitudeCaminhada * sinf(faseCaminhada);
    float bracoDireito = angulo + anguloGolpe() +
                         (ferramenta != FERRAMENTA_MAO ? 35.0f : 0.0f);

    glPushMatrix();
    glTranslatef(jogadorX, jogadorY, jogadorZ);         /* pés, centro da caixa */
    glRotatef(-yaw, 0.0f, 1.0f, 0.0f);                  /* frente do boneco = -z local */

    /* pernas (x negativo é a esquerda, x positivo a direita) */
    membro(-xPerna, quadril,  angulo, LARGURA_PERNA, CALCA, SAPATO, 0.1f);
    membro( xPerna, quadril, -angulo, LARGURA_PERNA, CALCA, SAPATO, 0.1f);

    /* tronco */
    caixa(CAMISA, -LARGURA_TRONCO / 2.0f, quadril, -meiaProf,
          LARGURA_TRONCO, COMPRIMENTO_MEMBRO, PROFUNDIDADE_CORPO);

    /* braços: manga curta e mão, em sentido oposto à perna do mesmo lado */
    membro(-xBraco, ombro, -angulo, LARGURA_BRACO, CAMISA, PELE, 0.45f);
    membro( xBraco, ombro,  bracoDireito, LARGURA_BRACO, CAMISA, PELE, 0.45f);

    /* a ferramenta acompanha a mão: as mesmas transformações do braço,
       até a ponta dele, e então inclinada para a frente e para fora, para
       aparecer também por trás do corpo */
    glPushMatrix();
    glTranslatef(xBraco, ombro, 0.0f);
    glRotatef(bracoDireito, 1.0f, 0.0f, 0.0f);
    glTranslatef(0.0f, -COMPRIMENTO_MEMBRO + 0.06f, 0.0f);
    glRotatef(-22.0f, 0.0f, 0.0f, 1.0f);
    glRotatef(-55.0f, 1.0f, 0.0f, 0.0f);
    glRotatef(90.0f, 0.0f, 1.0f, 0.0f);
    desenhaFerramenta();
    glPopMatrix();

    /* cabeça, de ombro até ombro + LADO_CABECA (perto de ALTURA_JOGADOR) */
    caixa(PELE, -meiaCabeca, ombro, -meiaCabeca,
          LADO_CABECA, LADO_CABECA, LADO_CABECA);

    /* cabelo: casca 0.01 maior dos lados, em cima e atrás, da altura dos
       olhos para cima; a frente dela fica dentro da cabeça, atrás do rosto */
    caixa(CABELO, -meiaCabeca - 0.01f, ombro + 0.15f, -meiaCabeca + 0.01f,
          LADO_CABECA + 0.02f, LADO_CABECA - 0.14f, LADO_CABECA);

    /* franja: faixa de cabelo no alto da testa */
    caixa(CABELO, -meiaCabeca, ombro + LADO_CABECA - 0.05f, -meiaCabeca - 0.01f,
          LADO_CABECA, 0.05f, 0.01f);

    /* olhos, na altura ALTURA_OLHOS: branco por fora, íris por dentro */
    caixa(OLHO_BRANCO, -0.14f, ALTURA_OLHOS - 0.03f, -meiaCabeca - 0.01f,
          0.1f, 0.05f, 0.01f);
    caixa(OLHO_BRANCO,  0.04f, ALTURA_OLHOS - 0.03f, -meiaCabeca - 0.01f,
          0.1f, 0.05f, 0.01f);
    caixa(OLHO, -0.09f, ALTURA_OLHOS - 0.03f, -meiaCabeca - 0.015f,
          0.05f, 0.05f, 0.01f);
    caixa(OLHO,  0.04f, ALTURA_OLHOS - 0.03f, -meiaCabeca - 0.015f,
          0.05f, 0.05f, 0.01f);

    glPopMatrix();
}

/* ------------------------------------------------------------------ */
/* Câmera: gluLookAt(olho, alvo, cima) com os mesmos dados nos dois   */
/* modos. Primeira pessoa: olho na altura dos olhos, alvo logo à      */
/* frente na direção do olhar. Terceira pessoa: olho DISTANCIA_CAMERA */
/* atrás, só no plano do chão, e ELEVACAO_CAMERA acima, ou mais perto */
/* se houver um bloco no caminho (recuoDaCamera); o alvo é a cabeça,  */
/* deslocada na vertical pelo pitch (alvoDaCamera).                   */
/* ------------------------------------------------------------------ */

void posicionaCamera(void)
{
    float dx, dy, dz, olhoX, olhoY, olhoZ;
    float alvoX, alvoY, alvoZ;

    direcaoDoOlhar(&dx, &dy, &dz);
    posicaoDoOlho(&olhoX, &olhoY, &olhoZ);

    if (modoCamera == PRIMEIRA_PESSOA) {
        gluLookAt(olhoX, olhoY, olhoZ,
                  olhoX + dx, olhoY + dy, olhoZ + dz,
                  0.0, 1.0, 0.0);
    } else {
        alvoDaCamera(&alvoX, &alvoY, &alvoZ);   /* olha o personagem */
        gluLookAt(olhoX, olhoY, olhoZ, alvoX, alvoY, alvoZ, 0.0, 1.0, 0.0);
    }
}

/* ------------------------------------------------------------------ */
/* Configuração do ciclo de dia e noite: define a estrutura Cor,       */
/* utilizada para representar cores RGB, e a função lerp(), que      */
/* realiza a interpolação entre duas cores. Também são definidos     */
/* o ângulo e a inclinação do percurso solar, a duração do ciclo e    */
/* as cores utilizadas para representar o céu e a iluminação durante */
/* o dia e a noite. Essas variáveis são atualizadas conforme a        */
/* passagem do tempo, permitindo a transição gradual entre os períodos.*/
/* ------------------------------------------------------------------ */

typedef struct { float r, g, b; } Cor;

static Cor lerp(Cor a, Cor b, float t)
{
Cor c = { a.r + (b.r - a.r) * t,
            a.g + (b.g - a.g) * t,
              a.b + (b.b - a.b) * t };
    return c;
}

#define INCLINACAO_SOL (25.0f * PI / 180.0f)    /* o caminho do sol é inclinado, para as faces +z e -z também receberem luz */

float brilhoDoCeu = 1.0f;       /* 0,25 noite a 1 dia; escurece a água */
float anguloSol = SOL_DO_INICIO;        /* graus: 0 nasce, 90 meio-dia, 180 se põe, 270 meia-noite */
float duracaoCiclo = 180.0f;    /* segundos por volta; a tecla T alterna com 20 */

Cor corHorizonte = { 0.53f, 0.81f, 0.92f };     /* a cada quadro, essas cores são atualizadas */
Cor corZenite    = { 0.25f, 0.50f, 0.90f };

static const Cor zenDia   = { 0.25f, 0.50f, 0.90f }, zenNoite = { 0.01f, 0.01f, 0.06f };
static const Cor horDia   = { 0.53f, 0.81f, 0.92f }, horNoite = { 0.04f, 0.05f, 0.12f };
static const Cor luzDia   = { 1.00f, 0.96f, 0.88f }, luzNoite = { 0.10f, 0.12f, 0.25f };
static const Cor ambDia   = { 0.35f, 0.35f, 0.40f }, ambNoite = { 0.07f, 0.07f, 0.14f };

/* ------------------------------------------------------------------ */
/* Carregamento dos astros: a função carregaAstro() lê as imagens do   */
/* sol e da lua no formato PPM e converte seus dados para RGBA.        */
/* Uma cor específica (magenta) é utilizada como transparência,       */
/* permitindo que apenas o desenho dos astros seja exibido, sem       */
/* o fundo da imagem. As texturas são enviadas para a GPU e utilizam   */
/* filtragem NEAREST para preservar a aparência pixelada do jogo.     */
/* ------------------------------------------------------------------ */

GLuint texSol, texLua;

static GLuint carregaAstro(const char *nome)
{
    int l, a, i;
    unsigned char *rgb = lerPPM(nome, &l, &a);
    unsigned char *rgba;
    GLuint tex;

    if (rgb == NULL) { printf("Erro: não consegui ler %s\n", nome); exit(1); }

    rgba = (unsigned char *)malloc(4 * l * a);
    for (i = 0; i < l * a; i++) {
        rgba[4*i]   = rgb[3*i];
        rgba[4*i+1] = rgb[3*i+1];
        rgba[4*i+2] = rgb[3*i+2];
        rgba[4*i+3] = (rgb[3*i] == 255 && rgb[3*i+1] == 0 && rgb[3*i+2] == 255) ? 0 : 255;
    }

    glGenTextures(1, &tex);
    glBindTexture(GL_TEXTURE_2D, tex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA, l, a, 0, GL_RGBA, GL_UNSIGNED_BYTE, rgba);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST);   /* pixelado, como o resto */
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    glBindTexture(GL_TEXTURE_2D, atlas);

    free(rgb);
    free(rgba);
    return tex;
}

/* ------------------------------------------------------------------ */
/* Cálculo da posição solar e atualização da iluminação: a função    */
/* direcaoDoSol() determina a direção da luz conforme o ângulo do sol, */
/* considerando a inclinação do seu percurso. A função suave()       */
/* suaviza as transições entre os valores, evitando mudanças bruscas. */
/* Já atualizaCeuELuz() utiliza a altura do sol para interpolar as     */
/* cores do céu, da luz ambiente e da iluminação direta. Também       */
/* atualiza a posição da fonte de luz, a cor da neblina e a cor usada  */
/* para limpar a tela, fazendo o ambiente acompanhar o ciclo.         */
/* ------------------------------------------------------------------ */

static void direcaoDoSol(float a, float *x, float *y, float *z)
{
    *x = cosf(a);
    *y = sinf(a) * cosf(INCLINACAO_SOL);
    *z = sinf(a) * sinf(INCLINACAO_SOL);
}

static float suave(float t)                     /* 0..1 com transição suave */
{
    if (t < 0.0f) t = 0.0f;
    if (t > 1.0f) t = 1.0f;
    return t * t * (3.0f - 2.0f * t);
}

void atualizaCeuELuz(void)
{
    float a = anguloSol * PI / 180.0f;
    float altura = sinf(a);                             /* +1 meio-dia, -1 meia-noite */
    float t = suave((altura + 0.15f) / 0.35f);          /* 0 noite, 1 dia */
    float forca = suave(fabsf(altura) / 0.25f);         /* a luz direta some perto do horizonte */
    float sx, sy, sz, sinal = (altura >= 0.0f) ? 1.0f : -1.0f;
    Cor luz, amb;
    GLfloat pos[4], dif[4], esp[4], am4[4], neb[4];

    direcaoDoSol(a, &sx, &sy, &sz);

    corZenite    = lerp(zenNoite, zenDia, t);
    corHorizonte = lerp(horNoite, horDia, t);
    luz = lerp(luzNoite, luzDia, t);
    amb = lerp(ambNoite, ambDia, t);

    /* de dia a luz vem do sol; de noite, da lua (lado oposto) */
    pos[0] = sinal * sx; pos[1] = sinal * sy; pos[2] = sinal * sz; pos[3] = 0.0f;
    dif[0] = luz.r * forca; dif[1] = luz.g * forca; dif[2] = luz.b * forca; dif[3] = 1.0f;
    am4[0] = amb.r; am4[1] = amb.g; am4[2] = amb.b; am4[3] = 1.0f;
    neb[0] = corHorizonte.r; neb[1] = corHorizonte.g; neb[2] = corHorizonte.b; neb[3] = 1.0f;

    if (modoLuzPontual) {                               /* tecla O: a lâmpada */
        defineLuzDoCenario();
        dif[0] = dif[1] = dif[2] = 0.9f;
    } else {
        glLightfv(GL_LIGHT0, GL_POSITION, pos);         /* depois do gluLookAt! */
    }
    /* o mundo usa sempre todas as componentes; as teclas 1, 2 e 3 valem só
       na demonstração (ver desenha) */
    esp[0] = dif[0] * 0.85f; esp[1] = dif[1] * 0.85f; esp[2] = dif[2] * 0.85f; esp[3] = 1.0f;
    glLightfv(GL_LIGHT0, GL_DIFFUSE, dif);
    glLightfv(GL_LIGHT0, GL_SPECULAR, esp);
    brilhoDoCeu = 0.25f + 0.75f * t;                    /* para o shader da água */
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, am4);
    glFogfv(GL_FOG_COLOR, neb);                         /* neblina = cor do horizonte */
    glClearColor(neb[0], neb[1], neb[2], 1.0f);
}

/* ------------------------------------------------------------------ */
/* Representação dos astros: a função astro() desenha o sol ou a lua  */
/* utilizando uma textura aplicada sobre um quadrilátero. O tamanho e */
/* a distância do objeto são definidos pelos parâmetros da função.   */
/* O quadrilátero é desenhado em um plano perpendicular ao eixo X,    */
/* permitindo representar os astros no domo celeste.                 */
/* ------------------------------------------------------------------ */

static void astro(GLuint tex, float tam, float dist)
{
    glBindTexture(GL_TEXTURE_2D, tex);
    glBegin(GL_QUADS);                  /* quadrado no plano x = dist, de frente para a origem */
    glTexCoord2f(0, 1); glVertex3f(dist, -tam, -tam);
    glTexCoord2f(1, 1); glVertex3f(dist, -tam,  tam);
    glTexCoord2f(1, 0); glVertex3f(dist,  tam,  tam);
    glTexCoord2f(0, 0); glVertex3f(dist,  tam, -tam);
    glEnd();
}

/* ------------------------------------------------------------------ */
/* Renderização do domo celeste: a função desenhaDomo() constrói uma  */
/* esfera celeste simplificada utilizando faixas e fatias de          */
/* quadriláteros, com interpolação de cores entre o horizonte e o      */
/* zênite. O domo acompanha a posição da câmera, dando a impressão de  */
/* que o céu envolve o jogador.                                        */
/*                                                                    */
/* Também são desenhados o sol e a lua, posicionados conforme o       */
/* ângulo do ciclo. A lua aparece no lado oposto ao sol, e ambos       */
/* desaparecem parcialmente abaixo do horizonte. Para a renderização, */
/* são ajustados temporariamente os estados de profundidade,          */
/* iluminação, neblina, texturas e transparência.                     */
/* ------------------------------------------------------------------ */

void desenhaDomo(void)
{
    const int FAIXAS = 12, FATIAS = 24;
    const float ELEV_MIN = -PI / 8.0f;      /* um pouco abaixo do horizonte */
    float ox, oy, oz;
    int i, j, k;

    if (projecaoOrtogonal) return;          /* o domo não faz sentido na ortográfica */

    posicaoDoOlho(&ox, &oy, &oz);

    glPushMatrix();
    glTranslatef(ox, oy, oz);               /* regra 1: preso à câmera */

    glDepthMask(GL_FALSE);                  /* regra 2: sem profundidade */
    glDisable(GL_LIGHTING);
    glDisable(GL_FOG);
    glDisable(GL_TEXTURE_2D);
    glDisable(GL_CULL_FACE);

    for (i = 0; i < FAIXAS; i++) {          /* uma faixa por anel de altura */
        float e0 = ELEV_MIN + (PI / 2 - ELEV_MIN) * i / FAIXAS;
        float e1 = ELEV_MIN + (PI / 2 - ELEV_MIN) * (i + 1) / FAIXAS;
        float e[2];
        e[0] = e0; e[1] = e1;

        glBegin(GL_QUAD_STRIP);
        for (j = 0; j <= FATIAS; j++) {
            float az = 2.0f * PI * j / FATIAS;
            for (k = 0; k < 2; k++) {
                float u = sinf(e[k]);       /* 0 no horizonte, 1 no zênite */
                Cor c;
                if (u < 0.0f) u = 0.0f;
                u = powf(u, 0.6f);          /* faixa do horizonte mais larga */
                c = lerp(corHorizonte, corZenite, u);
                glColor3f(c.r, c.g, c.b);
                glVertex3f(cosf(e[k]) * cosf(az),
                           sinf(e[k]),
                           cosf(e[k]) * sinf(az));
            }
        }
        glEnd();
    }

    /* --- sol e lua: presos ao céu, não são billboards --- */
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor3f(1.0f, 1.0f, 1.0f);

    if (sinf(anguloSol * PI / 180.0f) > -0.2f) {        /* some abaixo do horizonte */
        glPushMatrix();
        glRotatef(25.0f, 1, 0, 0);                      /* a mesma inclinação da luz */
        glRotatef(anguloSol, 0, 0, 1);                  /* o ângulo que gira a luz */
        astro(texSol, 0.08f, 0.9f);
        glPopMatrix();
    }
    if (sinf(anguloSol * PI / 180.0f) < 0.2f) {
        glPushMatrix();
        glRotatef(25.0f, 1, 0, 0);
        glRotatef(anguloSol + 180.0f, 0, 0, 1);         /* lua: lado oposto ao sol */
        astro(texLua, 0.06f, 0.9f);
        glPopMatrix();
    }

    glDisable(GL_BLEND);
    glBindTexture(GL_TEXTURE_2D, atlas);

    glDepthMask(GL_TRUE);                   /* devolve o estado */
    glEnable(GL_CULL_FACE);
    glEnable(GL_TEXTURE_2D);
    glEnable(GL_FOG);
    glEnable(GL_LIGHTING);
    glPopMatrix();
}

/* ================================================================== */
/* SELEÇÃO DE BLOCOS                                                  */
/*                                                                    */
/* Como o jogo sabe qual bloco o jogador quer quebrar: um raio parte  */
/* da câmera na direção do olhar, e a primeira célula sólida da       */
/* matriz ao longo dele, dentro do alcance, é a escolhida. A mira é o */
/* centro da tela.                                                    */
/* ================================================================== */


Alvo alvo;                          /* calculado a cada quadro, em atualiza() */
int  inimigoMirado = -1;

/* ------------------------------------------------------------------ */
/* Percurso em grade (Amanatides e Woo)                               */
/* O raio é origem + t x direção, com a direção de comprimento 1, então */
/* t é a distância em blocos. Em cada eixo o algoritmo guarda:        */
/*   tX   o t em que o raio cruza a PRÓXIMA fronteira de célula em x  */
/*   dX   quanto t cresce para cruzar uma célula inteira em x (1/|dx|) */
/* (idem em y e z). A cada passo, cruza-se a fronteira mais próxima,  */
/* a de menor t, e só aquele eixo avança: soma de dX em tX e uma      */
/* célula a mais em x. O laço usa apenas somas e comparações, e visita */
/* exatamente as células atravessadas, em ordem, cada uma uma vez.    */
/*                                                                    */
/* Devolve 1 se achou um bloco selecionável (blocoSelecionavel) com   */
/* entrada em t entre inicio e fim. resultado recebe a célula         */
/* atingida (a que se quebra) e a célula visitada logo antes dela, vazia */
/* e encostada na face atingida (onde se coloca): sem calcular qual   */
/* face foi atingida. Células fora da matriz são só atravessadas.     */
/* ------------------------------------------------------------------ */

/* A água e a lava não são alvo: o raio passa por elas, como no Minecraft */
int blocoSelecionavel(int tipo)
{
    return tipo != VAZIO && tipo != AGUA && tipo != LAVA;
}

int percursoEmGrade(float ox, float oy, float oz, float dx, float dy, float dz,
                    float inicio, float fim, Alvo *resultado)
{
    int x = (int)floorf(ox), y = (int)floorf(oy), z = (int)floorf(oz);
    int passoX = dx > 0.0f ? 1 : -1;
    int passoY = dy > 0.0f ? 1 : -1;
    int passoZ = dz > 0.0f ? 1 : -1;
    float deltaX = dx != 0.0f ? fabsf(1.0f / dx) : INFINITO;
    float deltaY = dy != 0.0f ? fabsf(1.0f / dy) : INFINITO;
    float deltaZ = dz != 0.0f ? fabsf(1.0f / dz) : INFINITO;
    /* t até a primeira fronteira: distância até a face da célula, na
       direção em que o raio anda, dividida pela velocidade nesse eixo */
    float tX = dx > 0.0f ? (x + 1 - ox) / dx : dx < 0.0f ? (ox - x) / -dx : INFINITO;
    float tY = dy > 0.0f ? (y + 1 - oy) / dy : dy < 0.0f ? (oy - y) / -dy : INFINITO;
    float tZ = dz > 0.0f ? (z + 1 - oz) / dz : dz < 0.0f ? (oz - z) / -dz : INFINITO;
    float t;

    resultado->acertou = 0;

    for (;;) {
        int ax = x, ay = y, az = z;         /* a célula de onde estamos saindo */

        if (tX < tY && tX < tZ)  { t = tX; x += passoX; tX += deltaX; }
        else if (tY < tZ)        { t = tY; y += passoY; tY += deltaY; }
        else                     { t = tZ; z += passoZ; tZ += deltaZ; }

        if (t > fim) return 0;              /* passou do alcance */

        if (t >= inicio && dentroDoMundo(x, y, z) &&
            blocoSelecionavel(blocoNoMundo(x, y, z))) {
            resultado->acertou = 1;
            resultado->x = x;  resultado->y = y;  resultado->z = z;
            resultado->ax = ax; resultado->ay = ay; resultado->az = az;
            resultado->distancia = t;
            return 1;
        }
    }
}

/* ------------------------------------------------------------------ */
/* O raio da mira é o que passa pelo centro da tela:                  */
/*   primeira pessoa  sai dos olhos, na direção do olhar              */
/*   terceira pessoa  sai da câmera, na direção do alvo do gluLookAt  */
/*                    (a cabeça, inclinada pelo pitch), para a mira   */
/*                    apontar para onde se vê. O trecho entre a       */
/*                    câmera e o personagem é ignorado (inicio):      */
/*                    o alcance conta a partir da cabeça.             */
/* ------------------------------------------------------------------ */

void raioDaMira(float *ox, float *oy, float *oz, float *dx, float *dy, float *dz,
                float *inicio, float *fim)
{
    posicaoDoOlho(ox, oy, oz);
    direcaoDoOlhar(dx, dy, dz);
    *inicio = 0.0f;

    if (modoCamera == TERCEIRA_PESSOA) {
        float alvoX, alvoY, alvoZ, vx, vy, vz, comprimento;

        alvoDaCamera(&alvoX, &alvoY, &alvoZ);
        vx = alvoX - *ox; vy = alvoY - *oy; vz = alvoZ - *oz;
        comprimento = sqrtf(vx * vx + vy * vy + vz * vz);

        *dx = vx / comprimento;
        *dy = vy / comprimento;
        *dz = vz / comprimento;
        *inicio = comprimento;
    }
    *fim = *inicio + ALCANCE;
}

/* ------------------------------------------------------------------ */
/* Seleção do quadro: o bloco sob a mira e o inimigo sob a mira. Se o */
/* inimigo está mais perto que o bloco, é ele o alvo (ver Bloco 5).   */
/* Chamada a cada quadro, depois que a câmera e os inimigos se        */
/* moveram, e depois de cada edição do mundo.                         */
/* ------------------------------------------------------------------ */

void atualizaMira(void)
{
    float ox, oy, oz, dx, dy, dz, inicio, fim;
    float melhor;
    int i;

    raioDaMira(&ox, &oy, &oz, &dx, &dy, &dz, &inicio, &fim);
    percursoEmGrade(ox, oy, oz, dx, dy, dz, inicio, fim, &alvo);

    inimigoMirado = -1;
    melhor = alvo.acertou ? alvo.distancia : INFINITO;

    for (i = 0; i < numInimigos; i++) {
        const Inimigo *e = &inimigos[i];
        float minimo[3] = { e->x - LARGURA_INIMIGO / 2.0f, e->y,
                            e->z - LARGURA_INIMIGO / 2.0f };
        float maximo[3] = { e->x + LARGURA_INIMIGO / 2.0f, e->y + ALTURA_INIMIGO,
                            e->z + LARGURA_INIMIGO / 2.0f };
        float t;

        if (raioContraCaixa(ox, oy, oz, dx, dy, dz, minimo, maximo, &t) &&
            t >= inicio && t <= fim && t < melhor) {
            melhor = t;
            inimigoMirado = i;
        }
    }
}

/* ------------------------------------------------------------------ */
/* Contorno do bloco selecionado: as 12 arestas de um cubo em arame,  */
/* pretas, com textura, iluminação e neblina desligadas. O cubo é     */
/* FOLGA_CONTORNO maior que o bloco em todos os lados: linhas         */
/* exatamente sobre as faces empatariam com elas no buffer de         */
/* profundidade e piscariam. Desenhado depois de toda a cena.         */
/* ------------------------------------------------------------------ */

static const int arestasDoCubo[12][2][3] = {
    { {0,0,0}, {1,0,0} }, { {0,1,0}, {1,1,0} }, { {0,0,1}, {1,0,1} }, { {0,1,1}, {1,1,1} },
    { {0,0,0}, {0,1,0} }, { {1,0,0}, {1,1,0} }, { {0,0,1}, {0,1,1} }, { {1,0,1}, {1,1,1} },
    { {0,0,0}, {0,0,1} }, { {1,0,0}, {1,0,1} }, { {0,1,0}, {0,1,1} }, { {1,1,0}, {1,1,1} },
};

void desenhaContorno(void)
{
    int i;

    if (!alvo.acertou || inimigoMirado >= 0) return;    /* nada a destacar */

    glDisable(GL_TEXTURE_2D);
    glDisable(GL_LIGHTING);
    glDisable(GL_FOG);
    glLineWidth(2.0f);
    glColor3f(0.0f, 0.0f, 0.0f);

    glPushMatrix();
    glTranslatef(alvo.x - FOLGA_CONTORNO, alvo.y - FOLGA_CONTORNO,
                 alvo.z - FOLGA_CONTORNO);
    glScalef(1.0f + 2.0f * FOLGA_CONTORNO, 1.0f + 2.0f * FOLGA_CONTORNO,
             1.0f + 2.0f * FOLGA_CONTORNO);
    glBegin(GL_LINES);
    for (i = 0; i < 12; i++) {
        glVertex3f((float)arestasDoCubo[i][0][0], (float)arestasDoCubo[i][0][1],
                   (float)arestasDoCubo[i][0][2]);
        glVertex3f((float)arestasDoCubo[i][1][0], (float)arestasDoCubo[i][1][1],
                   (float)arestasDoCubo[i][1][2]);
    }
    glEnd();
    glPopMatrix();

    glEnable(GL_TEXTURE_2D);                /* a mão é desenhada em seguida */
    glEnable(GL_LIGHTING);
    glEnable(GL_FOG);
}


/* ================================================================== */
/* EDIÇÃO DO MUNDO                                                    */
/*                                                                    */
/* Editar o mundo é só alterar a matriz: quebrar grava VAZIO na célula */
/* atingida, e colocar grava o tipo escolhido na célula anterior. O   */
/* desenho, a colisão e a remoção de faces ocultas já consultam a     */
/* matriz a cada quadro (nada é guardado antes), então refletem a     */
/* mudança sem código extra; não há faces calculadas para refazer.    */
/* ================================================================== */


/* O tipo colocado é o do espaço escolhido na barra de itens da
   semana 10 (teclas 1 a 9 ou roda do mouse): tiposItens[itemSelecionado]. */

/* Botão esquerdo: a célula atingida vira ar e um item do mesmo tipo
   aparece no meio dela. Cai se não houver apoio embaixo. */
void quebraBloco(void)
{
    int tipo = blocoNoMundo(alvo.x, alvo.y, alvo.z);

    colocaBloco(VAZIO, alvo.x, alvo.y, alvo.z);
    registraAlteracao(alvo.x, alvo.y, alvo.z, VAZIO);   /* lembrada ao regerar */
    if (tipo != VAZIO)                      /* som e fragmentos (semana 11) */
        s11_break(tipo, (float)alvo.x, (float)alvo.y, (float)alvo.z);
    criaItem(tipo, alvo.x + 0.5f, alvo.y + 0.5f - LADO_ITEM / 2.0f, alvo.z + 0.5f);
    atualizaMira();                         /* há outra coisa sob a mira agora */
}

/* 1 se a caixa, com os pés em (x, y, z), ocupa parte da célula (cx, cy,
   cz): as mesmas contas de caixaLivre, para uma célula só */
static int caixaNaCelula(float x, float y, float z, float largura, float altura,
                         int cx, int cy, int cz)
{
    float meia = largura / 2.0f;

    return cx >= (int)floorf(x - meia) && cx <= (int)floorf(x + meia - FOLGA) &&
           cy >= (int)floorf(y)        && cy <= (int)floorf(y + altura - FOLGA) &&
           cz >= (int)floorf(z - meia) && cz <= (int)floorf(z + meia - FOLGA);
}

/* Botão direito: o bloco escolhido vai para a célula anterior, se ela
   estiver livre (ar, água ou lava) e ninguém, nem o personagem nem um
   inimigo, estiver dentro dela. Só essa célula é testada: um inimigo
   preso em outro lugar não impede a construção. */
void colocaBlocoMirado(void)
{
    int tipo = tiposItens[itemSelecionado];
    int anterior, i;

    if (!dentroDoMundo(alvo.ax, alvo.ay, alvo.az)) return;
    anterior = blocoNoMundo(alvo.ax, alvo.ay, alvo.az);
    if (anterior != VAZIO && anterior != AGUA && anterior != LAVA) return;
    if (CONSOME_ITENS && contagem[tipo] <= 0) return;

    if (caixaNaCelula(jogadorX, jogadorY, jogadorZ, LARGURA_JOGADOR,
                      ALTURA_JOGADOR, alvo.ax, alvo.ay, alvo.az)) return;
    for (i = 0; i < numInimigos; i++)
        if (caixaNaCelula(inimigos[i].x, inimigos[i].y, inimigos[i].z,
                          LARGURA_INIMIGO, ALTURA_INIMIGO,
                          alvo.ax, alvo.ay, alvo.az)) return;

    colocaBloco(tipo, alvo.ax, alvo.ay, alvo.az);
    registraAlteracao(alvo.ax, alvo.ay, alvo.az, tipo);  /* lembrada ao regerar */
    s11_place(tipo, (float)alvo.ax, (float)alvo.ay, (float)alvo.az);  /* som */

    if (CONSOME_ITENS) {
        contagem[tipo]--;
        tituloSujo = 1;
    }
    atualizaMira();
}

/* Um clique, por evento (glutMouseFunc): o esquerdo ataca o inimigo sob
   a mira, se houver (ele só é alvo se estiver mais perto que o bloco), e
   senão começa a quebrar o bloco, o que continua enquanto o botão estiver
   segurado (atualizaQuebra). Um clique que atacou não quebra nada, mesmo
   segurado: o bloco atrás do inimigo fica inteiro. O direito coloca. Usa
   o resultado do quadro. */
void cliqueEdicao(int botao)
{
    if (botao == GLUT_LEFT_BUTTON) {
        quebrando = inimigoMirado < 0;
        iniciaGolpe();
        if (ferramenta == FERRAMENTA_ESPADA) s11_efeito("sons/espada.wav");
        if (inimigoMirado >= 0)  atacaInimigo(inimigoMirado);
    } else if (botao == GLUT_RIGHT_BUTTON && alvo.acertou) {
        iniciaGolpe();
        colocaBlocoMirado();
    }
}


/* ================================================================== */
/* ITENS                                                              */
/*                                                                    */
/* Quebrar um bloco solta um item: um cubo pequeno e giratório, do    */
/* mesmo tipo, guardado no vetor itens[]. Ele cai com a mesma física  */
/* do personagem (sem pulo) e é recolhido quando o personagem chega   */
/* perto: sai do vetor e o contador do tipo aumenta.                  */
/* ================================================================== */


Item itens[MAX_ITENS];
int  numItens = 0;
int  contagem[NUM_TIPOS];

/* x e z são o centro; y, a base do cubo */
void criaItem(int tipo, float x, float y, float z)
{
    Item *it;

    if (numItens < MAX_ITENS) {
        it = &itens[numItens++];
    } else {                                /* vetor cheio: sai o mais velho */
        int i;
        it = &itens[0];
        for (i = 1; i < numItens; i++)
            if (itens[i].idade > it->idade) it = &itens[i];
    }
    it->x = x;  it->y = y;  it->z = z;
    it->vy = 0.0f;
    it->idade = 0.0f;
    it->tipo = tipo;
}

/* 1 se toda a base de uma caixa está em pedaços gerados */
static int baseGerada(float x, float z, float largura)
{
    float meia = largura / 2.0f;
    int px0 = pedacoDe((int)floorf(x - meia)), px1 = pedacoDe((int)floorf(x + meia));
    int pz0 = pedacoDe((int)floorf(z - meia)), pz1 = pedacoDe((int)floorf(z + meia));

    return pedacoEm(px0, pz0) && pedacoEm(px0, pz1) &&
           pedacoEm(px1, pz0) && pedacoEm(px1, pz1);
}

/* Física e coleta, a cada atualização. A queda é a do Bloco 4: v recebe
   g x dt, a posição recebe v x dt, e a colisão vertical apoia o item no
   topo do bloco. A remoção troca o item recolhido pelo último do vetor,
   sem deixar buraco; por isso o índice só avança quando nada é removido. */
void atualizaItens(float dt)
{
    int i = 0;

    while (i < numItens) {
        Item *it = &itens[i];
        int b, tentativas = 0;
        float dx, dy, dz;

        it->idade += dt;
        if (it->idade >= DURACAO_ITEM) {    /* abandonado: libera a vaga */
            itens[i] = itens[--numItens];
            continue;
        }
        /* longe, o chão não está gerado (conta como sólido, e o item
           subiria por ele): espera parado até o personagem voltar */
        if (!baseGerada(it->x, it->z, LADO_ITEM)) { i++; continue; }

        /* um bloco colocado sobre o item o enterraria: sobe até sair */
        while (!caixaLivre(it->x, it->y, it->z, LADO_ITEM, LADO_ITEM) &&
               tentativas++ < ALTURA_MUNDO)
            it->y += 1.0f;

        it->vy -= GRAVIDADE * dt;
        if (it->vy < -VELOCIDADE_QUEDA_MAXIMA) it->vy = -VELOCIDADE_QUEDA_MAXIMA;
        b = moveCaixa(&it->x, &it->y, &it->z, LADO_ITEM, LADO_ITEM,
                      0.0f, it->vy * dt, 0.0f);
        if (b & (BLOQ_BAIXO | BLOQ_CIMA)) it->vy = 0.0f;

        /* distância entre o centro do item e o do personagem */
        dx = it->x - jogadorX;
        dy = (it->y + LADO_ITEM / 2.0f) - (jogadorY + ALTURA_JOGADOR / 2.0f);
        dz = it->z - jogadorZ;

        if (it->idade >= ATRASO_COLETA &&
            dx * dx + dy * dy + dz * dz < RAIO_COLETA * RAIO_COLETA) {
            s11_collect(it->x, it->y, it->z);
            contagem[it->tipo]++;
            tituloSujo = 1;
            itens[i] = itens[--numItens];   /* sai do vetor; não avança i */
        } else {
            i++;
        }
    }
}

/* Cada item é o cubo de sempre (desenhaBloco), reduzido por glScalef e
   centrado na origem, girando em torno do eixo vertical e subindo e
   descendo de leve. O teste de alfa só descarta o vazado das folhas. */
void desenhaItens(void)
{
    int i;

    glEnable(GL_ALPHA_TEST);

    for (i = 0; i < numItens; i++) {
        const Item *it = &itens[i];
        float flutua = 0.1f + 0.05f * sinf(3.0f * it->idade);

        if (ehPlanta(it->tipo) || it->tipo == MACA) {   /* imagem (semana 8) */
            glPushMatrix();
            glTranslatef(it->x, it->y + flutua, it->z);
            glScalef(0.6f, 0.6f, 0.6f);
            glDisable(GL_CULL_FACE);
            desenhaItem(ehPlanta(it->tipo) ? celulaDaPlanta(it->tipo) : SEM_TEXTURA);
            glEnable(GL_CULL_FACE);
            glPopMatrix();
            continue;
        }

        glPushMatrix();
        glTranslatef(it->x, it->y + LADO_ITEM / 2.0f + flutua, it->z);
        glRotatef(90.0f * it->idade, 0.0f, 1.0f, 0.0f);
        glScalef(LADO_ITEM, LADO_ITEM, LADO_ITEM);
        glTranslatef(-0.5f, -0.5f, -0.5f);  /* o cubo vai de 0 a 1: centra */
        glAlphaFunc(GL_GREATER, 0.1f);      /* desenhaItem usa 0,5, que
                                               descartaria o vidro (0,4) */
        desenhaBloco(it->tipo, 1.0f, TODAS_FACES);
        glPopMatrix();
    }

    glDisable(GL_ALPHA_TEST);
}


/* ================================================================== */
/* INIMIGOS                                                           */
/*                                                                    */
/* Caixas articuladas (tronco, cabeça, braços e pernas), com a mesma  */
/* física do personagem. Perseguem o jogador, ferem por contato,      */
/* recuam quando atingidos e, sem vida, somem deixando um item. Só    */
/* surgem à noite.                                                    */
/* ================================================================== */


Inimigo inimigos[MAX_INIMIGOS];
int     numInimigos = 0;
int     vidaJogador = VIDA_JOGADOR;
float   invulnerabilidade = 0.0f;

/* ------------------------------------------------------------------ */
/* Raio contra caixa alinhada aos eixos, pelo método das placas. Em   */
/* cada eixo, o par de planos da caixa define o trecho do raio entre  */
/* eles, de t1 a t2. O raio acerta a caixa quando os trechos dos três */
/* eixos se sobrepõem: o maior dos começos é menor que o menor dos    */
/* fins. Um eixo paralelo ao raio não tem trecho: ou o raio está      */
/* dentro das duas placas (e o eixo não restringe nada), ou fora (e   */
/* erra). entrada recebe o t em que o raio entra na caixa.            */
/* ------------------------------------------------------------------ */

int raioContraCaixa(float ox, float oy, float oz, float dx, float dy, float dz,
                    const float minimo[3], const float maximo[3], float *entrada)
{
    const float origem[3]  = { ox, oy, oz };
    const float direcao[3] = { dx, dy, dz };
    float maiorInicio = 0.0f, menorFim = INFINITO;
    int eixo;

    for (eixo = 0; eixo < 3; eixo++) {
        float t1, t2;

        if (fabsf(direcao[eixo]) < 1e-8f) {
            if (origem[eixo] < minimo[eixo] || origem[eixo] > maximo[eixo])
                return 0;
            continue;
        }
        t1 = (minimo[eixo] - origem[eixo]) / direcao[eixo];
        t2 = (maximo[eixo] - origem[eixo]) / direcao[eixo];
        if (t1 > t2) { float troca = t1; t1 = t2; t2 = troca; }

        if (t1 > maiorInicio) maiorInicio = t1;
        if (t2 < menorFim)    menorFim = t2;
        if (maiorInicio > menorFim) return 0;       /* os trechos não se tocam */
    }
    *entrada = maiorInicio;
    return 1;
}

/* ------------------------------------------------------------------ */
/* Criação e remoção. A remoção troca o inimigo pelo último do vetor. */
/* ------------------------------------------------------------------ */

int criaInimigo(int tipo, float x, float y, float z)
{
    Inimigo *e;

    if (numInimigos >= MAX_INIMIGOS) return 0;
    e = &inimigos[numInimigos++];
    e->x = x;  e->y = y;  e->z = z;
    e->vy = 0.0f;  e->kx = 0.0f;  e->kz = 0.0f;
    e->yaw = 0.0f;
    e->fase = 0.0f;  e->amplitude = 0.0f;
    e->ferido = 0.0f;
    e->vida = VIDA_INIMIGO;
    e->tipo = tipo;
    e->puxada = 0.0f;
    e->recarga = INTERVALO_TIRO;
    e->pavio = 0.0f;
    return 1;
}

static void removeInimigo(int i)
{
    if (i < 0 || i >= numInimigos) return;
    inimigos[i] = inimigos[--numInimigos];
}

/* ------------------------------------------------------------------ */
/* Atualização de um inimigo, com o tempo de quadro dt:               */
/*   perseguição  vetor horizontal até o jogador, normalizado, vezes  */
/*                velocidade e dt; para a PARADA_INIMIGO do jogador.  */
/*                sentido é 1 (aproxima), 0 (para) ou -1 (recua), e   */
/*                cada tipo de inimigo decide o seu                   */
/*   orientação   yaw = atan2(dx, -dz): o inverso de direcaoDoOlhar,  */
/*                que dá (sen yaw, -cos yaw) para o yaw da câmera     */
/*   física       gravidade e colisão eixo a eixo, como o personagem; */
/*                bloqueado na horizontal e apoiado, ele pula (sobe   */
/*                degraus)                                            */
/*   recuo        velocidade extra horizontal que decai rápido        */
/*   animação     como a do personagem: a fase avança com a distância */
/*                andada e a amplitude cai a zero quando ele para     */
/* ------------------------------------------------------------------ */

void atualizaInimigo(Inimigo *e, float dt)
{
    float dx = jogadorX - e->x, dz = jogadorZ - e->z;
    float distancia = sqrtf(dx * dx + dz * dz);
    float mx = 0.0f, mz = 0.0f;
    float sentido = distancia > PARADA_INIMIGO ? 1.0f : 0.0f;
    float antesX = e->x, antesZ = e->z, andou;
    float vx, vz;
    int b;

    if (distancia > 0.001f)
        e->yaw = atan2f(dx, -dz) * 180.0f / PI;
    if (e->tipo == INIMIGO_ESQUELETO) sentido = comportaEsqueleto(e, distancia, dt);
    if (e->tipo == INIMIGO_CREEPER)   sentido = comportaCreeper(e, distancia, dt);
    if (distancia > 0.001f) {
        mx = sentido * dx / distancia;      /* direção unitária no chão */
        mz = sentido * dz / distancia;
    }

    vx = mx * VELOCIDADE_INIMIGO + e->kx;
    vz = mz * VELOCIDADE_INIMIGO + e->kz;
    e->kx -= e->kx * fminf(1.0f, 8.0f * dt);    /* o recuo se esgota */
    e->kz -= e->kz * fminf(1.0f, 8.0f * dt);

    e->vy -= GRAVIDADE * dt;
    if (e->vy < -VELOCIDADE_QUEDA_MAXIMA) e->vy = -VELOCIDADE_QUEDA_MAXIMA;

    b = moveCaixa(&e->x, &e->y, &e->z, LARGURA_INIMIGO, ALTURA_INIMIGO,
                  vx * dt, e->vy * dt, vz * dt);
    if (b & (BLOQ_BAIXO | BLOQ_CIMA)) e->vy = 0.0f;
    if ((b & BLOQ_BAIXO) && (b & (BLOQ_X | BLOQ_Z)) && (mx != 0.0f || mz != 0.0f))
        e->vy = VELOCIDADE_PULO;            /* um bloco na frente: pula */

    andou = sqrtf((e->x - antesX) * (e->x - antesX) +
                  (e->z - antesZ) * (e->z - antesZ));
    e->fase += andou * FASE_POR_BLOCO;
    if (andou > 0.0f) e->amplitude += VELOCIDADE_AMPLITUDE * dt;
    else              e->amplitude -= VELOCIDADE_AMPLITUDE * dt;
    if (e->amplitude > 1.0f) e->amplitude = 1.0f;
    if (e->amplitude < 0.0f) e->amplitude = 0.0f;

    if (e->ferido > 0.0f) e->ferido -= dt;
}

/* ------------------------------------------------------------------ */
/* Surgimento: sobre um bloco sólido de chão (nem água, nem lava, nem  */
/* folha, nem vidro, nem nuvem; plantas são atravessadas) onde a caixa do inimigo caiba, a pelo menos      */
/* DISTANCIA_SPAWN do jogador, para não aparecer diante dele.         */
/* Sorteia colunas do mapa e olha de cima para baixo.                 */
/* ------------------------------------------------------------------ */

/* y dos pés de um inimigo que surja na coluna (x, z), ou -1 */
static int chaoParaSurgir(int x, int z)
{
    int y;

    for (y = ALTURA_MUNDO - 1; y >= 0; y--) {
        int tipo = blocoNoMundo(x, y, z);

        if (tipo == VAZIO || tipo == NUVEM || ehPlanta(tipo)) continue;
        if (tipo == AGUA || tipo == LAVA || tipo == FOLHA || tipo == TRONCO || tipo == VIDRO)
            return -1;
        return caixaLivre(x + 0.5f, (float)(y + 1), z + 0.5f,
                          LARGURA_INIMIGO, ALTURA_INIMIGO) ? y + 1 : -1;
    }
    return -1;
}

static float tempoSurgir = INTERVALO_SPAWN;
static float tempoSumir  = 1.0f;

static void surgeEDesaparece(float dt)
{
    int tentativa, i = 0;

    /* quem ficou para trás some e libera a vaga, para outros surgirem
       perto do personagem */
    while (i < numInimigos) {
        float dx = inimigos[i].x - jogadorX, dz = inimigos[i].z - jogadorZ;
        if (dx * dx + dz * dz > DISTANCIA_SUMIR * DISTANCIA_SUMIR) removeInimigo(i);
        else i++;
    }

    if (!ehNoite()) {
        if (DESAPARECEM_DE_DIA && numInimigos > 0) {
            tempoSumir -= dt;               /* um por segundo, sem item */
            if (tempoSumir <= 0.0f) {
                removeInimigo(0);
                tempoSumir = 1.0f;
            }
        }
        return;
    }

    if (numInimigos >= MAX_INIMIGOS) {      /* a contagem só corre com vaga */
        tempoSurgir = INTERVALO_SPAWN;
        return;
    }
    tempoSurgir -= dt;
    if (tempoSurgir > 0.0f) return;
    tempoSurgir = INTERVALO_SPAWN;

    for (tentativa = 0; tentativa < 20; tentativa++) {
        /* perto do personagem, até 16 colunas para cada lado; o rand()
           serve aqui: o lugar em que o zumbi surge não precisa se repetir */
        int sorteio = rand() % 4;       /* metade zumbis, 1/4 de cada outro */
        int x = (int)floorf(jogadorX) + rand() % 33 - 16;
        int z = (int)floorf(jogadorZ) + rand() % 33 - 16;
        float dx = x + 0.5f - jogadorX, dz = z + 0.5f - jogadorZ;
        int y;

        if (dx * dx + dz * dz < DISTANCIA_SPAWN * DISTANCIA_SPAWN) continue;
        y = chaoParaSurgir(x, z);
        if (y < 0) continue;
        criaInimigo(sorteio == 0 ? INIMIGO_ESQUELETO :
                    sorteio == 1 ? INIMIGO_CREEPER : INIMIGO_ZUMBI,
                    x + 0.5f, (float)y, z + 0.5f);
        return;
    }
}

/* O personagem volta ao início com a vida cheia, e os inimigos somem */
void reapareceJogador(void)
{
    posicaoInicial();                       /* gera o início e põe no chão */
    vidaJogador = VIDA_JOGADOR;
    invulnerabilidade = 2.0f;
    numInimigos = 0;
    inimigoMirado = -1;                     /* o da mira não existe mais */
    tempoSurgir = INTERVALO_SPAWN;
    tempoSumir = 1.0f;
    tituloSujo = 1;
}

/* ------------------------------------------------------------------ */
/* Todos os inimigos, a cada atualização. O contato é a sobreposição  */
/* da caixa do inimigo com a do personagem (o teste da semana 5, nos  */
/* três eixos). Cada contato tira vida e liga uma invulnerabilidade   */
/* curta, para a vida não cair em todos os quadros seguidos.          */
/* ------------------------------------------------------------------ */

void atualizaInimigos(float dt)
{
    int i;

    surgeEDesaparece(dt);
    if (invulnerabilidade > 0.0f) invulnerabilidade -= dt;

    /* o jogador pode morrer no meio do laço: o resto já não age */
    for (i = 0; i < numInimigos && estadoJogo == ESTADO_JOGANDO; i++) {
        Inimigo *e = &inimigos[i];

        atualizaInimigo(e, dt);

        if (e->pavio >= TEMPO_PAVIO) {
            float x = e->x, y = e->y, z = e->z;
            removeInimigo(i--);             /* o último do vetor veio para cá */
            explode(x, y, z);
            continue;
        }

        if (e->tipo == INIMIGO_ZUMBI && invulnerabilidade <= 0.0f &&
            fabsf(e->x - jogadorX) < LARGURA_INIMIGO / 2.0f + LARGURA_JOGADOR / 2.0f &&
            fabsf(e->z - jogadorZ) < LARGURA_INIMIGO / 2.0f + LARGURA_JOGADOR / 2.0f &&
            e->y < jogadorY + ALTURA_JOGADOR && jogadorY < e->y + ALTURA_INIMIGO) {
            invulnerabilidade = INVULNERAVEL_TEMPO;
            danoJogador(DANO_CONTATO, CAUSA_INIMIGO);
        }
    }
}

/* Golpe do jogador: tira vida e empurra o inimigo para longe do jogador,
   com um saltinho. Sem vida, ele sai do vetor e deixa um item. */
void atacaInimigo(int i)
{
    Inimigo *e;
    float dx, dz, distancia;
    int   espada = ferramenta == FERRAMENTA_ESPADA;
    float recuo = RECUO_HORIZONTAL * (espada ? RECUO_ESPADA : 1.0f);

    if (i < 0 || i >= numInimigos) return;  /* a mira pode ser de um quadro antes */
    e = &inimigos[i];
    dx = e->x - jogadorX;
    dz = e->z - jogadorZ;
    distancia = sqrtf(dx * dx + dz * dz);

    if (distancia < 0.001f) { dx = 0.0f; dz = -1.0f; distancia = 1.0f; }

    s11_hit(e->x, e->y + 1.0f, e->z);       /* som e fragmentos (semana 11) */
    e->vida -= espada ? DANO_ESPADA : DANO_ATAQUE;
    e->ferido = 0.3f;
    e->kx = dx / distancia * recuo;
    e->kz = dz / distancia * recuo;
    e->vy = RECUO_VERTICAL;

    if (e->vida <= 0) {
        abates++;                           /* só conta o que o jogador matou */
        criaItem(e->tipo == INIMIGO_ESQUELETO ? ESQUELETO_OSSO :
                 e->tipo == INIMIGO_CREEPER   ? CREEPER_PELE : ZUMBI_PELE,
                 e->x, e->y, e->z);
        removeInimigo(i);
        atualizaMira();                     /* o índice mirado mudou */
    }
}

/* ------------------------------------------------------------------ */
/* Desenho hierárquico. O inimigo inteiro é levado aos pés e girado   */
/* por -yaw, como o personagem; cada peça é posicionada em relação a  */
/* isso, então mover o tronco move tudo. As pernas e os braços são    */
/* desenhados por membro(): pendurados abaixo da origem, girados e    */
/* só então levados à articulação, para girarem em torno do quadril   */
/* e do ombro, e não do próprio centro (a ordem das transformações    */
/* não comuta: ver membro()).                                         */
/*                                                                    */
/*   y 1.8   cabeça                                                   */
/*   y 1.4   ombro: tronco e braços (estendidos para a frente)        */
/*   y 0.7   quadril: pernas, em fases opostas                        */
/*   y 0     pés                                                      */
/* ------------------------------------------------------------------ */

void desenhaInimigo(const Inimigo *e)
{
    int pele   = e->ferido > 0.0f ? ZUMBI_DANO : ZUMBI_PELE;
    int camisa = e->ferido > 0.0f ? ZUMBI_DANO : ZUMBI_CAMISA;
    int calca  = e->ferido > 0.0f ? ZUMBI_DANO : ZUMBI_CALCA;
    float quadril = COMPRIMENTO_MEMBRO;
    float ombro   = 2.0f * COMPRIMENTO_MEMBRO;
    float angulo  = BALANCO_MAXIMO * e->amplitude * sinf(e->fase);

    if (e->tipo == INIMIGO_ESQUELETO) { desenhaEsqueleto(e); return; }
    if (e->tipo == INIMIGO_CREEPER)   { desenhaCreeper(e); return; }

    glPushMatrix();
    glTranslatef(e->x, e->y, e->z);
    glRotatef(-e->yaw, 0.0f, 1.0f, 0.0f);   /* frente do inimigo = -z local */

    membro(-0.1f, quadril,  angulo, 0.18f, calca, calca, 0.1f);
    membro( 0.1f, quadril, -angulo, 0.18f, calca, calca, 0.1f);

    caixa(camisa, -0.2f, quadril, -0.1f, 0.4f, COMPRIMENTO_MEMBRO, 0.2f);

    /* braços para a frente (90 graus), balançando um pouco */
    membro(-0.26f, ombro, 90.0f + 0.3f * angulo, 0.12f, camisa, pele, 0.3f);
    membro( 0.26f, ombro, 90.0f - 0.3f * angulo, 0.12f, camisa, pele, 0.3f);

    caixa(pele, -0.2f, ombro, -0.2f, 0.4f, 0.4f, 0.4f);
    caixa(OLHO, -0.13f, ombro + 0.2f, -0.205f, 0.1f, 0.06f, 0.01f);
    caixa(OLHO,  0.03f, ombro + 0.2f, -0.205f, 0.1f, 0.06f, 0.01f);

    glPopMatrix();
}


/* ================================================================== */
/* DIA E NOITE                                                        */
/*                                                                    */
/* O relógio é o ângulo do sol da semana 8 (anguloSol, atualizado em  */
/* atualiza()). A altura do sol é sen(ângulo): positiva de dia,       */
/* negativa à noite. Os inimigos usam isto para saber quando surgir.  */
/* ================================================================== */


int ehNoite(void)
{
    return sinf(anguloSol * PI / 180.0f) < -0.15f;
}


/* ================================================================== */
/* COMBATE E OBJETIVO                                                 */
/*                                                                    */
/* Dano e morte do jogador, ferramentas na mão, inimigos novos e o    */
/* desafio de sobreviver às noites. As funções abaixo são chamadas    */
/* uma vez por quadro, por atualiza(), desenha(), desenhaInterface()  */
/* e teclado().                                                       */
/* ================================================================== */


int   causaDaMorte = CAUSA_INIMIGO;
float clarao = 0.0f;

/* O jogo para e o cursor fica livre para os botões da tela final */
static void terminaPartida(EstadoJogo fim)
{
    estadoJogo = fim;
    botaoSelecionado = 0;
    soltaEntradas();
    liberaCursor();
}

/* Todo dano do jogador passa por aqui. Com a vida em zero, abre a tela
   de morte. Quem chama decide se a invulnerabilidade vale. */
void danoJogador(int quantidade, int causa)
{
    if (estadoJogo != ESTADO_JOGANDO) return;   /* já morreu neste quadro */
    vidaJogador -= quantidade;
    if (vidaJogador < 0) vidaJogador = 0;
    causaDaMorte = causa;
    clarao = DURACAO_CLARAO;
    tituloSujo = 1;
    s11_dano_jogador(vidaJogador == 0);
    if (vidaJogador == 0) terminaPartida(ESTADO_MORTO);
}

/* Queda: altura é a distância do ponto mais alto até o chão (ver
   moveJogador), e não depende do tempo de quadro. Cada bloco além de
   ALTURA_SEM_DANO tira 1 de vida, arredondando. Água e lava amortecem:
   dentro delas a contagem recomeça. */
void danoDeQueda(float altura)
{
    int dano = (int)floorf(altura - ALTURA_SEM_DANO + 0.5f);

    if (dano <= 0) return;
    s11_efeito("sons/queda.wav");
    danoJogador(dano, CAUSA_QUEDA);
}


/* ------------------------------------------------------------------ */
/* Ferramentas                                                        */
/* Segurar o botão esquerdo enche progressoQuebra; em 1, o bloco      */
/* quebra. O tempo de cada tipo está em tempoParaQuebrar, e a picareta */
/* o divide por FATOR_PICARETA nos blocos de pedra. Mudar de alvo     */
/* recomeça a contagem.                                               */
/* ------------------------------------------------------------------ */

int   ferramenta = FERRAMENTA_MAO;
int   quebrando = 0;
float progressoQuebra = 0.0f;
static float golpe = 0.0f;              /* s restantes da animação */

void iniciaGolpe(void) { golpe = DURACAO_GOLPE; }

float anguloGolpe(void) { return 80.0f * sinf(PI * golpe / DURACAO_GOLPE); }

/* segundos segurando o botão até o bloco quebrar */
static float tempoParaQuebrar(int tipo)
{
    float rocha = ferramenta == FERRAMENTA_PICARETA ? 1.0f / FATOR_PICARETA : 1.0f;

    if (ehPlanta(tipo)) return 0.05f;
    switch (tipo) {
        case PEDRA:   return 2.4f * rocha;
        case TIJOLO:  return 2.7f * rocha;
        case ARENITO: return 1.8f * rocha;
        case TRONCO: case TABUAS: case ARGILA: return 1.2f;
        case FOLHA: case NUVEM:                return 0.25f;
        case VIDRO: case LANTERNA: case NEVE:  return 0.4f;
        default:      return 0.6f;      /* terra, grama, areia e cacto */
    }
}

static void atualizaQuebra(float dt)
{
    static int x, y, z;                 /* o bloco a que o progresso se refere */

    if (!quebrando || !alvo.acertou || inimigoMirado >= 0) {
        progressoQuebra = 0.0f;
        return;
    }
    if (alvo.x != x || alvo.y != y || alvo.z != z) {
        x = alvo.x; y = alvo.y; z = alvo.z;
        progressoQuebra = 0.0f;
    }
    if (golpe <= 0.0f) iniciaGolpe();   /* o braço bate enquanto quebra */

    progressoQuebra += dt / tempoParaQuebrar(blocoNoMundo(x, y, z));
    if (progressoQuebra >= 1.0f) {
        progressoQuebra = 0.0f;
        quebraBloco();
    }
}

/* Cada ferramenta é um desenho de pixels, como o coração da vida, em que
   cada pixel vira um cubinho colorido. A linha 0 é a de cima.
     M m madeira   P p pedra   A a lâmina   G guarda   . vazio */
static const char *desenhoPicareta[] = {
    "..PPpPP..",
    ".PpPMPpP.",
    "PP..m..PP",
    "P...M...P",
    "....m....",
    "....M....",
    "....m....",
    "....M....",
    "....m....",
    "....M....",
};
static const char *desenhoEspada[] = {
    "..a..",
    ".aAA.",
    ".aAA.",
    ".aAA.",
    ".aAA.",
    ".aAA.",
    ".aAA.",
    ".aAA.",
    "GGGGG",
    "..M..",
    "..m..",
    "..M..",
};

#define LADO_CUBINHO 0.06f

static void desenhaFerramenta(void)
{
    int picareta = ferramenta == FERRAMENTA_PICARETA;
    const char **desenho = picareta ? desenhoPicareta : desenhoEspada;
    int linhas  = picareta ? 10 : 12;
    int colunas = picareta ? 9 : 5;
    int i, j, f, v;

    if (ferramenta == FERRAMENTA_MAO) return;

    aplicaMaterial(VAZIO);
    glDisable(GL_TEXTURE_2D);
    glBegin(GL_QUADS);
    for (i = 0; i < linhas; i++)
        for (j = 0; j < colunas; j++) {
            switch (desenho[i][j]) {
                case 'M': glColor3f(0.42f, 0.28f, 0.14f); break;
                case 'm': glColor3f(0.55f, 0.38f, 0.20f); break;
                case 'P': glColor3f(0.48f, 0.49f, 0.52f); break;
                case 'p': glColor3f(0.70f, 0.71f, 0.74f); break;
                case 'A': glColor3f(0.62f, 0.72f, 0.80f); break;
                case 'a': glColor3f(0.88f, 0.94f, 0.98f); break;
                case 'G': glColor3f(0.75f, 0.58f, 0.18f); break;
                default:  continue;
            }
            for (f = 0; f < 6; f++) {
                glNormal3fv(normaisDaFace[f]);
                for (v = 0; v < 4; v++)     /* a mão segura o 2º cubinho do cabo */
                    glVertex3f((j - colunas / 2.0f + verticesDaFace[f][v][0]) * LADO_CUBINHO,
                               (linhas - 2.5f - i + verticesDaFace[f][v][1]) * LADO_CUBINHO,
                               (verticesDaFace[f][v][2] - 0.5f) * LADO_CUBINHO);
            }
        }
    glEnd();
    glEnable(GL_TEXTURE_2D);
}

/* ------------------------------------------------------------------ */
/* Flechas                                                            */
/* Vetor fixo, como os itens: cada uma tem posição e velocidade, e a  */
/* gravidade curva o voo. O deslocamento do quadro é dividido em      */
/* passos curtos, para ela não pular um bloco ou o jogador. Num bloco, */
/* fica cravada por alguns segundos.                                  */
/* ------------------------------------------------------------------ */

typedef struct {
    float x, y, z, vx, vy, vz;      /* x, y, z: a ponta */
    float presa;                    /* s até sumir; 0 voando */
} Flecha;

static Flecha flechas[MAX_FLECHAS];
static int numFlechas = 0;

/* O tempo de voo na horizontal é d / v; a velocidade vertical é a que
   leva à altura do peito do jogador nesse tempo, com a gravidade:
   dy = vy t - g t^2 / 2. O sorteio faz o esqueleto errar às vezes. */
static void atiraFlecha(const Inimigo *e)
{
    float ry = e->yaw * PI / 180.0f;
    Flecha *f;
    float dx, dy, dz, t;

    if (numFlechas >= MAX_FLECHAS) return;
    f = &flechas[numFlechas++];
    f->x = e->x + 0.8f * sinf(ry);
    f->y = e->y + 1.35f;
    f->z = e->z - 0.8f * cosf(ry);
    dx = jogadorX - f->x;
    dy = jogadorY + 1.1f - f->y;
    dz = jogadorZ - f->z;
    t = fmaxf(0.05f, sqrtf(dx * dx + dz * dz) / VELOCIDADE_FLECHA);
    f->vx = dx / t + (rand() % 101 - 50) / 50.0f;       /* até 1 bloco/s */
    f->vy = dy / t + 0.5f * GRAVIDADE_FLECHA * t;
    f->vz = dz / t + (rand() % 101 - 50) / 50.0f;
    f->presa = 0.0f;
    s11_efeito("sons/arco.wav");
}

/* 1 se a flecha deve sair do vetor */
static int moveFlecha(Flecha *f, float dt)
{
    float velocidade = sqrtf(f->vx * f->vx + f->vy * f->vy + f->vz * f->vz);
    int passos = (int)ceilf(velocidade * dt / 0.2f), i;

    if (f->presa > 0.0f) return (f->presa -= dt) <= 0.0f;

    f->vy -= GRAVIDADE_FLECHA * dt;
    for (i = 0; i < passos; i++) {
        f->x += f->vx * dt / passos;
        f->y += f->vy * dt / passos;
        f->z += f->vz * dt / passos;

        if (fabsf(f->x - jogadorX) < LARGURA_JOGADOR / 2.0f &&
            fabsf(f->z - jogadorZ) < LARGURA_JOGADOR / 2.0f &&
            f->y > jogadorY && f->y < jogadorY + ALTURA_JOGADOR) {
            s11_efeito("sons/flecha.wav");
            if (invulnerabilidade <= 0.0f) {
                invulnerabilidade = INVULNERAVEL_TEMPO;
                danoJogador(DANO_FLECHA, CAUSA_FLECHA);
            }
            return 1;
        }
        if (blocoSolido((int)floorf(f->x), (int)floorf(f->y), (int)floorf(f->z))) {
            s11_efeito("sons/flecha.wav");
            f->presa = TEMPO_FLECHA_PRESA;
            return 0;
        }
    }
    s11_rastro(f->x, f->y, f->z);
    return 0;
}

static void atualizaFlechas(float dt)
{
    int i = 0;

    while (i < numFlechas)
        if (moveFlecha(&flechas[i], dt)) flechas[i] = flechas[--numFlechas];
        else i++;
}

/* Uma barra de seção quadrada do ponto a ao ponto b: gira o eixo z até a
   direção de b - a. Serve às flechas, ao arco e aos braços dobrados. */
static void barra(int tipo, float ax, float ay, float az,
                  float bx, float by, float bz, float lado)
{
    float dx = bx - ax, dy = by - ay, dz = bz - az;
    float comprimento = sqrtf(dx * dx + dy * dy + dz * dz);

    if (comprimento < 0.001f) return;
    glPushMatrix();
    glTranslatef(ax, ay, az);
    glRotatef(atan2f(dx, dz) * 180.0f / PI, 0.0f, 1.0f, 0.0f);
    glRotatef(-asinf(dy / comprimento) * 180.0f / PI, 1.0f, 0.0f, 0.0f);
    caixa(tipo, -lado / 2.0f, -lado / 2.0f, 0.0f, lado, lado, comprimento);
    glPopMatrix();
}

/* flecha com a ponta em (x, y, z), apontada por (dx, dy, dz), unitário */
static void desenhaFlecha(float x, float y, float z, float dx, float dy, float dz)
{
    barra(FLECHA_HASTE, x - 0.70f * dx, y - 0.70f * dy, z - 0.70f * dz, x, y, z, 0.035f);
    barra(FLECHA_PENA,  x - 0.72f * dx, y - 0.72f * dy, z - 0.72f * dz,
          x - 0.55f * dx, y - 0.55f * dy, z - 0.55f * dz, 0.08f);
    barra(ESQUELETO_SOMBRA, x - 0.08f * dx, y - 0.08f * dy, z - 0.08f * dz,
          x + 0.02f * dx, y + 0.02f * dy, z + 0.02f * dz, 0.06f);
}

void desenhaFlechas(void)
{
    int i;

    for (i = 0; i < numFlechas; i++) {
        const Flecha *f = &flechas[i];
        float v = sqrtf(f->vx * f->vx + f->vy * f->vy + f->vz * f->vz);
        desenhaFlecha(f->x, f->y, f->z, f->vx / v, f->vy / v, f->vz / v);
    }
}

/* ------------------------------------------------------------------ */
/* Esqueleto                                                          */
/* Mantém-se entre DISTANCIA_MIN_ARCO e DISTANCIA_MAX_ARCO do jogador. */
/* Enquanto o vê, puxa a corda (puxada vai de 0 a 1) e atira.         */
/* ------------------------------------------------------------------ */

/* 1 se nenhum bloco sólido separa o arco do peito do jogador */
static int enxergaJogador(const Inimigo *e, float distancia)
{
    /* a distância recebida é a do chão; com o desnível, um piso entre os
       dois também é testado */
    float desnivel = jogadorY - 0.25f - e->y;
    float caminho = sqrtf(distancia * distancia + desnivel * desnivel);
    int passos = (int)(caminho / 0.25f) + 1, i;

    for (i = 1; i < passos; i++) {
        float t = (float)i / passos;
        if (blocoSolido((int)floorf(e->x + (jogadorX - e->x) * t),
                        (int)floorf(e->y + 1.35f + desnivel * t),
                        (int)floorf(e->z + (jogadorZ - e->z) * t)))
            return 0;
    }
    return 1;
}

/* devolve o sentido do movimento (ver atualizaInimigo) */
static float comportaEsqueleto(Inimigo *e, float distancia, float dt)
{
    if (e->recarga > 0.0f) e->recarga -= dt;

    if (distancia > ALCANCE_ARCO || !enxergaJogador(e, distancia)) {
        e->puxada = 0.0f;
        return 1.0f;                        /* procura uma posição melhor */
    }
    if (e->recarga <= 0.0f) {
        e->puxada += dt / TEMPO_PUXAR;
        if (e->puxada >= 1.0f) {
            atiraFlecha(e);
            e->puxada = 0.0f;
            e->recarga = INTERVALO_TIRO;
        }
    }
    if (distancia > DISTANCIA_MAX_ARCO) return 1.0f;
    if (distancia < DISTANCIA_MIN_ARCO) return -1.0f;
    return 0.0f;
}

/* Mesma hierarquia do zumbi, com ossos finos. O braço esquerdo segura o
   arco à frente; o direito leva a corda para trás conforme a puxada. */
static void desenhaEsqueleto(const Inimigo *e)
{
    int osso   = e->ferido > 0.0f ? ZUMBI_DANO : ESQUELETO_OSSO;
    int sombra = e->ferido > 0.0f ? ZUMBI_DANO : ESQUELETO_SOMBRA;
    float quadril = COMPRIMENTO_MEMBRO;
    float ombro   = 2.0f * COMPRIMENTO_MEMBRO;
    float angulo  = BALANCO_MAXIMO * e->amplitude * sinf(e->fase);
    float maoY = ombro - 0.05f, arcoZ = -0.72f;
    float cordaZ = arcoZ + 0.12f + 0.38f * e->puxada;   /* onde a mão segura a corda */
    int i;

    glPushMatrix();
    glTranslatef(e->x, e->y, e->z);
    glRotatef(-e->yaw, 0.0f, 1.0f, 0.0f);   /* frente do inimigo = -z local */

    membro(-0.1f, quadril,  angulo, 0.09f, osso, osso, 0.1f);
    membro( 0.1f, quadril, -angulo, 0.09f, osso, osso, 0.1f);

    /* bacia, coluna e costelas */
    caixa(osso,   -0.16f, quadril, -0.07f, 0.32f, 0.10f, 0.14f);
    caixa(sombra, -0.05f, quadril + 0.1f, -0.04f, 0.10f, 0.60f, 0.08f);
    for (i = 0; i < 4; i++)
        caixa(osso, -0.19f, quadril + 0.20f + 0.13f * i, -0.09f, 0.38f, 0.07f, 0.18f);

    /* cabeça: olhos e boca escuros */
    caixa(osso, -0.2f, ombro, -0.2f, 0.4f, 0.4f, 0.4f);
    caixa(ESQUELETO_SOMBRA, -0.14f, ombro + 0.18f, -0.205f, 0.1f, 0.08f, 0.01f);
    caixa(ESQUELETO_SOMBRA,  0.04f, ombro + 0.18f, -0.205f, 0.1f, 0.08f, 0.01f);
    caixa(ESQUELETO_SOMBRA, -0.10f, ombro + 0.07f, -0.205f, 0.2f, 0.04f, 0.01f);

    /* braços: o esquerdo esticado até o arco, o direito dobrado no cotovelo */
    barra(osso, -0.24f, maoY, 0.0f, -0.08f, maoY, arcoZ, 0.09f);
    barra(osso,  0.24f, maoY, 0.0f,  0.34f, maoY - 0.08f, cordaZ + 0.30f, 0.09f);
    barra(osso,  0.34f, maoY - 0.08f, cordaZ + 0.30f, -0.04f, maoY, cordaZ, 0.08f);

    /* arco em três trechos e corda em dois, das pontas até a mão direita */
    barra(ARCO, -0.08f, maoY - 0.22f, arcoZ, -0.08f, maoY + 0.22f, arcoZ, 0.06f);
    barra(ARCO, -0.08f, maoY + 0.20f, arcoZ, -0.08f, maoY + 0.50f, arcoZ + 0.12f, 0.05f);
    barra(ARCO, -0.08f, maoY - 0.20f, arcoZ, -0.08f, maoY - 0.50f, arcoZ + 0.12f, 0.05f);
    barra(FLECHA_PENA, -0.08f, maoY + 0.50f, arcoZ + 0.12f, -0.08f, maoY, cordaZ, 0.015f);
    barra(FLECHA_PENA, -0.08f, maoY - 0.50f, arcoZ + 0.12f, -0.08f, maoY, cordaZ, 0.015f);
    if (e->puxada > 0.0f)
        desenhaFlecha(-0.08f, maoY, cordaZ - 0.70f, 0.0f, 0.0f, -1.0f);

    glPopMatrix();
}

/* ------------------------------------------------------------------ */
/* Creeper                                                            */
/* Chega perto e acende o pavio: para, pisca e incha por TEMPO_PAVIO  */
/* segundos e explode. Se o jogador se afasta, o pavio se apaga aos   */
/* poucos e ele volta a perseguir.                                    */
/* ------------------------------------------------------------------ */

static float empurraoX = 0.0f, empurraoZ = 0.0f;    /* do jogador, blocos/s */

/* devolve o sentido do movimento (ver atualizaInimigo) */
static float comportaCreeper(Inimigo *e, float distancia, float dt)
{
    float altura = fabsf(jogadorY - e->y);

    if (e->pavio > 0.0f) {
        if (distancia > DISTANCIA_APAGA || altura > DISTANCIA_APAGA)
            e->pavio = fmaxf(0.0f, e->pavio - dt);
        else
            e->pavio += dt;
    } else if (distancia < DISTANCIA_ACENDE && altura < DISTANCIA_ACENDE) {
        e->pavio = dt;
        s11_efeito("sons/pavio.wav");
    }
    return e->pavio > 0.0f ? 0.0f : 1.0f;
}

/* Quebra os blocos numa esfera (sem soltar itens; o piso do mundo, a água
   e a lava ficam) e fere e empurra o jogador conforme a distância */
static void explode(float x, float y, float z)
{
    int cx = (int)floorf(x), cy = (int)floorf(y + 0.5f), cz = (int)floorf(z);
    int dx, dy, dz;
    float px = jogadorX - x, py = jogadorY - y, pz = jogadorZ - z;
    float distancia = sqrtf(px * px + py * py + pz * pz);
    float plano = fmaxf(0.001f, sqrtf(px * px + pz * pz));
    float forca = 1.0f - distancia / RAIO_EXPLOSAO;

    for (dx = -RAIO_CRATERA; dx <= RAIO_CRATERA; dx++)
        for (dy = -RAIO_CRATERA; dy <= RAIO_CRATERA; dy++)
            for (dz = -RAIO_CRATERA; dz <= RAIO_CRATERA; dz++) {
                int bx = cx + dx, by = cy + dy, bz = cz + dz;
                if (dx * dx + dy * dy + dz * dz > RAIO_CRATERA * RAIO_CRATERA) continue;
                if (by < 1 || !dentroDoMundo(bx, by, bz) ||
                    !blocoSelecionavel(blocoNoMundo(bx, by, bz))) continue;
                colocaBloco(VAZIO, bx, by, bz);
                registraAlteracao(bx, by, bz, VAZIO);
            }
    s11_explosao(x, y + 0.8f, z);

    if (forca <= 0.0f) return;
    empurraoX = px / plano * forca * EMPURRAO_EXPLOSAO;
    empurraoZ = pz / plano * forca * EMPURRAO_EXPLOSAO;
    velocidadeY = 8.0f * forca;
    danoJogador((int)ceilf(DANO_EXPLOSAO * forca), CAUSA_EXPLOSAO);
}

/* a velocidade extra da explosão, que se esgota como a dos inimigos */
static void atualizaEmpurrao(float dt)
{
    moveCaixa(&jogadorX, &jogadorY, &jogadorZ, LARGURA_JOGADOR, ALTURA_JOGADOR,
              empurraoX * dt, 0.0f, empurraoZ * dt);
    empurraoX -= empurraoX * fminf(1.0f, 4.0f * dt);
    empurraoZ -= empurraoZ * fminf(1.0f, 4.0f * dt);
}

/* Quatro pernas curtas, corpo alto, sem braços. Com o pavio aceso ele
   alterna entre a cor normal e a clara, cada vez mais rápido, e incha. */
static void desenhaCreeper(const Inimigo *e)
{
    float queima = e->pavio / TEMPO_PAVIO;
    int clara = e->pavio > 0.0f && sinf(e->pavio * (12.0f + 14.0f * queima)) > 0.0f;
    int pele = e->ferido > 0.0f ? ZUMBI_DANO : clara ? CREEPER_PAVIO : CREEPER_PELE;
    float angulo = BALANCO_MAXIMO * e->amplitude * sinf(e->fase);
    float escala = 1.0f + 0.3f * queima;
    int i;

    glPushMatrix();
    glTranslatef(e->x, e->y, e->z);
    glRotatef(-e->yaw, 0.0f, 1.0f, 0.0f);   /* frente do inimigo = -z local */
    glScalef(escala, escala, escala);

    /* pernas em diagonal andam juntas, penduradas na borda do corpo */
    for (i = 0; i < 4; i++) {
        float x = i & 1 ? 0.11f : -0.11f, z = i & 2 ? 0.18f : -0.18f;
        glPushMatrix();
        glTranslatef(x, 0.42f, z);
        glRotatef(i == 0 || i == 3 ? angulo : -angulo, 1.0f, 0.0f, 0.0f);
        caixa(pele, -0.10f, -0.42f, -0.10f, 0.20f, 0.42f, 0.20f);
        glPopMatrix();
    }
    caixa(pele, -0.20f, 0.40f, -0.12f, 0.40f, 0.80f, 0.24f);
    caixa(pele, -0.24f, 1.20f, -0.24f, 0.48f, 0.48f, 0.48f);

    /* rosto: dois olhos, o nariz e os cantos da boca */
    caixa(CREEPER_ROSTO, -0.17f, 1.45f, -0.245f, 0.12f, 0.11f, 0.01f);
    caixa(CREEPER_ROSTO,  0.05f, 1.45f, -0.245f, 0.12f, 0.11f, 0.01f);
    caixa(CREEPER_ROSTO, -0.06f, 1.29f, -0.245f, 0.12f, 0.17f, 0.01f);
    caixa(CREEPER_ROSTO, -0.12f, 1.24f, -0.245f, 0.06f, 0.14f, 0.01f);
    caixa(CREEPER_ROSTO,  0.06f, 1.24f, -0.245f, 0.06f, 0.14f, 0.01f);

    glPopMatrix();
}

/* ------------------------------------------------------------------ */
/* Desafio                                                            */
/* Cada passagem da noite para o dia (ehNoite, pelo ângulo do sol) é  */
/* uma noite vencida. No amanhecer da última, os abates decidem entre */
/* vitória e derrota.                                                 */
/* ------------------------------------------------------------------ */

int   noitesVencidas = 0, abates = 0;
float tempoDesafio = 0.0f;
static int eraNoite = 0;

static void atualizaDesafio(float dt)
{
    int noite = ehNoite();

    tempoDesafio += dt;
    if (eraNoite && !noite && ++noitesVencidas >= NOITES_DESAFIO) {
        int venceu = abates >= ABATES_DESAFIO;
        s11_efeito(venceu ? "sons/vitoria.wav" : "sons/derrota.wav");
        terminaPartida(venceu ? ESTADO_VITORIA : ESTADO_DERROTA);
    }
    eraNoite = noite;
}

/* Renascer ou voltar ao menu: tudo recomeça, menos o mundo editado e as
   preferências (câmera, zoom, texturas). O alvo da mira é refeito aqui:
   um clique pode chegar antes da próxima atualização. */
void recomecaPartida(void)
{
    yaw = pitch = 0.0f;
    reapareceJogador();
    numItens = 0;
    memset(contagem, 0, sizeof contagem);
    soltaItensIniciais();
    itemSelecionado = 0;
    ferramenta = FERRAMENTA_MAO;
    progressoQuebra = golpe = 0.0f;
    fatorMovimento = 1.0f;
    faseCaminhada = amplitudeCaminhada = 0.0f;
    s11_limpa();
    soltaEntradas();
    numFlechas = 0;
    clarao = 0.0f;
    empurraoX = empurraoZ = 0.0f;
    noitesVencidas = abates = eraNoite = 0;
    tempoDesafio = 0.0f;
    anguloSol = SOL_DO_INICIO;
    atualizaMira();
}

/* a cada quadro de jogo, com o tempo de quadro */
void atualizaCombate(float dt)
{
    if (clarao > 0.0f) clarao -= dt;
    golpe = fmaxf(0.0f, golpe - dt);
    atualizaQuebra(dt);
    atualizaFlechas(dt);
    if (estadoJogo != ESTADO_JOGANDO) return;   /* a flecha pode ter matado */
    atualizaEmpurrao(dt);
    atualizaDesafio(dt);
}

/* Em primeira pessoa, por cima da cena: braço e ferramenta presos à
   câmera, com uma lente própria (o zoom e a tecla P não os deformam) e a
   profundidade limpa, para não entrarem nas paredes */
void desenhaMao(void)
{
    float f = anguloGolpe() / 80.0f;        /* 0 parado, 1 no meio do golpe */
    float balanco = 0.02f * amplitudeCaminhada * sinf(faseCaminhada);

    if (modoCamera != PRIMEIRA_PESSOA || estadoJogo == ESTADO_MENU_PRINCIPAL) return;

    glClear(GL_DEPTH_BUFFER_BIT);
    glDisable(GL_FOG);
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    gluPerspective(60.0, (double)larguraJanela / alturaJanela, 0.05, 10.0);
    glMatrixMode(GL_MODELVIEW);
    glPushMatrix();
    glLoadIdentity();

    glTranslatef(0.55f - 0.25f * f, -0.48f + balanco + 0.10f * f, -0.75f - 0.10f * f);
    glRotatef(12.0f, 0.0f, 1.0f, 0.0f);
    glRotatef(20.0f - 35.0f * f, 1.0f, 0.0f, 0.0f);
    caixa(PELE,   -0.07f,  -0.07f,  -0.30f, 0.14f, 0.14f, 0.45f);
    caixa(CAMISA, -0.075f, -0.075f,  0.15f, 0.15f, 0.15f, 0.50f);
    glTranslatef(0.0f, 0.04f, -0.24f);
    glRotatef(-25.0f, 1.0f, 0.0f, 0.0f);
    glRotatef(70.0f, 0.0f, 1.0f, 0.0f);
    desenhaFerramenta();

    glPopMatrix();
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
    glEnable(GL_FOG);
}

/* tecla C */
void alternaFerramenta(void)
{
    ferramenta = (ferramenta + 1) % NUM_FERRAMENTAS;
    progressoQuebra = 0.0f;
}

/* 1 se as teclas N e T podem mudar o relógio do dia. O desafio vale a
   partida inteira e é contado pelo sol, então ficam desligadas. */
int relogioLivre(void)
{
    return 0;
}


/* ================================================================== */
/* ÁUDIO E PARTÍCULAS (semana 11)                                     */
/*                                                                    */
/* Sons dos eventos do jogo (quebrar, colocar, pular, recolher,       */
/* atingir, levar dano), passos conforme o material sob os pés, sons  */
/* contínuos de fogo e água que vêm da posição deles (áudio           */
/* posicional) e ambiente de dia e de noite. O áudio usa a miniaudio  */
/* (miniaudio.h, biblioteca de um arquivo só, domínio público ou      */
/* MIT-0, https://github.com/mackron/miniaudio). Os WAV ficam em      */
/* sons/; origem e créditos em ORIGEM_E_LICENCAS.md e                 */
/* FONTES_DOS_SONS.md.                                                */
/*                                                                    */
/* Partículas: fragmentos de bloco, fumaça e faíscas da fogueira,     */
/* respingos na água e poeira ao aterrissar, num vetor fixo de        */
/* S11_CAPACIDADE posições, desenhadas como billboards (a mesma       */
/* geometria dos itens da semana 8, desenhaBillboard).                */
/*                                                                    */
/* Os sons são tocados nos eventos e em atualiza(), nunca no desenho. */
/* ================================================================== */


#define S11_FRAGMENTO 0
#define S11_FUMACA    1
#define S11_FAISCA    2
#define S11_RESPINGO  3
#define S11_POEIRA    4
#define S11_BRASA     5     /* da lanterna */
#define S11_LAVA      6     /* faíscas e bolhas da lava */
#define S11_EXPLOSAO  7     /* do creeper */
#define S11_RASTRO    8     /* atrás da flecha */

typedef struct {
    float x, y, z, vx, vy, vz, vida, total, tamanho, r, g, b, alpha;
    int tipo, vivo;
} S11Particula;

static S11Particula particulas[S11_CAPACIDADE];
static ma_engine motorAudio;
static ma_sound somFogo, somAgua, somDia, somNoite;
static int audioOK = 0, loopsOK = 0;
static float passoAntigoX = 0, passoAntigoZ = 0, passosAcumulados = 0;
static int primeiroPasso = 1, estavaNaAgua = 0;
static float acumuladorFogo = 0;
static uint32_t s11_rng = 0xA11CE11u;       /* sorteio das partículas */
static uint32_t audio_rng = 0x71A0D11u;     /* sorteio das variantes de som */
static int ultimaVariante = -1;

static float s11rand(void)
{
    s11_rng ^= s11_rng << 13; s11_rng ^= s11_rng >> 17; s11_rng ^= s11_rng << 5;
    return (float)(s11_rng & 0xFFFFFFu) / 16777216.0f;
}
static float s11entre(float a, float b) { return a + (b - a) * s11rand(); }

/* Os sons curtos tocam em dois grupos da miniaudio, cada um com o seu
   volume: os passos (VOLUME_PASSOS) e os outros efeitos
   (VOLUME_EFEITOS). grupoDoProximoSom escolhe os passos só para o
   próximo tocar(); sem ele, o som vai para os efeitos. */
static ma_sound_group grupoPassos, grupoEfeitos;
static int grupoPassosOK = 0, grupoEfeitosOK = 0;
static ma_sound_group *grupoDoProximoSom = NULL;

static void tocar(const char *arq)
{
    ma_sound_group *grupo = grupoDoProximoSom;

    if (!grupo && grupoEfeitosOK) grupo = &grupoEfeitos;
    grupoDoProximoSom = NULL;
    if (audioOK) {
        ma_result r = ma_engine_play_sound(&motorAudio, arq, grupo);
        if (r != MA_SUCCESS) fprintf(stderr, "[Semana11] WAV indisponivel: %s\n", arq);
    }
}

/* Três variantes de cada som curto (sons/x.wav, x_2.wav, x_3.wav),
   sem repetir a anterior; sorteio próprio, que não mexe nas partículas */
static void tocarVar(const char *prefixo)
{
    char caminho[96];
    int v;

    audio_rng = 1664525u * audio_rng + 1013904223u;
    v = (int)((audio_rng >> 16) % 3u);
    if (v == ultimaVariante) v = (v + 1) % 3;
    ultimaVariante = v;
    if (v == 0) snprintf(caminho, sizeof caminho, "sons/%s.wav", prefixo);
    else        snprintf(caminho, sizeof caminho, "sons/%s_%d.wav", prefixo, v + 1);
    tocar(caminho);
}

static const char *materialSom(int tipo)
{
    switch (tipo) {
        case PEDRA: case TIJOLO: case ARENITO: case ARGILA: return "pedra";
        case TRONCO: case TABUAS: case CACTO: return "madeira";
        case AREIA:  return "areia";
        case NEVE:   return "neve";
        case VIDRO: case LANTERNA: return "vidro";
        default:     return "grama";    /* terra, folhas e plantas: solo e vegetação */
    }
}

/* acao: "passo", "quebrar" ou "colocar". Os sons de grama de quebrar e
   colocar não têm o material no nome (sons/quebrar.wav) */
static void tocarMaterial(const char *acao, int tipo)
{
    char prefixo[48];
    const char *m = materialSom(tipo);

    if (strcmp(acao, "passo") == 0 && grupoPassosOK)
        grupoDoProximoSom = &grupoPassos;
    if (strcmp(acao, "passo") != 0 && strcmp(m, "grama") == 0)
        snprintf(prefixo, sizeof prefixo, "%s", acao);
    else
        snprintf(prefixo, sizeof prefixo, "%s_%s", acao, m);
    tocarVar(prefixo);
}

/* fora do jogo (menu, pausa, demonstração): silencia os sons contínuos */
void s11_audio_pause(void)
{
    if (!audioOK) return;
    if (loopsOK & 1) ma_sound_set_volume(&somFogo, 0);
    if (loopsOK & 2) ma_sound_set_volume(&somAgua, 0);
    if (loopsOK & 4) ma_sound_set_volume(&somDia, 0);
    if (loopsOK & 8) ma_sound_set_volume(&somNoite, 0);
    s11_deserto_pausa();
    primeiroPasso = 1;
    passosAcumulados = 0;
}

static int iniciaLoop(ma_sound *som, const char *arq, int posicional)
{
    if (ma_sound_init_from_file(&motorAudio, arq, 0, NULL, NULL, som) != MA_SUCCESS) return 0;
    ma_sound_set_looping(som, MA_TRUE);
    ma_sound_set_volume(som, 0.0f);
    ma_sound_set_spatialization_enabled(som, posicional ? MA_TRUE : MA_FALSE);
    if (posicional) {                       /* volume cai com a distância */
        ma_sound_set_min_distance(som, 2.5f);
        ma_sound_set_max_distance(som, 25.0f);
        ma_sound_set_rolloff(som, 0.85f);
    }
    ma_sound_start(som);
    return 1;
}

int s11_init(void)
{
#ifdef S11_SEM_AUDIO
    fprintf(stderr, "[Semana11] Modo de teste SEM AUDIO: particulas visuais ativas.\n");
#endif
    s11_rng = 0xA11CE11u; audio_rng = 0x71A0D11u; ultimaVariante = -1;
    audioOK = 0; loopsOK = 0;
    primeiroPasso = 1; passosAcumulados = 0; estavaNaAgua = 0; acumuladorFogo = 0;
    memset(particulas, 0, sizeof particulas);
    if (ma_engine_init(NULL, &motorAudio) != MA_SUCCESS) {
        fprintf(stderr, "[Semana11] Sem dispositivo de audio; particulas continuam ativas.\n");
        return 0;
    }
    audioOK = 1;
    /* volume do jogo inteiro: multiplica todos os sons (ver VOLUME_) */
    ma_engine_set_volume(&motorAudio, VOLUME_GERAL);
    grupoPassosOK = ma_sound_group_init(&motorAudio, 0, NULL, &grupoPassos) == MA_SUCCESS;
    if (grupoPassosOK) ma_sound_group_set_volume(&grupoPassos, VOLUME_PASSOS);
    grupoEfeitosOK = ma_sound_group_init(&motorAudio, 0, NULL, &grupoEfeitos) == MA_SUCCESS;
    if (grupoEfeitosOK) ma_sound_group_set_volume(&grupoEfeitos, VOLUME_EFEITOS);
    if (iniciaLoop(&somFogo,  "sons/fogo.wav",  1)) loopsOK |= 1;
    if (iniciaLoop(&somAgua,  "sons/agua.wav",  1)) loopsOK |= 2;
    if (iniciaLoop(&somDia,   "sons/dia.wav",   0)) loopsOK |= 4;
    if (iniciaLoop(&somNoite, "sons/noite.wav", 0)) loopsOK |= 8;
    return 1;
}

void s11_shutdown(void)
{
    if (!audioOK) return;
    if (loopsOK & 1) ma_sound_uninit(&somFogo);
    if (loopsOK & 2) ma_sound_uninit(&somAgua);
    if (loopsOK & 4) ma_sound_uninit(&somDia);
    if (loopsOK & 8) ma_sound_uninit(&somNoite);
    s11_deserto_fim();
    if (grupoPassosOK) ma_sound_group_uninit(&grupoPassos);
    if (grupoEfeitosOK) ma_sound_group_uninit(&grupoEfeitos);
    grupoPassosOK = grupoEfeitosOK = 0;
    ma_engine_uninit(&motorAudio);
    audioOK = 0; loopsOK = 0;
}

static S11Particula *novaParticula(void)
{
    int i;
    for (i = 0; i < S11_CAPACIDADE; i++)
        if (!particulas[i].vivo) { particulas[i].vivo = 1; return &particulas[i]; }
    return NULL;                            /* vetor cheio: a partícula se perde */
}

static void emitir(int tipo, float x, float y, float z, int n, float r, float g, float b)
{
    int i;
    for (i = 0; i < n; i++) {
        S11Particula *q = novaParticula();
        if (!q) break;
        q->tipo = tipo;
        q->x = x + s11entre(-0.24f, 0.24f); q->y = y + s11entre(-0.1f, 0.2f);
        q->z = z + s11entre(-0.24f, 0.24f);
        q->r = r; q->g = g; q->b = b; q->alpha = 1.0f;
        q->total = q->vida = s11entre(.45f, 1.25f); q->tamanho = s11entre(.045f, .16f);
        q->vx = s11entre(-1.5f, 1.5f); q->vy = s11entre(1.0f, 3.0f); q->vz = s11entre(-1.5f, 1.5f);
        if (tipo == S11_FUMACA)   { q->total = q->vida = s11entre(1.3f, 2.8f); q->tamanho = s11entre(.15f, .28f);
                                    q->vx *= .12f; q->vz *= .12f; q->vy = s11entre(.25f, .65f); q->alpha = .54f; }
        if (tipo == S11_FAISCA)   { q->total = q->vida = s11entre(.2f, .62f); q->tamanho = .04f;
                                    q->vx *= .28f; q->vz *= .28f; q->vy = s11entre(.9f, 2.0f); q->g = .88f; q->b = .04f; }
        if (tipo == S11_RESPINGO) { q->total = q->vida = s11entre(.35f, .85f); q->tamanho = .045f;
                                    q->vy = s11entre(1.7f, 3.5f); q->alpha = .8f; }
        if (tipo == S11_POEIRA)   { q->total = q->vida = s11entre(.3f, .7f); q->tamanho = .075f;
                                    q->vy = s11entre(.15f, .5f); q->alpha = .8f; q->vx *= .75f; q->vz *= .75f; }
        switch (tipo) {             /* provisórios: cada um é ajustado por quem o usa */
            case S11_BRASA:    q->total = q->vida = s11entre(.6f, 1.3f); q->vx *= .08f; q->vz *= .08f;
                               q->vy = s11entre(.25f, .6f); q->tamanho = s11entre(.018f, .03f);
                               q->x = x + s11entre(-.08f, .08f); q->z = z + s11entre(-.08f, .08f); q->y = y; break;
            case S11_LAVA:     q->total = q->vida = s11entre(.5f, 1.1f); q->vx *= .25f; q->vz *= .25f;
                               q->vy = s11entre(1.6f, 3.2f); q->tamanho = s11entre(.03f, .06f); break;
            case S11_EXPLOSAO: q->tamanho = s11entre(.25f, .55f); q->total = q->vida = s11entre(.3f, .8f);
                               q->vx *= 4.f; q->vz *= 4.f; q->vy = s11entre(-2.f, 6.f); break;
            case S11_RASTRO:   q->x = x; q->y = y; q->z = z; q->vx = q->vy = q->vz = 0;
                               q->total = q->vida = .35f; q->tamanho = .03f; break;
        }
    }
}

/* partículas que somam luz em vez de misturar (ver s11_draw_transparente) */
static int particulaAditiva(int tipo)
{
    return tipo == S11_FAISCA || tipo == S11_BRASA || tipo == S11_LAVA ||
           tipo == S11_EXPLOSAO;
}

/* cor dos fragmentos e da poeira de cada material */
static void corBloco(int t, float *r, float *g, float *b)
{
    switch (t) {
        case GRAMA:  *r = .38f; *g = .68f; *b = .27f; break;
        case PEDRA:  *r = .56f; *g = .57f; *b = .60f; break;
        case TRONCO: *r = .53f; *g = .35f; *b = .21f; break;
        case AREIA:  *r = .85f; *g = .75f; *b = .46f; break;
        case FOLHA:  *r = .20f; *g = .53f; *b = .18f; break;
        case NEVE:   *r = .88f; *g = .94f; *b = .98f; break;
        case VIDRO:  *r = .62f; *g = .84f; *b = .91f; break;
        case ARENITO: *r = .84f; *g = .77f; *b = .53f; break;
        case CACTO:   *r = .31f; *g = .56f; *b = .24f; break;
        case TABUAS:  *r = .67f; *g = .50f; *b = .31f; break;
        case TIJOLO:  *r = .60f; *g = .27f; *b = .22f; break;
        case ARGILA:  *r = .60f; *g = .37f; *b = .26f; break;
        case LANTERNA: *r = .98f; *g = .78f; *b = .43f; break;
        case PLANTA: case CAPIM: *r = .33f; *g = .62f; *b = .24f; break;
        case FLOR_AMARELA: *r = .95f; *g = .80f; *b = .20f; break;
        case ARBUSTO_SECO: *r = .55f; *g = .40f; *b = .24f; break;
        default:     *r = .53f; *g = .37f; *b = .25f;  /* terra */
    }
}

void s11_break(int tipo, float x, float y, float z)
{
    float r, g, b;
    corBloco(tipo, &r, &g, &b);
    tocarMaterial("quebrar", tipo);
    emitir(S11_FRAGMENTO, x + .5f, y + .5f, z + .5f, 19, r, g, b);
}
void s11_place(int tipo, float x, float y, float z)
{
    (void)x; (void)y; (void)z;
    tocarMaterial("colocar", tipo);
}
void s11_jump(float x, float y, float z)
{
    (void)x; (void)y; (void)z;
    if (grupoPassosOK) grupoDoProximoSom = &grupoPassos;    /* volume dos passos */
    tocarVar("pular");
}
void s11_collect(float x, float y, float z) { (void)x; (void)y; (void)z; tocarVar("coletar"); }
void s11_hit(float x, float y, float z)
{
    tocarVar("atingir");
    emitir(S11_FRAGMENTO, x, y, z, 9, .53f, .82f, .48f);
}
/* dano recebido: no golpe fatal, só o som de morte */
void s11_dano_jogador(int fatal)
{
    tocar(fatal ? "sons/morte_steve.wav" : "sons/dano_steve.wav");
}
void s11_splash(float x, float y, float z)
{
    tocarVar("respingo");
    emitir(S11_RESPINGO, x, y, z, 24, .35f, .75f, 1.f);
}
void s11_land(float x, float y, float z, int t)
{
    float r, g, b;
    if (t != AGUA) tocarMaterial("passo", t);
    corBloco(t, &r, &g, &b);
    emitir(S11_POEIRA, x, y + .08f, z, 14, r, g, b);
}

/* ------------------------------------------------------------------ */
/* A cada atualização: posição e direção do ouvinte (a câmera), volume */
/* e posição dos sons contínuos, passos a cada 0,8 bloco andado,      */
/* respingo ao entrar na água, fumaça e faíscas da fogueira e a       */
/* física das partículas (gravidade nos fragmentos e respingos).      */
/* ------------------------------------------------------------------ */

void s11_update(float dt, float x, float y, float z, float cx, float cy, float cz,
                float dx, float dy, float dz,
                int blocoPes, int noChao, float noiteMix, float gravidade,
                float fx, float fy, float fz, float ax, float ay, float az)
{
    int i;
    float plano;

    if (dt < 0) dt = 0;
    if (dt > .1f) dt = .1f;
    if (audioOK) {
        ma_engine_listener_set_position(&motorAudio, 0, cx, cy, cz);
        ma_engine_listener_set_direction(&motorAudio, 0, dx, dy, dz);
        if (loopsOK & 1) { ma_sound_set_position(&somFogo, fx, fy, fz); ma_sound_set_volume(&somFogo, VOLUME_FOGUEIRA); }
        if (loopsOK & 2) {
            /* NAN quando não há água por perto (fonteDeAgua) */
            if (isfinite(ax) && isfinite(ay) && isfinite(az)) {
                ma_sound_set_position(&somAgua, ax, ay, az); ma_sound_set_volume(&somAgua, VOLUME_AGUA);
            } else ma_sound_set_volume(&somAgua, 0.0f);
        }
        if (loopsOK & 4) ma_sound_set_volume(&somDia,   VOLUME_DIA * (1.0f - noiteMix));
        if (loopsOK & 8) ma_sound_set_volume(&somNoite, VOLUME_NOITE * noiteMix);
    }

    plano = sqrtf((x - passoAntigoX) * (x - passoAntigoX) + (z - passoAntigoZ) * (z - passoAntigoZ));
    if (primeiroPasso) { plano = 0; primeiroPasso = 0; }
    if (noChao && blocoPes != VAZIO && plano > .002f && plano < 1.7f) {
        passosAcumulados += plano;
        while (passosAcumulados >= .8f) {
            if (blocoPes == AGUA) {
                if (grupoPassosOK) grupoDoProximoSom = &grupoPassos;
                tocarVar("respingo");
            } else tocarMaterial("passo", blocoPes);
            passosAcumulados -= .8f;
        }
    }
    if (!noChao) passosAcumulados = 0;
    passoAntigoX = x; passoAntigoZ = z;
    if (blocoPes == AGUA && !estavaNaAgua) { s11_splash(x, y + .08f, z); estavaNaAgua = 1; }
    if (blocoPes != AGUA) estavaNaAgua = 0;

    acumuladorFogo += dt;
    while (acumuladorFogo > .12f) {
        acumuladorFogo -= .12f;
        emitir(S11_FUMACA, fx, fy + .45f, fz, 1, .44f, .45f, .47f);
        if (s11rand() > .48f) emitir(S11_FAISCA, fx, fy + .4f, fz, 1, 1.f, .57f, .12f);
    }

    for (i = 0; i < S11_CAPACIDADE; i++) if (particulas[i].vivo) {
        S11Particula *q = &particulas[i];
        float restante;

        q->vida -= dt;
        if (q->vida <= 0) { q->vivo = 0; continue; }
        if (q->tipo == S11_FRAGMENTO || q->tipo == S11_RESPINGO || q->tipo == S11_LAVA)
            q->vy -= gravidade * dt;
        if (q->tipo == S11_POEIRA) q->vy -= .9f * dt;
        q->x += q->vx * dt; q->y += q->vy * dt; q->z += q->vz * dt;
        if (q->tipo == S11_FUMACA) q->tamanho += .13f * dt;
        restante = q->vida / q->total;
        if (q->tipo == S11_FRAGMENTO)    q->alpha = 1.0f;
        else if (q->tipo == S11_FUMACA)  q->alpha = .54f * restante;
        else if (q->tipo == S11_FAISCA) { q->r = 1.f; q->g = .12f + .76f * restante; q->b = .04f; q->alpha = restante; }
        else                              q->alpha = .8f * restante;
    }
}

void s11_limpa(void)
{
    memset(particulas, 0, sizeof particulas);
    primeiroPasso = 1;
    passosAcumulados = 0;
    estavaNaAgua = 0;
}

int s11_count(void)
{
    int i, n = 0;
    for (i = 0; i < S11_CAPACIDADE; i++) n += particulas[i].vivo;
    return n;
}

static void desenhaParticula(S11Particula *q)
{
    float c = q->tamanho;
    glColor4f(q->r, q->g, q->b, q->alpha);
    glPushMatrix();
    glTranslatef(q->x, q->y, q->z);
    desenhaBillboard(c, -c, c, 0, 0, 0, 0);
    glPopMatrix();
}

/* Os fragmentos são opacos: desenhados antes dos semitransparentes,
   escrevendo profundidade. As outras partículas entram na fila de
   transparência da cena (desenhaTransparentes). */
void s11_draw_opacas(void)
{
    int i;
    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    glDisable(GL_LIGHTING); glDisable(GL_TEXTURE_2D); glDisable(GL_CULL_FACE);
    glDisable(GL_ALPHA_TEST); glEnable(GL_DEPTH_TEST);
    glDisable(GL_BLEND); glDepthMask(GL_TRUE);
    for (i = 0; i < S11_CAPACIDADE; i++)
        if (particulas[i].vivo && particulas[i].tipo == S11_FRAGMENTO)
            desenhaParticula(&particulas[i]);
    glPopAttrib();
}

/* posição de uma partícula semitransparente, para a fila; 0 se não é */
int s11_posicao_transparente(int i, float *x, float *y, float *z)
{
    if (i < 0 || i >= S11_CAPACIDADE || !particulas[i].vivo ||
        particulas[i].tipo == S11_FRAGMENTO) return 0;
    *x = particulas[i].x; *y = particulas[i].y; *z = particulas[i].z;
    return 1;
}

/* faíscas somam luz (mistura aditiva); fumaça, respingo e poeira misturam */
void s11_draw_transparente(int i)
{
    float x, y, z;
    if (!s11_posicao_transparente(i, &x, &y, &z)) return;
    glPushAttrib(GL_ENABLE_BIT | GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT | GL_CURRENT_BIT | GL_TEXTURE_BIT);
    glDisable(GL_LIGHTING); glDisable(GL_TEXTURE_2D); glDisable(GL_CULL_FACE); glDisable(GL_ALPHA_TEST);
    glEnable(GL_DEPTH_TEST); glEnable(GL_BLEND); glDepthMask(GL_FALSE);
    glBlendFunc(GL_SRC_ALPHA, particulaAditiva(particulas[i].tipo) ? GL_ONE : GL_ONE_MINUS_SRC_ALPHA);
    desenhaParticula(&particulas[i]);
    glPopAttrib();
}

/* Fonte do som da água: a superfície de água mais próxima do ouvinte,
   procurada a cada 250 ms num cubo de RAIO_SOM_AGUA colunas em volta
   (semana 12: o mundo não tem borda, então a busca é local). NAN se
   não houver água por perto. */
#define RAIO_SOM_AGUA 12

static void fonteDeAgua(float px, float py, float pz, float *ax, float *ay, float *az)
{
    static float ultima[3] = { NAN, NAN, NAN };
    static int proximaBusca = 0;
    int agora = glutGet(GLUT_ELAPSED_TIME);

    if (agora >= proximaBusca) {
        int cx = (int)floorf(px), cz = (int)floorf(pz), x, y, z;
        float dMelhor = 1e20f;

        proximaBusca = agora + 250;
        ultima[0] = ultima[1] = ultima[2] = NAN;
        for (x = cx - RAIO_SOM_AGUA; x <= cx + RAIO_SOM_AGUA; x++)
            for (z = cz - RAIO_SOM_AGUA; z <= cz + RAIO_SOM_AGUA; z++)
                for (y = 0; y < ALTURA_MUNDO; y++) {
                    float dx, dy, dz, d;
                    if (blocoNoMundo(x, y, z) != AGUA) continue;
                    if (blocoNoMundo(x, y + 1, z) == AGUA) continue;    /* só a superfície */
                    dx = x + .5f - px; dy = y + 1.0f - py; dz = z + .5f - pz;
                    d = dx * dx + dy * dy + dz * dz;
                    if (d < dMelhor) { dMelhor = d; ultima[0] = x + .5f; ultima[1] = y + 1.f; ultima[2] = z + .5f; }
                }
    }
    *ax = ultima[0]; *ay = ultima[1]; *az = ultima[2];
}

/* Material sob os pés: o centro primeiro, depois as células da caixa */
static int materialDeApoio(void)
{
    int y = (int)floorf(jogadorY - .09f), x = (int)floorf(jogadorX), z = (int)floorf(jogadorZ);
    int t = blocoNoMundo(x, y, z), a, b;
    float meia = LARGURA_JOGADOR * .5f;

    if (t != VAZIO && t != AGUA && t != LAVA && !ehPlanta(t)) return t;
    for (a = (int)floorf(jogadorX - meia); a <= (int)floorf(jogadorX + meia - .001f); a++)
        for (b = (int)floorf(jogadorZ - meia); b <= (int)floorf(jogadorZ + meia - .001f); b++) {
            t = blocoNoMundo(a, y, b);
            if (t != VAZIO && t != AGUA && t != LAVA && !ehPlanta(t)) return t;
        }
    return VAZIO;
}

/* --- deserto, lava e luz --- */

/* uma brasa laranja que sobe devagar e se apaga (DESERTO, LAVA E LUZ) */
void s11_brasa(float x, float y, float z)
{
    emitir(S11_BRASA, x, y, z, 1, 1.0f, .55f, .15f);
}

/* Vento do deserto: um som contínuo, não posicional (vem de todo
   lado, como o ambiente de dia e de noite). O volume vai devagar até
   o alvo, para o vento crescer e sumir ao cruzar a borda do bioma. Só
   é aberto na primeira vez que é preciso. */
static ma_sound somVento;
static int ventoAberto = 0;             /* 1: aberto; -1: falhou */
static float volumeVento = 0.0f;

void s11_vento(float alvo, float dt)
{
    if (!audioOK || ventoAberto < 0) return;
    if (!ventoAberto) {
        ventoAberto = iniciaLoop(&somVento, "sons/vento.wav", 0) ? 1 : -1;
        if (ventoAberto < 0) return;
    }
    volumeVento += (alvo - volumeVento) * (dt * 0.8f > 1.0f ? 1.0f : dt * 0.8f);
    ma_sound_set_volume(&somVento, volumeVento);
}

/* Lava: uma faísca que sobe e cai (a gravidade fica em s11_update) e,
   às vezes, uma bolha escura que estoura na superfície */
void s11_lava(float x, float y, float z)
{
    if (s11rand() < 0.7f) emitir(S11_LAVA, x, y, z, 2, 1.0f, .55f, .10f);
    else                  emitir(S11_LAVA, x, y, z, 1, .70f, .12f, .03f);
}

/* Borbulhar da lava: som contínuo posicional, na superfície de lava
   mais próxima (como a água em fonteDeAgua); NAN quando não há lava
   por perto. Aberto na primeira vez que é preciso. */
static ma_sound somLava;
static int lavaAberta = 0;              /* 1: aberto; -1: falhou */

void s11_lava_som(float x, float y, float z)
{
    if (!audioOK || lavaAberta < 0) return;
    if (!isfinite(x)) {
        if (lavaAberta == 1) ma_sound_set_volume(&somLava, 0.0f);
        return;
    }
    if (!lavaAberta) {
        lavaAberta = iniciaLoop(&somLava, "sons/lava.wav", 1) ? 1 : -1;
        if (lavaAberta < 0) return;
        ma_sound_set_min_distance(&somLava, 4.0f);     /* alto até 4 blocos */
        ma_sound_set_max_distance(&somLava, 30.0f);
    }
    ma_sound_set_position(&somLava, x, y, z);
    ma_sound_set_volume(&somLava, VOLUME_LAVA);
}

void s11_deserto_pausa(void)
{
    if (ventoAberto == 1) ma_sound_set_volume(&somVento, 0.0f);
    if (lavaAberta == 1)  ma_sound_set_volume(&somLava, 0.0f);
    volumeVento = 0.0f;
}

void s11_deserto_fim(void)
{
    if (ventoAberto == 1) ma_sound_uninit(&somVento);
    if (lavaAberta == 1)  ma_sound_uninit(&somLava);
    ventoAberto = 0;
    lavaAberta = 0;
    volumeVento = 0.0f;
}

/* --- combate e objetivo --- */

void s11_efeito(const char *arquivo) { tocar(arquivo); }

void s11_rastro(float x, float y, float z)
{
    emitir(S11_RASTRO, x, y, z, 1, .92f, .92f, .92f);
}

/* clarão laranja que se espalha, fumaça e pedaços de terra */
void s11_explosao(float x, float y, float z)
{
    tocar("sons/explosao.wav");
    emitir(S11_EXPLOSAO, x, y, z, 45, 1.0f, .55f, .15f);
    emitir(S11_EXPLOSAO, x, y, z, 20, 1.0f, .85f, .45f);
    emitir(S11_FUMACA,   x, y, z, 25, .35f, .35f, .35f);
    emitir(S11_FRAGMENTO, x, y, z, 30, .53f, .37f, .25f);
}


/* ================================================================== */
/* ENTRADA                                                            */
/*                                                                    */
/* Teclado (por evento e por estado), mouse (giro do olhar e captura do */
/* cursor), roda e teclas + e - (zoom), e a atualização do movimento a */
/* cada quadro, escalada pelo tempo de quadro.                        */
/* ================================================================== */


/* ------------------------------------------------------------------ */
/* Teclado. A GLUT só avisa eventos (pressionar e soltar); o estado é */
/* construído aqui: teclas[] fica em 1 do pressionar ao soltar e é    */
/* lido a cada quadro em atualiza(). Por isso a repetição automática  */
/* do sistema está desligada (glutIgnoreKeyRepeat em main).           */
/*                                                                    */
/* As ações discretas (menu, cursor, projeção, câmera, zoom)          */
/* continuam por evento, uma vez por toque. tolower nos dois lados    */
/* evita tecla presa quando o Shift muda entre pressionar e soltar.   */
/* As setas usam o mesmo esquema em especiais[].                      */
/* ------------------------------------------------------------------ */

int teclas[256];        /* teclas de caractere: 1 pressionada, 0 solta */
int especiais[256];     /* teclas especiais (setas, F5): idem */

/* Esquece o que estava segurado. Chamada sempre que o jogo para ou volta
   (menus, demonstração, morte, troca de janela): a tecla solta nesse
   meio-tempo não avisa o jogo, e a que fechou o menu não é um comando. */
void soltaEntradas(void)
{
    memset(teclas, 0, sizeof teclas);
    memset(especiais, 0, sizeof especiais);
    quebrando = 0;
}

void teclado(unsigned char tecla, int x, int y)
{
    (void)x; (void)y;                       /* posição do mouse: não usada */

    if (estadoJogo == ESTADO_MENU_PRINCIPAL) {
        if (tecla == 27 || tolower(tecla) == 'q') exit(0);
        if (tecla == 9) {
            botaoSelecionado = (botaoSelecionado + 1) % 2;
        } else if (tecla == 13 || tecla == ' ') {
            if (botaoSelecionado == 0) fechaMenu();
            else exit(0);
        }
        glutPostRedisplay();
        return;
    }

    if (estadoJogo == ESTADO_PAUSADO) {
        if (tecla == 27) fechaMenu();
        else if (tolower(tecla) == 'q') exit(0);
        else if (tecla == 9) botaoSelecionado = (botaoSelecionado + 1) % 3;
        else if (tecla == 13 || tecla == ' ') {
            if (botaoSelecionado == 0) fechaMenu();
            else if (botaoSelecionado == 1) estadoJogo = ESTADO_INSTRUCOES;
            else exit(0);
        }
        glutPostRedisplay();
        return;
    }

    if (estadoJogo == ESTADO_INSTRUCOES) {
        if (tecla == 27 || tecla == 13 || tecla == ' ') {
            estadoJogo = ESTADO_PAUSADO;
            botaoSelecionado = 0;
        } else if (tolower(tecla) == 'q') {
            exit(0);
        }
        glutPostRedisplay();
        return;
    }

    if (estadoJogo == ESTADO_MORTO || estadoJogo == ESTADO_VITORIA ||
        estadoJogo == ESTADO_DERROTA) {
        tecladoTelaFinal(tecla);
        glutPostRedisplay();
        return;
    }

    /* na demonstração de iluminação o mundo está parado: só valem as teclas
       dela, o ESC e o Tab */
    if (modoDemonstracao && (tecla == 0 || !strchr("\x1b\t123iefgo", tolower(tecla))))
        return;

    teclas[tolower(tecla)] = 1;             /* estado: para as ações contínuas */

    switch (tolower(tecla)) {               /* evento: para as ações discretas */
        case 27:  abreMenu(); break;        /* ESC: menu de pausa */
        case '1': case '2': case '3': case '4': case '5':
        case '6': case '7': case '8': case '9':
            if (modoDemonstracao) {         /* 1 a 3, na demonstração: luz */
                modoComponentesLuz = tecla - '0';
                atualizaComponentesLuz();
                break;
            }
            itemSelecionado = tecla - '1';  /* espaço da barra = bloco colocado */
            tituloSujo = 1;
            break;
        case 9:   alternaCaptura(); break;  /* 9 é o código da tecla Tab */
        case 'p':
            projecaoOrtogonal = !projecaoOrtogonal;
            aplicaProjecao();
            break;
        case 'i':
            modoDemonstracao = !modoDemonstracao;
            soltaEntradas();
            break;
        case 'o':
            modoLuzPontual = !modoLuzPontual;
            break;
        case 'e':
            emissaoDemo = !emissaoDemo;
            break;
        case 'f':
            modoSombreamento = GL_FLAT;
            glShadeModel(modoSombreamento);
            break;
        case 'g':
            modoSombreamento = GL_SMOOTH;
            glShadeModel(modoSombreamento);
            break;
        case 'v':
            modoCamera = (modoCamera == PRIMEIRA_PESSOA) ? TERCEIRA_PESSOA
                                                         : PRIMEIRA_PESSOA;
            break;
        case '+': case '=': mudaZoom(+1); break;    /* '=' é o + sem Shift */
        case '-': case '_': mudaZoom(-1); break;
        case 't':                           /* ciclo de dia e noite rápido */
            if (!relogioLivre()) break;
            duracaoCiclo = (duracaoCiclo > 60.0f) ? 20.0f : 180.0f;
            break;
        case 'n':                           /* pula para a noite ou para o dia */
            if (!relogioLivre()) break;
            anguloSol = ehNoite() ? 18.0f : 216.0f;
            break;
        case 'b':                           /* folhas e plantas ao vento */
            alternaVento();
            break;
        case 'c':                           /* mão, picareta ou espada */
            alternaFerramenta();
            break;
        case 'x':                           /* atlas / texturas procedurais */
            usaTexturasProcedurais = !usaTexturasProcedurais;
            sujaTodosOsPedacos();           /* as listas gravaram a textura */
            break;
        case 'k':                           /* semana 12: 4 pedaços à frente */
            saltoDemonstracao();
            atualizaMira();                 /* o alvo ficou no lugar antigo */
            break;
        case 'h':                           /* semana 12: volta ao início */
            posicaoInicial();
            atualizaMira();
            break;
    }
}

void tecladoSolto(unsigned char tecla, int x, int y)
{
    (void)x; (void)y;
    teclas[tolower(tecla)] = 0;
}

void especial(int tecla, int x, int y)
{
    (void)x; (void)y;

    if (estadoJogo != ESTADO_JOGANDO || modoDemonstracao) return;

    if (tecla >= 0 && tecla < 256) especiais[tecla] = 1;

    if (tecla == GLUT_KEY_F5)
        modoCamera = (modoCamera == PRIMEIRA_PESSOA) ? TERCEIRA_PESSOA
                                                     : PRIMEIRA_PESSOA;
}

void especialSolto(int tecla, int x, int y)
{
    (void)x; (void)y;
    if (tecla >= 0 && tecla < 256) especiais[tecla] = 0;
}

/* ------------------------------------------------------------------ */
/* Mouse: o olhar gira pelo deslocamento em relação ao centro da      */
/* janela. Em coordenadas de tela y cresce para baixo, por isso -dy   */
/* no pitch. Com o cursor capturado, ele volta ao centro a cada       */
/* movimento (glutWarpPointer); o evento desse reposicionamento chega */
/* com deslocamento zero e é ignorado. Registrada com e sem botão     */
/* pressionado.                                                       */
/*                                                                    */
/* No macOS o cursor não é reposicionado: depois de cada              */
/* glutWarpPointer o sistema ignora o mouse por cerca de 0,25 s, e a  */
/* câmera andaria aos trancos. Lá, capturaCursor() desacopla o cursor */
/* do mouse (CGAssociateMouseAndMouseCursorPosition): ele fica parado */
/* e oculto, e o deslocamento de cada movimento é lido direto do      */
/* sistema (CGGetLastMouseDelta).                                     */
/* ------------------------------------------------------------------ */

/* ------------------------------------------------------------------ */
/* O pitch fica entre -LIMITE_PITCH e LIMITE_PITCH (89 graus). Em 90, */
/* a direção do olhar fica paralela ao "cima" do gluLookAt, o produto */
/* vetorial que monta os eixos da câmera se anula e a imagem inverte. */
/* ------------------------------------------------------------------ */

int cursorCapturado = 0;    /* 1 enquanto o mouse controla o olhar */
int recentrar = 0;          /* 1: o próximo evento só leva o cursor ao centro */

void movimentoMouse(int x, int y)
{
    int cx = larguraJanela / 2, cy = alturaJanela / 2;
    int dx = x - cx, dy = y - cy;

    if (estadoJogo != ESTADO_JOGANDO) {
        movimentoInterface(x, y);
        return;
    }

    if (!cursorCapturado) return;

    if (recentrar) {                        /* cursor fora do centro: só */
        recentrar = 0;                      /* reposiciona, sem girar    */
#ifndef __APPLE__
        glutWarpPointer(cx, cy);
#endif
        return;
    }

#ifdef __APPLE__
    {
        int32_t mx, my;                     /* deslocamento deste movimento */
        CGGetLastMouseDelta(&mx, &my);
        dx = mx;
        dy = my;
    }
#endif

    if (dx == 0 && dy == 0) return;         /* eco do glutWarpPointer */

    if (!modoDemonstracao) {                /* nela, o olhar do jogo não muda */
        yaw   += dx * SENSIBILIDADE;
        pitch -= dy * SENSIBILIDADE;        /* y de tela cresce para baixo */
    }

    if (pitch >  LIMITE_PITCH) pitch =  LIMITE_PITCH;
    if (pitch < -LIMITE_PITCH) pitch = -LIMITE_PITCH;

#ifndef __APPLE__
    glutWarpPointer(cx, cy);                /* devolve o cursor ao centro */
#endif
}

/* Captura e liberação do cursor. O jogo começa com o cursor capturado;
   Tab alterna, e um clique na janela captura de novo. Sem uma forma de
   liberar, o usuário não conseguiria sair da janela.
   capturaCursor() não move o cursor na hora: só o oculta e pede que o
   próximo movimento o leve ao centro. Assim funciona também no início,
   quando a janela talvez ainda nem esteja na tela, e o cursor já está
   oculto quando é reposicionado (em algumas sessões Wayland o
   reposicionamento só funciona com o cursor oculto). */
void capturaCursor(void)
{
    cursorCapturado = 1;
    recentrar = 1;
    glutSetCursor(GLUT_CURSOR_NONE);
#ifdef __APPLE__
    CGAssociateMouseAndMouseCursorPosition(false);  /* cursor parado */
#endif
}

void liberaCursor(void)
{
    cursorCapturado = 0;
    glutSetCursor(GLUT_CURSOR_INHERIT);
#ifdef __APPLE__
    CGAssociateMouseAndMouseCursorPosition(true);   /* cursor volta a andar */
#endif
}

void alternaCaptura(void)
{
    if (cursorCapturado) liberaCursor();
    else                 capturaCursor();
}

/* Clique, por evento: é uma ação discreta, uma vez por toque (semana 5).
   Com o cursor liberado, o clique só captura de novo; com ele capturado,
   quebra, ataca ou coloca (ver cliqueEdicao). */
void cliqueMouse(int botao, int estado, int x, int y)
{
    if (estado != GLUT_DOWN) {
        if (botao == GLUT_LEFT_BUTTON) quebrando = 0;   /* parou de quebrar */
        return;
    }

    if (estadoJogo != ESTADO_JOGANDO) {     /* menus e telas finais */
        if (botao == GLUT_LEFT_BUTTON) {
            int i;

            for (i = 0; i < numeroBotoesTela(); i++) {
                if (pontoNoBotao(x, y, i)) {
                    botaoSelecionado = i;
                    acionaBotaoTela(i);
                    return;
                }
            }
        }
        return;
    }

    /* jogando: com o cursor liberado, o clique só captura de novo; com
       ele capturado, quebra, ataca ou coloca (ver cliqueEdicao) */
    if (!cursorCapturado)       capturaCursor();
    else if (!modoDemonstracao) cliqueEdicao(botao);    /* nela, o mundo não aparece */
}

/* O cursor entrou na janela (por exemplo, depois de trocar de janela
   com Alt+Tab): ele chega pela borda, então o próximo movimento só o
   leva ao centro, sem girar o olhar */
void entradaJanela(int estado)
{
    if (estado == GLUT_ENTERED) recentrar = 1;
}

/* ------------------------------------------------------------------ */
/* Zoom: a roda e as teclas + e - mudam o campo de visão (trocam a    */
/* lente), sem mover a câmera. Passos de 5 graus, entre FOV_MIN e     */
/* FOV_MAX. glutMouseWheelFunc é extensão da freeglut, por isso       */
/* GL/freeglut.h.                                                     */
/* ------------------------------------------------------------------ */

/* +1 aproxima, -1 afasta; usada pela roda e pelas teclas + e - */
void mudaZoom(int direcao)
{
    campoDeVisao -= direcao * 5.0f;         /* fov menor = mais perto */
    if (campoDeVisao < FOV_MIN) campoDeVisao = FOV_MIN;
    if (campoDeVisao > FOV_MAX) campoDeVisao = FOV_MAX;

    aplicaProjecao();
}

void rodaMouse(int roda, int direcao, int x, int y)
{
    (void)roda; (void)x; (void)y;
    if (estadoJogo == ESTADO_JOGANDO && !modoDemonstracao)
        itemSelecionado = (itemSelecionado + (direcao > 0 ? 1 : NUM_ITENS - 1)) % NUM_ITENS;
    glutPostRedisplay();
}

/* ------------------------------------------------------------------ */
/* Atualização, a cada quadro (glutIdleFunc). dt é o tempo desde o    */
/* quadro anterior, limitado a DT_MAXIMO; posição += velocidade x dt  */
/* deixa a velocidade igual em qualquer taxa de quadros.              */
/*                                                                    */
/* A frente e a direita saem só do yaw, então o avanço fica no plano  */
/* do chão. A direção das teclas é normalizada (a diagonal não fica   */
/* mais rápida), R multiplica o passo e moveJogador() aplica a        */
/* colisão. No fim, a animação de caminhada avança com a distância    */
/* realmente andada.                                                  */
/* ------------------------------------------------------------------ */

int ultimoTempo = 0;    /* tempo da atualização anterior, em ms */

float faseCaminhada = 0.0f;      /* radianos; avança com a distância andada */
float amplitudeCaminhada = 0.0f; /* 0 parado, 1 andando; suaviza o balanço */

static float dtDoQuadro = 0.0f;     /* o dt da última atualizaJogo, para o áudio */

static void atualizaJogo(void)
{
    int agora = glutGet(GLUT_ELAPSED_TIME);
#if DEMO_UI_PAUSE_CLOCK
    /* No modo didático, o relógio fica congelado enquanto o jogo está
       pausado. Ao retornar, dt inclui toda a duração da pausa. */
    if (estadoJogo != ESTADO_JOGANDO) {
        glutPostRedisplay();
        return;
    }

    float dt = (agora - ultimoTempo) / 1000.0f;
    ultimoTempo = agora;
#else
    float dt = (agora - ultimoTempo) / 1000.0f;
    ultimoTempo = agora;
    if (dt > DT_MAXIMO) dt = DT_MAXIMO;

    if (estadoJogo != ESTADO_JOGANDO) {
        glutPostRedisplay();
        return;
    }
#endif

    if (modoDemonstracao) {
        anguloDemonstracao += 35.0f * dt;
        if (anguloDemonstracao >= 360.0f) anguloDemonstracao -= 360.0f;
        glutPostRedisplay();
        return;
    }

    if (dt <= 0.0f) return;                 /* sem tempo, nada a simular */
    dtDoQuadro = dt;
    anguloSol += (360.0f / duracaoCiclo) * dt;
    if (anguloSol >= 360.0f) anguloSol -= 360.0f;

    float passo = VELOCIDADE * dt * fatorMovimento;    /* lenta na lava */
    float giro  = VELOCIDADE_GIRO * dt;
    if (teclas['r']) passo *= FATOR_CORRIDA;    /* correr */

    if (especiais[GLUT_KEY_LEFT])  yaw -= giro;
    if (especiais[GLUT_KEY_RIGHT]) yaw += giro;

    float rad = yaw * PI / 180.0f;
    float frenteX  =  sinf(rad), frenteZ  = -cosf(rad);
    float direitaX =  cosf(rad), direitaZ =  sinf(rad);

    /* direção desejada no chão: cada tecla vale 1 (pressionada) ou 0 */
    float frente = (float)(teclas['w'] - teclas['s']);
    float lado   = (float)(teclas['d'] - teclas['a']);
    float mx = frenteX * frente + direitaX * lado;
    float mz = frenteZ * frente + direitaZ * lado;

    float comprimento = sqrtf(mx * mx + mz * mz);
    if (comprimento > 0.0f) {               /* normaliza: na diagonal o */
        mx /= comprimento;                  /* comprimento seria 1.41   */
        mz /= comprimento;
    }

    /* Física (semana 9): a altura não é mais controlada por teclas. O
       espaço, lido por estado, só dá a velocidade inicial do pulo, e só
       com o personagem apoiado. A cada atualização, a velocidade recebe
       a gravidade vezes dt e a posição recebe a velocidade vezes dt (uma
       integração numérica). A velocidade de queda é limitada. */
    if (teclas[' '] && jogadorNoChao) {
        velocidadeY = VELOCIDADE_PULO;
        s11_jump(jogadorX, jogadorY, jogadorZ);
    }
    velocidadeY -= GRAVIDADE * dt;
    if (velocidadeY < -VELOCIDADE_QUEDA_MAXIMA)
        velocidadeY = -VELOCIDADE_QUEDA_MAXIMA;

    float antesX = jogadorX, antesZ = jogadorZ;
    /* o impacto é lido ANTES de moveJogador zerar a velocidade vertical */
    int estavaNoChao = jogadorNoChao;
    float velocidadeImpacto = velocidadeY;
    moveJogador(mx * passo, velocidadeY * dt, mz * passo);
    if (!estavaNoChao && jogadorNoChao && velocidadeImpacto < -2.0f) {
        int solo = materialDeApoio();       /* poeira e passo ao aterrissar */
        if (solo != AGUA && solo != VAZIO) s11_land(jogadorX, jogadorY, jogadorZ, solo);
    }
    atualizaPedacos();      /* semana 12: gera e descarta pedaços em volta */
    if (estadoJogo != ESTADO_JOGANDO) {     /* a queda matou: o mundo para */
        glutPostRedisplay();
        return;
    }

    /* animação: quanto o personagem realmente andou no chão (a colisão
       pode ter recusado parte do movimento) */
    float andou = sqrtf((jogadorX - antesX) * (jogadorX - antesX) +
                        (jogadorZ - antesZ) * (jogadorZ - antesZ));
    faseCaminhada += andou * FASE_POR_BLOCO;
    if (andou > 0.0f) amplitudeCaminhada += VELOCIDADE_AMPLITUDE * dt;
    else              amplitudeCaminhada -= VELOCIDADE_AMPLITUDE * dt;
    if (amplitudeCaminhada > 1.0f) amplitudeCaminhada = 1.0f;
    if (amplitudeCaminhada < 0.0f) amplitudeCaminhada = 0.0f;

    /* o resto do mundo, depois do movimento do personagem; a mira vem por
       último, com a câmera, os inimigos e os blocos já atualizados */
    atualizaInimigos(dt);
    atualizaItens(dt);
    atualizaMira();

    glutPostRedisplay();
}

#ifdef _WIN32
static HWND janelaDoJogo = NULL;    /* preenchida em main */
#endif

/* Pausa quando outra janela passa à frente (Alt+Tab, notificação): as
   teclas e botões soltos lá não chegam aqui. A GLUT não avisa a troca de
   foco, por isso a pergunta é feita ao Windows a cada quadro. */
static void pausaSemFoco(void)
{
#ifdef _WIN32
    if (estadoJogo == ESTADO_JOGANDO && janelaDoJogo != NULL &&
        GetForegroundWindow() != janelaDoJogo)
        abreMenu();
#endif
}

/* A atualização de cada quadro (glutIdleFunc): o jogo e, depois, o
   áudio e as partículas da semana 11. Fora do jogo (menus, pausa,
   demonstração de iluminação), os sons contínuos ficam em silêncio. */
void atualiza(void)
{
    float dx, dy, dz, cx, cy, cz, ax, ay, az;
    int tipo, naAgua;

    dtDoQuadro = 0.0f;
    pausaSemFoco();
    atualizaJogo();
    if (estadoJogo != ESTADO_JOGANDO || modoDemonstracao) {
        s11_audio_pause();
        return;
    }

    /* mundo (luzes, lava, vento) e combate (dano, ferramentas, desafio);
       dtDoQuadro é 0 se o jogo não avançou neste quadro */
    atualizaAmbiente(dtDoQuadro);
    if (estadoJogo == ESTADO_JOGANDO)       /* a lava pode ter matado */
        atualizaCombate(dtDoQuadro);
    if (estadoJogo != ESTADO_JOGANDO) {     /* o combate pode ter acabado o jogo */
        s11_audio_pause();
        return;
    }

    direcaoDoOlhar(&dx, &dy, &dz);
    tipo = materialDeApoio();
    naAgua = blocoNoMundo((int)floorf(jogadorX), (int)floorf(jogadorY + .1f),
                          (int)floorf(jogadorZ)) == AGUA ||
             blocoNoMundo((int)floorf(jogadorX), (int)floorf(jogadorY - .15f),
                          (int)floorf(jogadorZ)) == AGUA;

    /* o ouvinte fica na câmera de verdade, também em terceira pessoa */
    posicaoDoOlho(&cx, &cy, &cz);
    if (modoCamera == TERCEIRA_PESSOA) {
        float vx, vy, vz, len;
        alvoDaCamera(&vx, &vy, &vz);
        vx -= cx; vy -= cy; vz -= cz;
        len = sqrtf(vx * vx + vy * vy + vz * vz);
        if (len > 0.0001f) { dx = vx / len; dy = vy / len; dz = vz / len; }
    }
    fonteDeAgua(cx, cy, cz, &ax, &ay, &az);
    s11_update(dtDoQuadro, jogadorX, jogadorY, jogadorZ, cx, cy, cz, dx, dy, dz,
               naAgua ? AGUA : tipo, jogadorNoChao,
               1.0f - suave((sinf(anguloSol * PI / 180.0f) + .15f) / .35f), GRAVIDADE,
               10.5f, (float)alturaDoTerreno(10, 10) + 1.0f, 10.5f,
               ax, ay, az);
}


/* ================================================================== */
/* MENU                                                               */
/*                                                                    */
/* Menu de pausa, como o do Minecraft: ESC abre e fecha, o jogo para de */
/* se mover, o cursor fica livre e a tela mostra as instruções de     */
/* movimentação por cima da cena escurecida. Com o menu aberto, Q sai do */
/* jogo.                                                              */
/* ================================================================== */


EstadoJogo estadoJogo = ESTADO_MENU_PRINCIPAL;
int botaoSelecionado = 0;
int fpsExibido = 0;

void abreMenu(void)
{
    if (estadoJogo == ESTADO_JOGANDO) {
        estadoJogo = ESTADO_PAUSADO;
        botaoSelecionado = 0;
        soltaEntradas();
        liberaCursor();
    }
}

void fechaMenu(void)
{
    EstadoJogo estadoAnterior = estadoJogo;
    estadoJogo = ESTADO_JOGANDO;
    soltaEntradas();                        /* a tecla do menu não vale no jogo */
    capturaCursor();
#if DEMO_UI_PAUSE_CLOCK
    /* O menu principal não deve gerar um arremesso ao iniciar. O defeito
       demonstrado vale somente para o retorno de uma pausa. */
    if (estadoAnterior != ESTADO_PAUSADO)
        ultimoTempo = glutGet(GLUT_ELAPSED_TIME);
#else
    (void)estadoAnterior;
    ultimoTempo = glutGet(GLUT_ELAPSED_TIME);
#endif
}

void alternaMenu(void)
{
    if (estadoJogo == ESTADO_JOGANDO) abreMenu();
    else if (estadoJogo == ESTADO_PAUSADO) fechaMenu();
}

/* ------------------------------------------------------------------ */
/* Texto                                                              */
/* As fontes da GLUT (glutBitmapCharacter) usam a codificação         */
/* Latin-1: um byte por letra, e as letras acentuadas do português    */
/* têm códigos de 192 a 255. Este arquivo, como o resto do código,    */
/* está em UTF-8, em que essas mesmas letras ocupam DOIS bytes (por   */
/* exemplo, "ç" é 0xC3 0xA7). Enviados direto para a GLUT, os dois    */
/* bytes virariam dois símbolos estranhos.                            */
/* proximoCaractere() lê um caractere UTF-8 e devolve o código        */
/* Latin-1 dele. Nos dois bytes 110xxxxx 10yyyyyy, os bits xxxxx e    */
/* yyyyyy juntos formam o código: (b1 & 0x1F) << 6 | (b2 & 0x3F).     */
/* Caracteres fora do Latin-1 (como as setas) viram '?', por isso o   */
/* menu escreve "seta para cima" em vez do símbolo.                   */
/* ------------------------------------------------------------------ */

#define FONTE       GLUT_BITMAP_HELVETICA_18
#define FONTE_TITULO GLUT_BITMAP_TIMES_ROMAN_24

static int proximoCaractere(const char **texto)
{
    unsigned char b1 = (unsigned char)**texto;
    (*texto)++;

    if (b1 < 0x80) return b1;                       /* ASCII: 1 byte */

    if ((b1 & 0xE0) == 0xC0 && **texto) {           /* 2 bytes */
        unsigned char b2 = (unsigned char)**texto;
        int codigo = ((b1 & 0x1F) << 6) | (b2 & 0x3F);
        (*texto)++;
        return codigo <= 0xFF ? codigo : '?';
    }

    while ((**texto & 0xC0) == 0x80) (*texto)++;    /* pula o resto */
    return '?';
}

/* largura do texto na tela, em pixels */
static int larguraTexto(void *fonte, const char *texto)
{
    int largura = 0;
    while (*texto)
        largura += glutBitmapWidth(fonte, proximoCaractere(&texto));
    return largura;
}

/* escreve com o início da linha de base em (x, y), em pixels */
static void escreve(void *fonte, float x, float y, const char *texto)
{
    glRasterPos2f(x, y);
    while (*texto)
        glutBitmapCharacter(fonte, proximoCaractere(&texto));
}

/* um retângulo preenchido, em pixels */
static void retangulo(float x0, float y0, float x1, float y1)
{
    glBegin(GL_QUADS);
    glVertex2f(x0, y0); glVertex2f(x1, y0);
    glVertex2f(x1, y1); glVertex2f(x0, y1);
    glEnd();
}

/* ------------------------------------------------------------------ */
/* Interface 2D: esta e a unica passada que usa coordenadas em pixels. */
/* As duas matrizes sao guardadas para a camera 3D nao deslocar a UI.  */
/* ------------------------------------------------------------------ */

void iniciaInterface(void)
{
    glMatrixMode(GL_PROJECTION);
    glPushMatrix();
    glLoadIdentity();
    /* Mantem uma unidade em x/y igual a um pixel, mas deixa profundidade
       suficiente para os mini-cubos da barra usarem o Z-buffer. */
    glOrtho(0, larguraJanela, 0, alturaJanela, -200.0, 200.0);
    glMatrixMode(GL_MODELVIEW);
#if DEMO_UI_MATRIX_ONLY
    /* Defeito intencional para a demonstração: a matriz de modelo e visão
       continua contendo o gluLookAt da câmera. */
#else
    glPushMatrix();
    glLoadIdentity();
#endif

    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glDisable(GL_LIGHTING);
    glDisable(GL_FOG);
    glDisable(GL_TEXTURE_2D);
}

void terminaInterface(void)
{
    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);
    glEnable(GL_TEXTURE_2D);
    /* Os elementos da UI usam texturas próprias. A cena 3D do próximo
       quadro deve voltar a encontrar o atlas ligado ao estado corrente. */
    glBindTexture(GL_TEXTURE_2D, atlas);
    glEnable(GL_CULL_FACE);
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_LIGHTING);                  /* a cena 3D usa luz e neblina */
    glEnable(GL_FOG);
#if DEMO_UI_MATRIX_ONLY
    /* A matriz MODELVIEW não foi empilhada neste modo didático. */
#else
    glPopMatrix();
#endif
    glMatrixMode(GL_PROJECTION);
    glPopMatrix();
    glMatrixMode(GL_MODELVIEW);
}

static void desenhaTextoCentralizado(void *fonte, float x, float y,
                                     const char *texto)
{
    escreve(fonte, x - larguraTexto(fonte, texto) / 2.0f, y, texto);
}

static void desenhaImagemUI(const TexturaUI *imagem,
                            float x, float y, float largura, float altura)
{
    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, imagem->id);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);

    glBegin(GL_QUADS);
    /* O PPM é lido de cima para baixo; as coordenadas verticais são
       invertidas para a imagem aparecer na orientação original. */
    glTexCoord2f(0.0f, 1.0f); glVertex2f(x, y);
    glTexCoord2f(1.0f, 1.0f); glVertex2f(x + largura, y);
    glTexCoord2f(1.0f, 0.0f); glVertex2f(x + largura, y + altura);
    glTexCoord2f(0.0f, 0.0f); glVertex2f(x, y + altura);
    glEnd();

    glDisable(GL_BLEND);
    glDisable(GL_TEXTURE_2D);
}

static float larguraLimitada(float larguraOriginal, float larguraMaxima,
                             float margem)
{
    float disponivel = larguraJanela - 2.0f * margem;
    if (disponivel < 1.0f) disponivel = 1.0f;
    return larguraOriginal < larguraMaxima
        ? (larguraOriginal < disponivel ? larguraOriginal : disponivel)
        : (larguraMaxima < disponivel ? larguraMaxima : disponivel);
}

static void desenhaIdentidadeMenuPrincipal(void)
{
    float larguraLogo = larguraLimitada((float)texturaLogo.largura,
                                         760.0f, 40.0f);
    float alturaLogo = larguraLogo * texturaLogo.altura / texturaLogo.largura;
    float xLogo = (larguraJanela - larguraLogo) / 2.0f;
    float yLogo = alturaJanela - 28.0f - alturaLogo;

    float larguraSubtitulo = larguraLimitada((float)texturaSubtitulo.largura,
                                              380.0f, 40.0f);
    float alturaSubtitulo = larguraSubtitulo * texturaSubtitulo.altura /
                            texturaSubtitulo.largura;
    float xSubtitulo = (larguraJanela - larguraSubtitulo) / 2.0f;
    float ySubtitulo = yLogo - alturaSubtitulo + 8.0f;

    float larguraVersao = larguraLimitada((float)texturaVersao.largura,
                                           150.0f, 20.0f);
    float alturaVersao = larguraVersao * texturaVersao.altura /
                         texturaVersao.largura;

    desenhaImagemUI(&texturaLogo, xLogo, yLogo, larguraLogo, alturaLogo);
    desenhaImagemUI(&texturaSubtitulo, xSubtitulo, ySubtitulo,
                    larguraSubtitulo, alturaSubtitulo);
    desenhaImagemUI(&texturaVersao, 20.0f, 20.0f,
                    larguraVersao, alturaVersao);
}

static int numeroBotoesTela(void)
{
    if (estadoJogo == ESTADO_MENU_PRINCIPAL) return 2;
    if (estadoJogo == ESTADO_PAUSADO) return 3;
    if (estadoJogo == ESTADO_INSTRUCOES) return 0;  /* retorno pelo teclado */
    return 2;                               /* morte, vitória e derrota */
}

static void acionaBotaoTela(int indice)
{
    if (estadoJogo == ESTADO_MENU_PRINCIPAL) {
        if (indice == 0) fechaMenu();
        else exit(0);
    } else if (estadoJogo == ESTADO_PAUSADO) {
        if (indice == 0) fechaMenu();
        else if (indice == 1) {
            estadoJogo = ESTADO_INSTRUCOES;
            botaoSelecionado = 0;
        } else exit(0);
    } else if (estadoJogo == ESTADO_INSTRUCOES) {
        estadoJogo = ESTADO_PAUSADO;
        botaoSelecionado = 0;
    } else {                                /* morte, vitória e derrota */
        recomecaPartida();
        if (indice == 0) fechaMenu();
        else estadoJogo = ESTADO_MENU_PRINCIPAL;
        botaoSelecionado = 0;
    }
}

static void limitesBotao(int indice, float *x0, float *y0,
                         float *x1, float *y1)
{
    float centroY;

    if (numeroBotoesTela() == 3)
        centroY = alturaJanela * (indice == 0 ? 0.42f :
                                  indice == 1 ? 0.29f : 0.16f);
    else if (numeroBotoesTela() == 1)
        centroY = alturaJanela * 0.16f;
    else
        centroY = alturaJanela * (indice == 0 ? 0.38f : 0.25f);

    *x0 = (larguraJanela - 300.0f) / 2.0f;
    *x1 = *x0 + 300.0f;
    *y0 = centroY - 36.0f;
    *y1 = centroY + 36.0f;
}

static int pontoNoBotao(int x, int y, int indice)
{
    float x0, y0, x1, y1;
    limitesBotao(indice, &x0, &y0, &x1, &y1);
#if !DEMO_UI_RAW_MOUSE_Y
    y = alturaJanela - y;
#endif
    return x >= x0 && x <= x1 && y >= y0 && y <= y1;
}

static void desenhaBotao(int indice, const char *texto)
{
    float x0, y0, x1, y1;
    limitesBotao(indice, &x0, &y0, &x1, &y1);

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(indice == botaoSelecionado ? 0.10f : 0.06f,
              indice == botaoSelecionado ? 0.65f : 0.18f,
              indice == botaoSelecionado ? 0.95f : 0.25f, 0.95f);
    retangulo(x0, y0, x1, y1);
    glDisable(GL_BLEND);

    glColor3f(1.0f, 1.0f, 1.0f);
    desenhaTextoCentralizado(FONTE_TITULO, (x0 + x1) / 2.0f, y0 + 23.0f, texto);
}

/* Desenha um bloco real, reduzido e girado, dentro de um slot 2D. O
   centro e a posicao continuam em pixels; apenas a aparencia do item
   usa a geometria 3D ja existente. */
static void desenhaIconeBloco3D(int tipo, float x, float y, float lado)
{
    float tamanho = lado * 0.429f; /* aumento de 10% sobre a escala atual */

    glPushMatrix();
    glTranslatef(x + lado / 2.0f, y + lado / 2.0f, 0.0f);
    glRotatef(28.0f, 1.0f, 0.0f, 0.0f);
    glRotatef(-42.0f, 0.0f, 1.0f, 0.0f);
    glScalef(tamanho, tamanho, tamanho);
    glTranslatef(-0.5f, -0.5f, -0.5f);

    glEnable(GL_TEXTURE_2D);
    glBindTexture(GL_TEXTURE_2D, atlas);
    glEnable(GL_CULL_FACE);
    glEnable(GL_DEPTH_TEST);
    glDepthMask(GL_TRUE);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(1.0f, 1.0f, 1.0f, 1.0f);
    desenhaBloco(tipo, 1.0f, TODAS_FACES);
    glDisable(GL_BLEND);
    glDepthMask(GL_TRUE);
    glDisable(GL_DEPTH_TEST);
    glDisable(GL_CULL_FACE);
    glPopMatrix();
}

#define LADO_ESPACO_BARRA 58.0f     /* lado de cada espaço da barra, em pixels */

/* Canto inferior esquerdo e tamanho do painel da barra de itens. Os
   corações da vida usam a mesma conta, para ficarem logo acima dela. */
static void limitesBarraItens(float *x0, float *y0, float *largura, float *altura)
{
    float espaco = 6.0f;
    *largura = NUM_ITENS * LADO_ESPACO_BARRA + (NUM_ITENS - 1) * espaco + 24.0f;
    *altura  = LADO_ESPACO_BARRA + 24.0f;
#if DEMO_UI_FIXED_BAR
    /* Defeito intencional: a barra fica presa à posição da janela inicial. */
    *x0 = DEMO_UI_FIXED_BAR_X;
#else
    *x0 = (larguraJanela - *largura) / 2.0f;
#endif
    *y0 = 18.0f;
}

static void desenhaBarraItens(void)
{
    float lado = LADO_ESPACO_BARRA, espaco = 6.0f;
    float largura, alturaPainel, x0, y0;
    int i;

    limitesBarraItens(&x0, &y0, &largura, &alturaPainel);

    glDisable(GL_TEXTURE_2D);
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.02f, 0.02f, 0.03f, 0.80f);
    retangulo(x0, y0, x0 + largura, y0 + alturaPainel);
    glDisable(GL_BLEND);

    /* Limpa somente a profundidade para os cubos da interface nao serem
       escondidos pela cena 3D ja desenhada. */
    glClear(GL_DEPTH_BUFFER_BIT);

    for (i = 0; i < NUM_ITENS; i++) {
        float x = x0 + 12.0f + i * (lado + espaco);
        glColor3f(i == itemSelecionado ? 1.0f : 0.35f,
                  i == itemSelecionado ? 0.85f : 0.35f,
                  i == itemSelecionado ? 0.20f : 0.35f);
        retangulo(x - 2.0f, y0 + 10.0f, x + lado + 2.0f, y0 + lado + 14.0f);
        desenhaIconeBloco3D(tiposItens[i], x, y0 + 12.0f, lado);
        glDisable(GL_TEXTURE_2D);
        { char quantidade[16];
          sprintf(quantidade, "%d", contagem[tiposItens[i]]);
          float textoX = x + lado - larguraTexto(FONTE, quantidade) - 3.0f;
          float textoY = y0 + 15.0f;
          /* sombra preta deslocada para destacar o numero */
          glColor3f(0.0f, 0.0f, 0.0f);
          escreve(FONTE, textoX + 1.0f, textoY - 1.0f, quantidade);
          glColor3f(1.0f, 1.0f, 1.0f);
          escreve(FONTE, textoX, textoY, quantidade); }
    }
}

/* ------------------------------------------------------------------ */
/* Corações da vida, como no Minecraft: dez corações logo acima da    */
/* barra, à esquerda, cada um valendo 2 pontos de VIDA_JOGADOR (20).  */
/* Com vida ímpar, o último aparece pela metade. Cada coração é um    */
/* desenho de 9 x 8 pixels, feito de quadradinhos (retangulo), com    */
/* contorno, preenchimento e um brilho:                               */
/*   K contorno   R vermelho   W brilho   . transparente              */
/* A linha 0 é a de cima. Logo depois de um dano (invulnerabilidade), */
/* o contorno pisca em branco.                                        */
/* ------------------------------------------------------------------ */

static const char *desenhoCoracao[8] = {
    ".KK...KK.",
    "KRRK.KRRK",
    "KRWRKRRRK",
    "KRRRRRRRK",
    ".KRRRRRK.",
    "..KRRRK..",
    "...KRK...",
    "....K....",
};

#define PIXEL_CORACAO 2.5f          /* tamanho de cada quadradinho, em pixels */

/* cheio: 2, meio: 1, vazio: 0; (x, y) é o canto inferior esquerdo */
static void desenhaCoracao(float x, float y, int cheio, int pisca)
{
    int linha, coluna;

    for (linha = 0; linha < 8; linha++)
        for (coluna = 0; coluna < 9; coluna++) {
            char c = desenhoCoracao[linha][coluna];
            float px = x + coluna * PIXEL_CORACAO;
            float py = y + (7 - linha) * PIXEL_CORACAO;   /* linha 0 fica em cima */
            int preenchido = cheio == 2 || (cheio == 1 && coluna <= 4);

            if (c == '.') continue;
            if (c == 'K') {
                if (pisca) glColor3f(1.0f, 1.0f, 1.0f);
                else       glColor3f(0.0f, 0.0f, 0.0f);
            } else if (!preenchido) {
                glColor3f(0.22f, 0.22f, 0.22f);           /* parte vazia */
            } else if (c == 'W') {
                glColor3f(1.0f, 0.75f, 0.75f);            /* brilho */
            } else {
                glColor3f(0.85f, 0.08f, 0.08f);
            }
            retangulo(px, py, px + PIXEL_CORACAO, py + PIXEL_CORACAO);
        }
}

static void desenhaCoracoes(void)
{
    float x0, y0, largura, altura;
    int pisca = invulnerabilidade > 0.0f && (int)(invulnerabilidade * 8.0f) % 2 == 0;
    int i;

    limitesBarraItens(&x0, &y0, &largura, &altura);
    glDisable(GL_TEXTURE_2D);

    for (i = 0; i < VIDA_JOGADOR / 2; i++) {
        int resto = vidaJogador - 2 * i;              /* vida que sobra para este */
        int cheio = resto >= 2 ? 2 : (resto == 1 ? 1 : 0);
        desenhaCoracao(x0 + 4.0f + i * 10.0f * PIXEL_CORACAO,
                       y0 + altura + 6.0f, cheio, pisca);
    }
}

static void desenhaInstrucoes(void)
{
    static const char *linhas[][2] = {
        { "W / A / S / D",          "andar" },
        { "R (segurando)",          "correr" },
        { "Espaco",                 "pular" },
        { "Mouse / setas",          "olhar ao redor" },
        { "Botao esquerdo",         "atacar / segurar para quebrar bloco" },
        { "Botao direito",          "colocar o bloco da barra" },
        { "1 a 9 / roda",           "escolher o espaco da barra" },
        { "C",                      "mao, picareta ou espada" },
        { "Tab",                    "liberar ou capturar o cursor" },
        { "V ou F5",                "alternar primeira/terceira pessoa" },
        { "P",                      "alternar perspectiva/ortografica" },
        { "+ / -",                  "aproximar ou afastar" },
        { "B",                      "ligar ou desligar o vento nas plantas" },
        { "O",                      "sol ou lampada pontual" },
        { "X",                      "atlas ou texturas procedurais" },
        { "I",                      "demonstracao de iluminacao" },
        { "  1 2 3 / F G / E",      "  luz / sombreamento / emissao" },
        { "K / H",                  "4 pedacos a frente / voltar ao inicio" },
        { "ESC",                    "abrir pausa ou voltar" },
        { "Q (menu)",               "sair do jogo" }
    };
    int i;
    float painelY = 78.0f;
    float painelW = larguraJanela < 868 ? larguraJanela - 48.0f : 820.0f;
    float painelX = (larguraJanela - painelW) / 2.0f;
    float painelH = alturaJanela - 120.0f;

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.03f, 0.05f, 0.08f, 0.94f);
    retangulo(painelX, painelY, painelX + painelW, painelY + painelH);
    glDisable(GL_BLEND);

    glColor3f(1.0f, 0.86f, 0.30f);
    desenhaTextoCentralizado(FONTE_TITULO, larguraJanela / 2.0f,
                             painelY + painelH - 42.0f, "INSTRUÇÕES");

    for (i = 0; i < (int)(sizeof(linhas) / sizeof(linhas[0])); i++) {
        float y = painelY + painelH - 88.0f - i * 26.0f;
        glColor3f(1.0f, 0.86f, 0.30f);
        escreve(FONTE, painelX + 28.0f, y, linhas[i][0]);
        glColor3f(0.92f, 0.92f, 0.92f);
        escreve(FONTE, painelX + 220.0f, y, linhas[i][1]);
    }

}

static void desenhaInformacoes(void)
{
    char texto[192];
    /* semana 12: a semente e o pedaço do personagem, para acompanhar a
       conversão mundo -> pedaço nas demonstrações */
    sprintf(texto, "FPS: %d   Vida: %d   %s   Posicao: (%.2f, %.2f, %.2f)"
                   "   Pedaco: (%d, %d)   Semente: %u",
            fpsExibido, vidaJogador, ehNoite() ? "Noite" : "Dia",
            jogadorX, jogadorY, jogadorZ,
            pedacoDe((int)floorf(jogadorX)), pedacoDe((int)floorf(jogadorZ)),
            semente);
    glDisable(GL_TEXTURE_2D);
    glColor3f(1.0f, 1.0f, 1.0f);
    escreve(FONTE, 14.0f, alturaJanela - 28.0f, texto);
}

/* por cima do jogo: o desafio, a ferramenta na mão, o progresso da quebra
   e o clarão vermelho do dano, que se apaga sozinho */
void desenhaHudCombate(void)
{
    static const char *nomes[NUM_FERRAMENTAS] = { "Mão", "Picareta", "Espada" };
    float cx = larguraJanela / 2.0f, cy = alturaJanela / 2.0f;
    float x0, y0, largura, altura, meia;
    char texto[64];

    limitesBarraItens(&x0, &y0, &largura, &altura);
    glColor3f(1.0f, 1.0f, 1.0f);
    escreve(FONTE, x0 + largura - 4.0f - larguraTexto(FONTE, nomes[ferramenta]),
            y0 + altura + 10.0f, nomes[ferramenta]);

    sprintf(texto, "Noite %d/%d · Abates %d/%d", noitesVencidas + 1, NOITES_DESAFIO,
            abates, ABATES_DESAFIO);
    meia = larguraTexto(FONTE, texto) / 2.0f + 14.0f;
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.02f, 0.02f, 0.03f, 0.65f);
    retangulo(cx - meia, alturaJanela - 72.0f, cx + meia, alturaJanela - 42.0f);
    glDisable(GL_BLEND);
    glColor3f(1.0f, 0.86f, 0.30f);
    desenhaTextoCentralizado(FONTE, cx, alturaJanela - 62.0f, texto);

    if (progressoQuebra > 0.0f) {
        glColor3f(0.0f, 0.0f, 0.0f);
        retangulo(cx - 42, cy - 34, cx + 42, cy - 22);
        glColor3f(0.35f, 0.85f, 0.35f);
        retangulo(cx - 40, cy - 32, cx - 40 + 80 * progressoQuebra, cy - 24);
    }

    if (clarao > 0.0f) {
        glEnable(GL_BLEND);
        glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
        glColor4f(0.80f, 0.0f, 0.0f, 0.45f * clarao / DURACAO_CLARAO);
        retangulo(0, 0, larguraJanela, alturaJanela);
        glDisable(GL_BLEND);
    }
}

/* telas de morte, vitória e derrota, sobre a cena escurecida */
void desenhaTelaFinal(void)
{
    static const char *causas[] = {         /* na ordem das CAUSA_ */
        "Um zumbi pegou você",
        "Você caiu de muito alto",
        "Uma flecha acertou você",
        "Um creeper explodiu perto de você",
        "Você tentou nadar na lava"
    };
    float cx = larguraJanela / 2.0f;
    int vitoria = estadoJogo == ESTADO_VITORIA, morte = estadoJogo == ESTADO_MORTO;
    char resumo[96];

    if (vitoria) glColor3f(0.45f, 0.95f, 0.40f);
    else         glColor3f(0.95f, 0.25f, 0.20f);
    desenhaTextoCentralizado(FONTE_TITULO, cx, alturaJanela * 0.72f,
                             vitoria ? "VITÓRIA" : morte ? "VOCÊ MORREU"
                                                         : "PRAZO ESGOTADO");
    glColor3f(1.0f, 1.0f, 1.0f);
    desenhaTextoCentralizado(FONTE, cx, alturaJanela * 0.65f,
                             vitoria ? "Você sobreviveu às noites e abateu inimigos suficientes" :
                             morte   ? causas[causaDaMorte] :
                                       "Amanheceu e faltaram abates");
    sprintf(resumo, "Tempo: %d:%02d   Abates: %d/%d", (int)tempoDesafio / 60,
            (int)tempoDesafio % 60, abates, ABATES_DESAFIO);
    desenhaTextoCentralizado(FONTE, cx, alturaJanela * 0.60f, resumo);
    desenhaBotao(0, morte ? "RENASCER" : "JOGAR DE NOVO");
    desenhaBotao(1, "MENU PRINCIPAL");
}

/* Sem a barra de espaço: quem morre pulando recomeçaria sem ver a tela */
void tecladoTelaFinal(unsigned char tecla)
{
    if (tecla == 9) botaoSelecionado = (botaoSelecionado + 1) % 2;
    else if (tecla == 13) acionaBotaoTela(botaoSelecionado);
    else if (tolower(tecla) == 'q') exit(0);
}

void movimentoInterface(int x, int y)
{
    if (estadoJogo != ESTADO_JOGANDO) {     /* menus e telas finais */
        int i;
        for (i = 0; i < numeroBotoesTela(); i++)
            if (pontoNoBotao(x, y, i)) {
                botaoSelecionado = i;
                glutPostRedisplay();
                return;
            }
    }
}

void desenhaInterface(void)
{
    if (estadoJogo == ESTADO_JOGANDO) {
        desenhaMira();
        desenhaBarraItens();
        desenhaCoracoes();
        desenhaInformacoes();
        desenhaHudCombate();
        return;
    }

    if (estadoJogo == ESTADO_MENU_PRINCIPAL)
        desenhaFundoMenuPrincipal();

    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glColor4f(0.0f, 0.0f, 0.0f,
              estadoJogo == ESTADO_MENU_PRINCIPAL ? escurecimentoMenuPrincipal
                                                  : 0.50f);
    retangulo(0, 0, larguraJanela, alturaJanela);
    glDisable(GL_BLEND);

    if (estadoJogo == ESTADO_MORTO || estadoJogo == ESTADO_VITORIA ||
        estadoJogo == ESTADO_DERROTA) {
        desenhaTelaFinal();
        return;
    }

    if (estadoJogo == ESTADO_INSTRUCOES) {
        desenhaInstrucoes();
        return;
    }

    if (estadoJogo == ESTADO_MENU_PRINCIPAL) {
        desenhaIdentidadeMenuPrincipal();
    } else {
        glColor3f(1.0f, 0.86f, 0.30f);
        desenhaTextoCentralizado(FONTE_TITULO, larguraJanela / 2.0f,
                                 alturaJanela * 0.72f, "PAUSADO");
    }
    desenhaBotao(0, estadoJogo == ESTADO_MENU_PRINCIPAL ? "JOGAR" : "CONTINUAR");
    if (estadoJogo == ESTADO_MENU_PRINCIPAL) {
        desenhaBotao(1, "SAIR");
    } else {
        desenhaBotao(1, "INSTRUÇÕES");
        desenhaBotao(2, "SAIR");
    }

    glColor3f(0.82f, 0.82f, 0.86f);
    if (estadoJogo == ESTADO_PAUSADO)
        desenhaTextoCentralizado(FONTE, larguraJanela / 2.0f,
                                 alturaJanela * 0.035f,
                                 "ESC ou CONTINUAR volta ao jogo");
}


/* ================================================================== */
/* MIRA E TÍTULO                                                      */
/*                                                                    */
/* Provisórios, até a interface da semana 10: uma cruz no centro da   */
/* tela e, no título da janela, FPS, vida, bloco escolhido, itens     */
/* recolhidos e dia ou noite.                                         */
/* ================================================================== */


/* Mira: uma cruz branca com borda preta, para aparecer em qualquer
   fundo. Desenhada por desenhaInterface(), já na projeção 2D em pixels,
   sem profundidade e sem luz (iniciaInterface). */
void desenhaMira(void)
{
    float cx = larguraJanela / 2.0f, cy = alturaJanela / 2.0f;

    glDisable(GL_TEXTURE_2D);
    glColor3f(0.0f, 0.0f, 0.0f);
    retangulo(cx - 11, cy - 3, cx + 11, cy + 3);
    retangulo(cx - 3, cy - 11, cx + 3, cy + 11);
    glColor3f(1.0f, 1.0f, 1.0f);
    retangulo(cx - 9, cy - 1, cx + 9, cy + 1);
    retangulo(cx - 1, cy - 9, cx + 1, cy + 9);
}

const char *nomeDoTipo(int tipo)
{
    switch (tipo) {
        case GRAMA:  return "Grama";
        case TERRA:  return "Terra";
        case PEDRA:  return "Pedra";
        case TRONCO: return "Tronco";
        case FOLHA:  return "Folha";
        case AREIA:  return "Areia";
        case NEVE:   return "Neve";
        case VIDRO:  return "Vidro";
        case NUVEM:  return "Nuvem";
        case ZUMBI_PELE: return "Carne";
        case PLANTA: return "Muda";
        case MACA:   return "Maca";
        case ARENITO:  return "Arenito";
        case CACTO:    return "Cacto";
        case TABUAS:   return "Tabuas";
        case TIJOLO:   return "Tijolo";
        case ARGILA:   return "Argila";
        case LANTERNA: return "Lanterna";
        case LAVA:     return "Lava";
        case AGUA:     return "Agua";
        case CAPIM:        return "Capim";
        case FLOR_AMARELA: return "Flor amarela";
        case ARBUSTO_SECO: return "Arbusto seco";
        case ESQUELETO_OSSO: return "Osso";
        case ARCO:           return "Arco";
        case FLECHA_HASTE:   return "Flecha";
        case CREEPER_PELE:   return "Polvora";
        default:     return "?";
    }
}

int tituloSujo = 1;

/* O título só é refeito a cada segundo (junto com o FPS) ou quando algo
   que ele mostra muda (tituloSujo): ASCII puro, porque a janela do
   sistema não usa a codificação do código-fonte */
void atualizaTitulo(int fps)
{
    char titulo[256];
    int n, tipo, algum = 0;

    n = snprintf(titulo, sizeof titulo,
                 "Minecraft | %d FPS | Vida %d | Bloco: %s | %s | Itens:",
                 fps, vidaJogador, nomeDoTipo(tiposItens[itemSelecionado]),
                 ehNoite() ? "noite" : "dia");

    for (tipo = 0; tipo < NUM_TIPOS; tipo++)
        if (contagem[tipo] > 0 && n < (int)sizeof titulo - 24) {
            n += snprintf(titulo + n, sizeof titulo - n, " %s %d",
                          nomeDoTipo(tipo), contagem[tipo]);
            algum = 1;
        }
    if (!algum)
        snprintf(titulo + n, sizeof titulo - n, " nenhum");

    glutSetWindowTitle(titulo);
}


/* ================================================================== */
/* QUADRO E PROGRAMA PRINCIPAL                                        */
/* ================================================================== */


/* ------------------------------------------------------------------ */
/* Quadro: a GLUT chama esta função sempre que a janela precisa ser   */
/* redesenhada. A cada chamada:                                       */
/*   1. apaga a imagem anterior (cor e profundidade)                  */
/*   2. posiciona a câmera (primeira ou terceira pessoa)              */
/*   3. desenha a cena e, em terceira pessoa, o personagem            */
/*   4. mostra o resultado na tela                                    */
/*   5. atualiza a contagem de FPS                                    */
/* ------------------------------------------------------------------ */

int inicioContagem = 0;   /* início da contagem de FPS (semana 1), em ms */
int quadros = 0;          /* quadros desenhados desde inicioContagem */
int fps = 0;              /* quadros no último segundo, para o título */

void desenha(void)
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity();

    if (modoDemonstracao) {
        /* A demonstração usa uma câmera própria, sem alterar a câmera do jogo. */
        glMatrixMode(GL_PROJECTION);
        glPushMatrix();
        glLoadIdentity();
        gluPerspective(50.0, (double)larguraJanela / (double)alturaJanela,
                       0.1, 100.0);
        glMatrixMode(GL_MODELVIEW);
        glLoadIdentity();
        gluLookAt(0.0, 2.8, 8.0, 0.0, 1.2, 0.0, 0.0, 1.0, 0.0);
        {
            const GLfloat posicaoDemo[] = { -3.0f, 6.0f, 5.0f,
                                             modoLuzPontual ? 1.0f : 0.0f };
            glLightfv(GL_LIGHT0, GL_POSITION, posicaoDemo);
            atualizaComponentesLuz();       /* a LIGHT0 estava com a luz do céu */
        }
        glDisable(GL_FOG);                  /* a neblina é só do mundo */
        desenhaDemonstracao();
        glEnable(GL_FOG);
        glMatrixMode(GL_PROJECTION);
        glPopMatrix();
        glMatrixMode(GL_MODELVIEW);
    } else {
        posicionaCamera();
        atualizaCeuELuz();                  /* luz e cores, depois do gluLookAt */
        desenhaDomo();                      /* primeiro, sem profundidade */
        desenhaAmbiente();                  /* luzes dos blocos, depois do gluLookAt */

        /* opacos antes dos semitransparentes: a mistura precisa do que
           está atrás já no buffer, e isso inclui o personagem */
        desenhaOpacos();
        desenhaItens();
        for (int i = 0; i < numInimigos; i++)
            desenhaInimigo(&inimigos[i]);
        desenhaFlechas();
        if (modoCamera == TERCEIRA_PESSOA && recuoDaCamera() > RECUO_SEM_CORPO)
            desenhaJogador();
        s11_draw_opacas();                  /* fragmentos, antes da transparência */
        desenhaAgua();                      /* superfície da água (listas) */
        desenhaTransparentes();             /* vidro, partículas e fogueira */
        desenhaContorno();                  /* depois da cena, por cima */
        posProcessamento();                 /* efeitos sobre a imagem da cena */
        desenhaMao();                       /* por cima da cena, sem distorção */
    }

    /* interface 2D (semana 10): mira, barra e menus, por cima de tudo */
    iniciaInterface();
    desenhaInterface();
    terminaInterface();

    glutSwapBuffers();

    /* conta os quadros e, a cada 1000 ms, guarda o total para o título */
    quadros++;
    int agora = glutGet(GLUT_ELAPSED_TIME);
    if (agora - inicioContagem >= 1000) {
        fps = quadros;
        fpsExibido = quadros;               /* para o texto da interface */
        quadros = 0;
        inicioContagem = agora;
        tituloSujo = 1;
    }
    if (tituloSujo) {
        atualizaTitulo(fps);
        tituloSujo = 0;
    }
}

/* ------------------------------------------------------------------ */
/* Programa principal                                                 */
/* Cria a janela, registra as funções que a GLUT vai chamar em cada   */
/* situação (callbacks), liga os testes do OpenGL, constrói o mundo e */
/* entra no laço principal, de onde não sai mais.                     */
/* ------------------------------------------------------------------ */

int main(int argc, char **argv)
{
    /* janela com buffer duplo (GLUT_DOUBLE), cores RGB e buffer de
       profundidade (GLUT_DEPTH) */
    glutInit(&argc, argv);      /* tira de argv as opções da GLUT */

    /* semana 12: a semente do mundo é o primeiro argumento. Mesma
       semente, mesmo mundo; outra semente, outro mundo. */
    if (argc > 1) semente = (unsigned int)strtoul(argv[1], NULL, 10);
    printf("Semente: %u\n", semente);

    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(larguraJanela, alturaJanela);
    glutCreateWindow("Minecraft");

#ifdef _WIN32
    /* Maximiza a janela mantendo a moldura e a barra de título, e usa
       o ícone embutido no executável nos dois tamanhos da janela. */
    {
        /* a janela do contexto OpenGL, e não a da frente, que pode ser a de
           outro programa */
        HWND janela = janelaDoJogo = WindowFromDC(wglGetCurrentDC());
        HINSTANCE modulo = GetModuleHandle(NULL);
        HICON iconeGrande = (HICON)LoadImage(
            modulo, MAKEINTRESOURCE(IDI_MINECRAFT), IMAGE_ICON,
            32, 32, LR_DEFAULTSIZE);
        HICON iconePequeno = (HICON)LoadImage(
            modulo, MAKEINTRESOURCE(IDI_MINECRAFT), IMAGE_ICON,
            16, 16, LR_DEFAULTSIZE);

        if (janela != NULL) {
            if (iconeGrande != NULL)
                SendMessage(janela, WM_SETICON, ICON_BIG, (LPARAM)iconeGrande);
            if (iconePequeno != NULL)
                SendMessage(janela, WM_SETICON, ICON_SMALL, (LPARAM)iconePequeno);
            ShowWindow(janela, SW_MAXIMIZE);
        }
    }
#endif

#ifndef __APPLE__
    /* a GLEW só pode ser iniciada depois que a janela existe */
    GLenum err = glewInit();
    if (err != GLEW_OK) {
        printf("Erro GLEW: %s\n", glewGetErrorString(err));
        return 1;
    }
#endif

    printf("OpenGL %s | %s\n", glGetString(GL_VERSION), glGetString(GL_RENDERER));

    carregaAtlas();                         /* lê o atlas e liga a textura */
    texSol = carregaAstro("sol.ppm");
    texLua = carregaAstro("lua.ppm");
    inicializaTexturas();                   /* texturas procedurais em memória */
    inicializaIluminacao();                 /* pipeline fixo do OpenGL 1.0 */
    inicializaShaders();                    /* água e fogo animados em GLSL */
    carregaTexturasUI();                    /* lê os elementos gráficos do menu */

    /* as teclas são lidas por estado: a repetição automática do sistema
       operacional não acrescenta nada e é desligada */
    glutIgnoreKeyRepeat(1);

    /* callbacks: a GLUT chama cada função quando o evento acontece */
    glutReshapeFunc(redimensiona);          /* janela abriu ou mudou de tamanho */
    glutDisplayFunc(desenha);               /* hora de desenhar */
    glutKeyboardFunc(teclado);              /* tecla comum pressionada */
    glutKeyboardUpFunc(tecladoSolto);       /* tecla comum solta */
    glutSpecialFunc(especial);              /* tecla especial pressionada */
    glutSpecialUpFunc(especialSolto);       /* tecla especial solta */
    glutPassiveMotionFunc(movimentoMouse);  /* mouse movido sem botão */
    glutMotionFunc(movimentoMouse);         /* mouse movido com botão */
#ifndef __APPLE__
    glutMouseWheelFunc(rodaMouse);          /* roda do mouse (freeglut) */
#endif
    glutMouseFunc(cliqueMouse);             /* clique: captura o cursor */
    glutEntryFunc(entradaJanela);           /* cursor entrou na janela */

    glutIdleFunc(atualiza);                 /* nada acontecendo: atualiza */

    glEnable(GL_DEPTH_TEST);                /* o mais próximo cobre o mais distante,
                                               não importa a ordem de desenho */
    glEnable(GL_CULL_FACE);                 /* não desenha faces de costas */
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    glEnable(GL_COLOR_MATERIAL);
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    glEnable(GL_NORMALIZE);

    GLfloat corNeblina[4] = { 0.53f, 0.81f, 0.92f, 1.0f };  /* azul do horizonte de dia */

    glEnable(GL_FOG);
    glFogi(GL_FOG_MODE, GL_LINEAR);
    /* semana 12: a neblina esconde a borda dos pedaços ainda não
       gerados; ela fica completa a RAIO_PEDACOS pedaços do personagem,
       a menor distância até a borda do mundo gerado */
    glFogf(GL_FOG_START, 12.0f);
    glFogf(GL_FOG_END, RAIO_PEDACOS > 0 ? RAIO_PEDACOS * (float)LADO_PEDACO : 16.0f);
    glFogfv(GL_FOG_COLOR, corNeblina);

    glClearColor(0.53f, 0.81f, 0.92f, 1.0f);   /* cor de fundo: azul do céu */

    srand((unsigned)time(NULL));            /* onde os inimigos surgem */
    iniciaMundo();                          /* gera os pedaços em volta do início */
    liberaCursor();                         /* menu inicial: cursor visivel */

    ultimoTempo = glutGet(GLUT_ELAPSED_TIME);
    inicioContagem = ultimoTempo;

    s11_init();                             /* áudio e partículas (semana 11) */
    atexit(s11_shutdown);                   /* fecha o áudio ao sair com Q */
    glutMainLoop();                         /* laço principal: só sai com Q no menu */
    return 0;
}