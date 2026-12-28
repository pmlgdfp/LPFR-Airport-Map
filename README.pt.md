# LPFR Airport Map

O chão do aeroporto de Faro para o Ground Radar.

[English](README.md) · **Português** · [Descarregar](https://github.com/pmlgdfp/LPFR-Airport-Map/releases/latest) · [Manual em PDF](manual/LPFR-Airport-Map-Manual-PT.pdf)

![Downloads](https://img.shields.io/github/downloads/pmlgdfp/LPFR-Airport-Map/total?label=downloads)

![LPFR Airport Map](images/airport-overview.png)

## Instalar e usar, em resumo

1. Descarrega [`LPFR-Airport-Map-Quick.exe`](https://github.com/pmlgdfp/LPFR-Airport-Map/releases/latest/download/LPFR-Airport-Map-Quick.exe), fecha o EuroScope e dá-lhe dois cliques. Ele instala tudo sozinho.
2. Abre o EuroScope.
3. Abre o ecrã **Ground Radar display** de Faro.

Também há o instalador normal, o `.zip` e os ficheiros soltos: está tudo em [Instalar](#instalar).

## Introdução

### O que é

O **LPFR Airport Map** desenha o aeroporto de Faro no plugin Ground Radar, com a pista, os caminhos e os nomes deles, as linhas de espera, as stands, os breakaway points, as estradas de serviço e a torre.

### Para que serve

- Ver a pista, as stands e os aviões no chão.
- Dar stands com o número certo.
- Dizer ao piloto em que breakaway point acaba o push.

### O que é preciso

- O EuroScope 3.2 (Windows) com o pacote da tua vACC a funcionar.

## Instalar

### O que há para descarregar

Está tudo na página do projeto, nos [Releases](https://github.com/pmlgdfp/LPFR-Airport-Map/releases/latest). Escolhe **um** destes ficheiros:

| Ficheiro | Para que serve |
|---|---|
| [`LPFR-Airport-Map-Quick.exe`](https://github.com/pmlgdfp/LPFR-Airport-Map/releases/latest/download/LPFR-Airport-Map-Quick.exe) | Rápido. Dois cliques e fica pronto: encontra o EuroScope, instala e liga. Com mais dois cliques, tira. |
| [`LPFR-Airport-Map-Setup.exe`](https://github.com/pmlgdfp/LPFR-Airport-Map/releases/latest/download/LPFR-Airport-Map-Setup.exe) | Normal. Instalador em que escolhes a pasta. |
| [`LPFR-Airport-Map.zip`](https://github.com/pmlgdfp/LPFR-Airport-Map/releases/latest/download/LPFR-Airport-Map.zip) | Tudo numa pasta, com este manual e as licenças. |
| [`GRpluginMaps.txt`](https://github.com/pmlgdfp/LPFR-Airport-Map/releases/latest/download/GRpluginMaps.txt) | O desenho do chão. |
| [`GRpluginStands.txt`](https://github.com/pmlgdfp/LPFR-Airport-Map/releases/latest/download/GRpluginStands.txt) | As stands e os tamanhos de avião de cada uma. |
| [`Faro-Ground.exe`](https://github.com/pmlgdfp/LPFR-Airport-Map/releases/latest/download/Faro-Ground.exe) | Põe as cores e as marcas do chão de Faro numa cópia do teu sector. |

### Rápido

1. Fecha o EuroScope.
2. Dá dois cliques em **LPFR-Airport-Map-Quick.exe** e aceita o pedido de permissão do Windows. Se o Windows disser «O Windows protegeu o PC», clica em **Mais informações** e depois em **Executar mesmo assim**: o programa não tem uma assinatura paga.
3. Quando disser **Feito**, abre o EuroScope.

> [!TIP]
> Para tirar, abre outra vez o **LPFR-Airport-Map-Quick.exe** e responde **Sim**. Se a vACC mandar um pacote novo e a ferramenta deixar de aparecer, abre-o também: volta a ligá-la.

### Normal e à mão

1. Fecha o EuroScope.
2. Abre **LPFR-Airport-Map-Setup.exe** e escolhe a pasta do teu pacote LPPC. Ele guarda uma cópia dos ficheiros que lá estão, com `.before` no fim do nome.
3. À mão: guarda tu uma cópia e põe **GRpluginMaps.txt** e **GRpluginStands.txt** em `Plugins\GroundRadar`. Extrai o zip e abre **Faro-Ground.exe**. Por fim, escreve `Maps_URL=.\GRpluginMaps.txt` no princípio de `GRpluginSettingsLocal.txt`, na mesma pasta: sem esta linha, o Ground Radar vai buscar o mapa da vACC à internet.
4. Abre o EuroScope com o ecrã do Ground Radar.

### Tirar

Abre outra vez o **LPFR-Airport-Map-Quick.exe** e responde **Sim**: volta o mapa de antes.

## No radar

### O aeroporto todo

![O aeroporto todo](images/airport-overview-numbered.png)

### A placa e as stands

![A placa e as stands](images/airport-apron-numbered.png)

| N.º | O que é |
|---|---|
| **1** | **Breakaway points**: os círculos com número, de 1 a 18, onde acaba o push. Crescem com o zoom. |
| **2** | Número da stand. |
| **3** | Nome do caminho de circulação. |
| **4** | Caminho fechado por NOTAM, a vermelho. |
| **5** | Ponto de espera intermédio, a laranja. |
| **6** | Estrada de serviço. |

## Passo a passo

### Usar

1. Abre o ecrã **Ground Radar display** de Faro.
2. A roda do rato faz zoom e a roda carregada arrasta o mapa.

> [!NOTE]
> Quando a vACC atualizar o pacote, estes ficheiros podem ser trocados pelos dela. Instala outra vez.

## Se algo correr mal

| Problema | O que fazer |
|---|---|
| O Windows não deixa abrir o ficheiro. | Botão direito no ficheiro > **Propriedades** > visto em **Desbloquear** > **OK**. |

Se nada disto resolver, abre um **Issue** na página do projeto (https://github.com/pmlgdfp/LPFR-Airport-Map/issues).

## Código

Os ficheiros estão em [`Plugins/GroundRadar`](Plugins/GroundRadar). O **Faro-Ground.exe** ([`src/kit.cpp`](src/kit.cpp)) lê o sector mais recente da pasta do EuroScope e grava uma cópia, `LPPC\LPFR_Ground.sct`, com as cores e as marcas de Faro. O sector original não é mexido.

Os instaladores estão em [`installer`](installer) (NSIS). O [`plugon.cpp`](installer/plugon.cpp) é o que liga os plugins nos perfis do EuroScope.

## Licença

GPL-3.0: [LICENSE](LICENSE). O trabalho de outras pessoas está em [THIRD-PARTY-NOTICES.md](THIRD-PARTY-NOTICES.md). Só para simulação de voo.
