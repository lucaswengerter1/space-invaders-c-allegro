#  Space Invaders em C (Allegro 5)

Jogo no estilo **Space Invaders** escrito em **C** com a biblioteca **Allegro 5**. Projeto final da disciplina de **PDS** (DCC-UFMG).

<!-- Adicione aqui um print ou GIF do jogo:
![Space Invaders](Docs/jogo.png)
-->

##  Como jogar

| Tecla | Ação |
|---|---|
| `A` | Move a nave para a esquerda |
| `D` | Move a nave para a direita |
| `Espaço` | Atira |

**Regras:**

- Só pode haver **um tiro na tela por vez**. Você só atira de novo depois que o último atingir um alienígena ou sair da tela.
- Cada alienígena destruído vale **10 pontos**.
- Os 20 alienígenas (4 fileiras de 5) andam na horizontal e **descem uma linha** sempre que algum deles encosta na borda da tela, invertendo a direção.
- **Você perde** se um alienígena chegar ao chão ou encostar na nave.
- **Você vence** se destruir todos os alienígenas.
- Sua melhor pontuação é salva em `recorde.txt` e exibida ao final da partida.

##  Funcionalidades

- Nave controlada pelo teclado, com limite nas bordas da tela.
- Tiro com mecânica de um disparo por vez.
- Alienígenas gerados em grade, cada um com uma **cor aleatória**.
- Detecção de colisão entre tiro e alienígena, alienígena e chão, e alienígena e nave.
- Pontuação em tempo real na tela.
- **Recorde persistente** salvo em arquivo.
- Tela final com resultado ("Voce venceu!" ou "Game over"), pontos, recorde e aviso de novo recorde.

##  Estrutura do projeto

```
.
├── main.c           # Código-fonte do jogo (renomeie conforme o seu arquivo)
├── arial.ttf        # Fonte usada na interface (veja a observação abaixo)
├── recorde.txt      # Gerado automaticamente ao fazer um recorde
└── README.md
```

## 🛠️

- **C**
- **Allegro 5**: janela, timer, teclado, eventos, primitivas gráficas e fontes TrueType (módulos `allegro`, `allegro_font`, `allegro_ttf`, `allegro_primitives` e `allegro_image`)
- **MSYS2 / gcc** para compilar no Windows

##  Como compilar e rodar (Windows com MSYS2)

1. Instale o [MSYS2](https://www.msys2.org/) e abra o terminal **MSYS2 MinGW64**.
2. Instale o compilador, o Allegro e o `pkg-config`:
   ```bash
   pacman -S mingw-w64-x86_64-gcc mingw-w64-x86_64-allegro mingw-w64-x86_64-pkgconf
   ```
3. Dentro da pasta do projeto, compile:
   ```bash
   gcc main.c -o space_invaders.exe $(pkg-config --cflags --libs allegro-5 allegro_font-5 allegro_ttf-5 allegro_primitives-5 allegro_image-5)
   ```
4. Garanta que o arquivo de fonte `arial.ttf` esteja **na mesma pasta** de onde você vai executar o jogo.
5. Execute:
   ```bash
   ./space_invaders.exe
   ```

> **Sobre a fonte:** o jogo carrega `arial.ttf` da pasta atual. Como a Arial é uma fonte proprietária, ela não está incluída neste repositório. No Windows, copie-a de `C:\Windows\Fonts`, ou troque o nome no `al_load_font` por qualquer outra fonte TrueType (por exemplo, uma de licença livre como a DejaVu Sans).

##  Como o código está organizado

- **Structs:** `Nave`, `Tiro` e `Alien` guardam posição, velocidade e estado de cada elemento (os alienígenas ficam em um vetor).
- **Funções por responsabilidade:** `init*` (inicialização), `update*` (movimento), `draw*` (desenho) e `colisao_*` (detecção de colisão).
- **Recorde:** `le_recorde()` e `salva_recorde()` usam arquivo de texto (`fopen`, `fscanf`, `fprintf`).
- **Laço principal:** baseado em **eventos** do Allegro (timer a 100 FPS, teclado e fechamento da janela). A cada evento de timer o jogo atualiza posições, verifica colisões e redesenha a tela.
- **Colisão:** feita por sobreposição de retângulos entre os objetos.

##  Conceitos praticados

- Structs e vetores de structs em C.
- Passagem de parâmetros por valor e por ponteiro.
- Laço de jogo orientado a eventos com timer.
- Colisão entre retângulos.
- Leitura e escrita de arquivos.
- Compilação com bibliotecas externas (Allegro) usando `pkg-config`.

##  Possíveis melhorias

- Alienígenas que atiram de volta.
- Várias fases com dificuldade crescente (velocidade, mais fileiras).
- Sprites e sons no lugar das formas geométricas.
- Menu inicial e opção de reiniciar sem fechar o jogo.
- Separar o código em vários arquivos (`.c` e `.h`).

## 📜 Créditos

Projeto desenvolvido na disciplina de PDS 1 (DCC-UFMG), Com auxilio do codigo base do Professor Pedro Olmo disponibilizado em suas aulas.
