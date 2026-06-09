# 📊 IDH x Pegada — Arduino & Sustentabilidade

Este projeto faz parte das atividades desenvolvidas pelo grupo Inclu-e Curitiba. Ele consiste em um sistema de análise ecológica simulado no Tinkercad.

---

## 🛠️ Sobre o Circuito: IDH x Pegada

O circuito utiliza um teclado matricial para receber dados de IDH (Índice de Desenvolvimento Humano) e Emissão de Carbono (Pegada Ecológica) de uma região. O sistema processa os dados com base nas metas do Acordo de Paris e exibe o diagnóstico através de LEDs coloridos.

### 📸 Esquema do Circuito
<img src="https://github.com/user-attachments/assets/1e546ba0-0ce2-4d4a-8966-d87c01ad632f" alt="Circuito IDH x Pegada" width="600">
</p>

🔗 **Link do Projeto no Tinkercad:** [Clique aqui para acessar o circuito interativo](https://www.tinkercad.com/things/3aYmOssWu43-idh-x-pegada-inclu-e-curitiba?sharecode=X3QwyzGoPDs82wvfkiCLbO1lF0VNc6WFy_otU2-e__M)

### 📌 Componentes Utilizados
* 1x Arduino Uno
* 1x Teclado Matricial 4x4
* 4x LEDs (Verde, Amarelo, Laranja, Vermelho)
* 4x Resistores (1000 Ω)

### 🚦 Lógica dos LEDs (Resultados)
Ao processar os valores, o Arduino aciona um LED específico:
* 🟢 **LED Verde (SUSTENTÁVEL):** IDH Alto (>= 0.8) e Pegada de Carbono Baixa (<= 2.0t).
* 🔴 **LED Vermelho (CRÍTICO):** IDH Alto e Pegada de Carbono Alta.
* 🟡 **LED Amarelo (EM DESENVOLVIMENTO):** IDH Baixo e Pegada de Carbono Baixa.
* 🟠 **LED Laranja (ALERTA):** IDH Baixo e Pegada de Carbono Alta.

### ⌨️ Mapeamento do Teclado
* `0` a `9`: Entrada de valores numéricos.
* `*` (Asterisco): Separador decimal (ex: `0*75` vira `0.75`).
* `#`: Confirma e envia o valor.
* `C`: Limpa a digitação atual em caso de erro.
