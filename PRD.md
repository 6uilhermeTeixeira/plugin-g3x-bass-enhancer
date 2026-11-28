# G3X Bass Enhancer — Product Requirements Document

| Campo | Definição |
| --- | --- |
| Versão | 0.1.0 |
| Status | Protótipo funcional; validação e preparação para beta em andamento |
| Target | C++20, JUCE com versão fixada, CMake |
| Entrega inicial | VST3 64-bit Windows; Standalone e Linux para desenvolvimento |

## 1. Visão e posição na coleção

Reforço perceptivo de graves por harmônicos controlados, preservando headroom.

**Usuários:** Mixadores de baixo, bumbo, voz grave e reprodução em caixas pequenas.

**Complemento ao catálogo atual:** O Equalizer altera o grave existente; este efeito adiciona informação harmônica relacionada a ele.

A referência funcional é [Renaissance Bass](https://www.waves.com/plugins/renaissance-bass). Seu algoritmo, valores,
interface e resultado sonoro não definem o G3X.

## 2. Objetivos

- Entregar a função central com fluxo rápido e resultado controlável.
- Preservar sessões com IDs estáveis, automação e estado versionado.
- Suportar mono e estéreo com comportamento documentado.
- Garantir bypass sem clique, saída finita, latência correta e tempo real.
- Avaliar qualidade por medidas e escuta nivelada, além de validadores.

## 3. Controles públicos da versão 0.1

Os IDs, faixas e padrões da versão 0.1 estão fixados no [contrato de parâmetros](docs/PARAMETER_CONTRACT.md). Alterações futuras exigem migração explícita do estado.

- Frequência de detecção de 35 a 180 Hz, Amount de 0 a 100% e Harmonic Balance.
- Mix, output de -18 a +12 dB, Mono Bass opcional e bypass.

Cada controle terá valor legível, unidade quando aplicável, padrão definido,
automação suavizada e restauração exata de estado.

## 4. Processamento proposto

- Extrair região grave e gerar harmônicos originais de 2ª/3ª ordem com filtragem posterior.
- Alinhar fase com o sinal direto; aplicar Mono Bass só à região grave.
- Proteger headroom, DC, aliasing e saída finita.

O callback de áudio não poderá alocar memória, acessar disco/rede, usar mutex,
registrar logs ou chamar UI. Meta inicial: 44,1–192 kHz, buffers de 16–2048
amostras, com testes também para bloco vazio e tamanho variável. Mudança de
topologia ou latência deve ser informada corretamente ao host.

## 5. Interface

Frequência, intensidade e equilíbrio harmônico em destaque, com headroom visível.

A janela será redimensionável, HiDPI, navegável por teclado, com foco visível e
nomes acessíveis. A arte e composição serão G3X originais.

## 6. Testes e aceitação

- Medir harmônicos de tons graves e aliasing em vários sample rates.
- Null test em Amount 0 e alinhamento de fase no dry/wet.
- Escuta nivelada em fones, monitores e alto-falante pequeno.

- Testes DSP em silêncio, impulso, DC, ruído, extremos e parâmetros inválidos,
  em mono e estéreo; nunca produzir NaN ou Inf.
- Builds Linux Debug/Release e Windows Release via MSVC.
- CTest, pluginval strictness 5 e Steinberg VST3 Validator aprovados.
- FL Studio Windows: 44,1/48/96 kHz, buffers 64/256/1024, automação, bypass,
  presets, salvar/reabrir, mono/estéreo e CPU.
- Escuta nivelada documentada com pelo menos três fontes adequadas.

## 7. Limites e riscos

**Fora do primeiro release:** Subharmonic synth, curva exata da Waves e dinâmica multibanda.

**Riscos do protótipo:** Excesso de harmônicos, aliasing, perda de headroom e cancelamento de fase.

## 8. Marcos e decisões pendentes

1. M0: confirmar PRD, nome, arquitetura, faixas, CPU/latência e métricas.
2. M1: DSP independente de JUCE, sinais de teste e parâmetros estáveis.
3. M2: VST3/Standalone, estado, automação, tempo real e presets originais.
4. M3: UI G3X, medidores, HiDPI e acessibilidade.
5. M4: CI MSVC, artefato Windows e validação no FL Studio.
6. M5: regressão, pluginval, Steinberg, escuta, desempenho e pacote beta.

## 9. Fontes

- [Página oficial do produto de referência](https://www.waves.com/plugins/renaissance-bass)
- [Imagem oficial usada para pesquisa](https://media.wavescdn.com/images/products/plugins/600/renaissance-bass.png)
- [Registro de origem e SHA-256](docs/references/README.md)

Consultadas em 28 de novembro de 2026.

## Critérios locais de preparação beta (28/11/2026)

- Três programas: Default e dois presets G3X documentados no [contrato de parâmetros](docs/PARAMETER_CONTRACT.md).
- Latência declarada: 0 samples. O alinhamento deve continuar correto em todos os modos.
- Meta provisória de motor DSP nesta VM: até 5% de um núcleo na varredura Release de 44,1/48/96 kHz, 64/256/1024 amostras e mono/estéreo. Pior caso medido: 0.25%.
- Gates de formato: CTest Debug/Release, pluginval strictness 5, Steinberg Validator e CI Windows Release.
- Validação em FL Studio, escuta e revisão manual da interface permanecem necessárias para distribuição beta.
