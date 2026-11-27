# I trust you with my future! 2.1 (3DS homebrew)

*(antes: Cartomancia Pratesi)*

Tarot de música experimental para Nintendo 3DS. Duas mesas de feltro vermelho, estética pixelada (estilo Balatro). Interface em português, inglês e espanhol.

## Novidades da 2.1

- **Volume mais alto.** Novo ajuste no menu SELECT: Normal (igual à 2.0), Alto (+6 dB, padrão) e Máximo (+10 dB). Um limitador suave segura os picos. Como o idioma, volta ao padrão quando o app fecha.
- **Botão "?"** no canto da tela de baixo (abertura e mesa) mostra os controles em PT / EN / ES. Pelos botões: D-Pad ↑ e A.

## Novidades da 2.0

**Som**
- **Harsh noise virou drone.** Varreduras do filtro bem menores e mais lentas, ritmo sem acelerar/desacelerar, afinação quase fixa e saltos aleatórios discretos. O gate não corta mais o som por inteiro (Espadas continua em rajadas, mas com um leito de ruído por baixo). O ambient não mudou.

**Tela de cima**
- Sem tremor nas cartas harsh, sem barras de glitch, sem estilhaços e sem a onda de áudio no fundo.
- Aura menor, acompanhando a inclinação da carta; o texto não encosta mais nela.
- Abertura com título e cartas menores, tudo dentro da tela.

**Tela de baixo e menu de cartas**
- Decks e rótulos mais para cima, com margem embaixo.
- Cartas paradas ficam retas e em tamanho 1:1, sem linhas de pixel comidas.
- Menu em páginas de 2 linhas inteiras, com cabeçalho fixo e barra de rolagem.
- D-Pad/analógico ←/→ continua na linha seguinte ou anterior (inclusive entre Maiores e Menores).
- B (ou Y) volta para a mesa; A na carta que está tocando para o som. Arrastar o stylus rola a lista.

**Idiomas**
- Português, inglês e espanhol, com acentos. Botão na abertura; **SELECT** abre o seletor a qualquer momento, sem parar a música. A escolha vale até fechar o app (volta ao português na próxima vez).

**Imagens e correções**
- O gerador de cartas não faz mais um corte fixo nas bordas (que comia o nome de algumas cartas): agora ele tira só a margem lisa de cada scan. Cartas passaram de 64x108 para 64x104. *Os naipes de 2 a 10 do baralho original não têm nome no rodapé, só o número no topo.*
- Analógico também funciona na mesa.
- Escolher uma carta no menu e trocar/parar logo em seguida não deixa mais a imagem diferente do som.
- Filtro do harsh limitado à faixa estável.
- `make` volta a recompilar quando a pasta `build/` já existe.

## Como funciona

- **Embaixo:** dois decks nos cantos. Esquerda = Arcanos Maiores, direita = Menores. Tocar num deck abre ele, distribui 3 cartas (animação estilo Spider) e ele volta pro cantinho. Tocar de novo no deck recolhe as 3 cartas e distribui 3 novas.
- **Tocar numa carta:** ela vai pra tela de cima em foco e a música é gerada em tempo real. Tocar de novo na mesma carta para o som.
- **Maiores (22 cartas) = ambient.** Cada carta tem modo/escala, tônica, brilho, densidade de sinos, desafinação, velocidade dos acordes, reverb e modulação próprios.
- **Menores (56 cartas) = harsh noise drone.** O naipe escolhe a arquitetura, o valor (Ás..Rei) define a intensidade:
  - Paus: screech FM + highpass
  - Copas: ruído com bandpass ressonante
  - Espadas: rajadas gateadas de ruído branco
  - Ouros: ruído marrom + sub quadrado, grave e esmagado
  - todos: camadas graves (sub, rumble, growl FM) + crackle
- **Evolução:** passeios aleatórios lentos mexem em textura, camadas e reverb; de tempos em tempos há uma "cena" (mudança de tom no ambient; dropout curto e leve mudança de afinação no harsh).

> **Cuidado com o volume.** As Menores são harsh noise de verdade. Comece com o volume do 3DS baixo, principalmente com fone.

## Controles

**Mesa**

| | |
|---|---|
| Toque | decks e cartas |
| D-Pad ou analógico ←/→, A | escolhe / toca a carta |
| L / R | distribui Maiores / Menores |
| X | menu com todas as cartas |
| B | para o som |
| Y | reset: recolhe as cartas, para o som, volta ao zero |
| SELECT | idioma e volume |
| Botão ? (ou D-Pad ↑ e A) | ajuda com os controles |
| START | sai |

**Menu de cartas**

| | |
|---|---|
| D-Pad ou analógico | navega (←/→ passa de uma linha para outra) |
| A ou toque | toca a carta; de novo na mesma, para |
| Arrastar o stylus | rola a lista |
| L / R | pula para Maiores / Menores |
| B ou Y | volta para a mesa (o som continua) |
| SELECT | idioma e volume |

O áudio usa o DSP. No console real precisa do `dspfirm.cdc` (use "DSP1" no hbmenu/Luma). No Citra/Azahar funciona direto.

## Build pelo GitHub

1. Suba esta pasta num repositório.
2. A Action `Build 3DSX` roda sozinha em push/PR (ou manualmente em *Actions → Run workflow*).
3. O `.3dsx` fica em *Artifacts → cartomancia-pratesi-3dsx*. Se você der push de uma tag `v*` (ex.: `git tag v2.1 && git push --tags`), ele também vai para a *Release*.

A Action faz: (1) Python baixa as 78 cartas RWS do Wikimedia Commons, pixeliza e monta os atlas; (2) container `devkitpro/devkitarm` converte com `tex3ds` e compila.

### Cartas

Fonte padrão: Rider-Waite-Smith de 1909 (Pamela Colman Smith), domínio público, do Wikimedia Commons. Se alguma carta não for encontrada, a Action emite um `::warning::` e usa um placeholder (`#NN`); veja o log do job *assets*.

Para usar suas próprias imagens, ponha em `cards_src/` arquivos `NN.png` ou `NN.jpg`, onde NN é o id (00..77), que têm prioridade:

| ids | cartas |
|---|---|
| 00–21 | Maiores (Louco .. Mundo) |
| 22–35 | Paus (Ás..Rei) |
| 36–49 | Copas |
| 50–63 | Espadas |
| 64–77 | Ouros |

(Ás, 2..10, Pajem, Cavaleiro, Rainha, Rei.) Qualquer proporção serve; o script tira a margem lisa em volta, reduz para 54x94, quantiza em 20 cores e adiciona a moldura.

## Build local

```bash
# precisa de devkitARM + 3ds-dev (dkp-pacman -S 3ds-dev), python3 e Pillow
make assets   # gera romfs/gfx/*.t3x
make          # gera cartomancia-pratesi.3dsx
```

Para dar mais ou menos movimento ao harsh, mude as constantes `H_*` em `source/synth.c`.
Para uma nova versão, troque o número em `source/version.h` e no título deste README.

## Ouvir no PC sem o 3DS

```bash
gcc -O2 -Isource tools/synth_test.c source/synth.c -lm -o synth_test
./synth_test 13 20 morte.wav     # carta 13 (A Morte), 20 s (use 120+ s pra ouvir a evolução/cenas)
./synth_test 50 10 as_espadas.wav
./synth_test all 8               # testa as 78 cartas (pico, rms, NaN)
```

## Estrutura

```
source/main.c     UI, animações, entrada, efeitos (partículas), menu, seletor de idioma
source/synth.c    síntese (ambient + harsh), parâmetros por carta
source/audio.c    NDSP + thread de áudio
source/font.c     fonte 3x5 desenhada com retângulos (com acentos)
source/lang.c     textos da interface em PT / EN / ES
source/tarot.c    nomes das cartas em PT / EN / ES
source/version.h  número da versão (o Makefile lê daqui)
tools/make_assets.py   download + pixelização + atlas
.github/workflows/build.yml
```

## Ideias para evoluir

Arrastar o stylus sobre a carta em foco para modular (cutoff/ritmo), mais de uma carta tocando junto, gravar a saída em WAV no SD.

Código: faça o que quiser. Imagens: arte original de 1909, domínio público (confira a lei do seu país se for distribuir).
