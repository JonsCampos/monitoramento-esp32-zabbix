# Monitoramento de temperatura e umidade com ESP32 e Zabbix

Projeto de extensão da disciplina **Aplicações de Cloud, IoT e Indústria 4.0 em Python** (Universidade Estácio de Sá, 2025), voltado ao monitoramento de salas de servidores. O código do ESP32 é escrito em C++ (Arduino).

## Funcionamento

O ESP32 lê o sensor DHT22, atualiza o LCD a cada 1 segundo e envia os dados ao Zabbix a cada 5 segundos, por TCP, usando o protocolo do Zabbix Sender. Os intervalos são aproximados.

## Componentes

- ESP-WROOM-32
- Sensor DHT22
- LCD 16x2 com módulo I2C (endereço `0x27`)
- Protoboard, resistor de 10 kΩ, jumpers e cabo micro USB

O pino de dados do DHT22 está ligado ao GPIO 4.

## Configuração do Zabbix

### 1. Host

Crie um host com o nome `esp32`, em um grupo de hosts (por exemplo, `Applications`).

![Configuração do host](imagens/host.png)

### 2. Itens

| Nome | Tipo | Chave | Tipo de informação | Unidade |
|---|---|---|---|---|
| Temperatura | Zabbix trapper | `temperatura` | Numeric (float) | °C |
| Umidade | Zabbix trapper | `umidade` | Numeric (float) | % |

Em **Allowed hosts**, recomenda-se informar o IP do ESP32. Nas capturas, o campo está vazio.

![Item de temperatura](imagens/temp.png)

![Item de umidade](imagens/umi.png)

## Como executar

1. Na Arduino IDE, instale o suporte à placa ESP32 e bibliotecas compatíveis com `DHT.h` e `LiquidCrystal_I2C.h`.
2. Abra `esp32/esp32.ino`.
3. Preencha localmente `NOME_DA_REDE`, `SENHA_DA_REDE` e `IP_DO_SERVIDOR_ZABBIX`. **Não envie esses dados ao GitHub.**
4. Envie o código para a placa e abra o Monitor Serial em 115200.
5. No Zabbix, confira os valores em **Latest data**.

## Alertas e limitação

Os alertas não são gerados pelo código do ESP32. Eles dependem de *triggers* configuradas no Zabbix.

Se a leitura do sensor falhar, o código continua enviando o último valor válido, ou `0.0` se ainda não houve leitura válida.

## Documentação

[Relatório do projeto](docs/relatorio-monitoramento.pdf): versão pública, sem a carta de apresentação, as matrículas, o link do formulário de avaliação e os anexos.

## Equipe

- Gabriel Felipe Venâncio de Oliveira: pesquisa, compras, vídeo e documentação
- Gabriel Siqueira França: parte interessada, montagem e alertas no Zabbix
- Jonas Oliveira Silva Campos: código do sensor e LCD, integração com o Zabbix, montagem e testes
- Nicolas da Cunha Pinto Rabelo: código, integração com o Zabbix e análise dos dados
- Riguel Nascimento Marins da Costa: documentação, coordenação e vídeo
