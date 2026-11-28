# Contrato de parâmetros e preparação beta

IDs e valores atuais são os usados pelo estado serializado versão 1. Alterações futuras exigem migração explícita de sessão.

| ID | Nome | Tipo | Faixa ou opções | Padrão |
| --- | --- | --- | --- | --- |
| `frequencyHz` | Frequency | Float | 35.000000, 180.000000 | 80.000000 |
| `amount` | Amount | Float | 0.000000, 1.000000 | 0.000000 |
| `harmonicBalance` | Harmonic balance | Float | 0.000000, 1.000000 | 0.500000 |
| `mix` | Mix | Float | 0.000000, 1.000000 | 1.000000 |
| `outputDb` | Output | Float | -18.000000, 12.000000 | 0.000000 |
| `monoBass` | Mono bass | Bool | false, true | false |
| `bypass` | Bypass | Bool | false, true | false |

Presets de fábrica: Default, Subtle, Small Speakers. Cada preset parte dos padrões e altera os controles indicados no código. O índice escolhido é salvo no estado; o host recebe as mudanças de parâmetro.

| Preset | Valores alterados em relação ao padrão |
| --- | --- |
| Subtle | `frequencyHz` = 70.000000, `amount` = 0.250000, `mix` = 0.650000 |
| Small Speakers | `frequencyHz` = 95.000000, `amount` = 0.650000, `harmonicBalance` = 0.700000 |

Latência declarada: **0 samples**.

Varredura DSP em Release: 44,1/48/96 kHz, blocos 64/256/1024, mono/estéreo e sinais com silêncio, impulso, DC, seno, ruído, extremos, NaN/Inf e parâmetros finitos fora da faixa. Maior uso medido: **0.25% de um núcleo** nesta VM. A medida cobre apenas o motor DSP, sem custo de host, e deve ser repetida no equipamento de release.

Pico RSS do processo de varredura nesta VM: **4.4 MiB** (inclui runtime e processo).

Resultados completos: [validação de 28/11/2026](validation/2026-11-28/VALIDATION_RESULTS.md).
