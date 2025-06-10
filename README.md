# WebServ - Servidor HTTP

## Descrição

WebServ é um projeto que consiste na implementação de um servidor HTTP personalizado em C++. Este servidor é capaz de processar requisições HTTP, gerenciar conexões e servir conteúdo web conforme as especificações do protocolo HTTP.

## Funcionalidades

- Processamento de requisições HTTP
- Gerenciamento de múltiplas conexões
- Configuração personalizada de rotas
- Suporte a métodos HTTP padrão (GET, POST, etc.)
- Manipulação de arquivos estáticos
- Suporte a CGI (Common Gateway Interface)

## Requisitos

- Compilador C++ (c++)
- Sistema operacional Linux/Unix

## Compilação

Para compilar o projeto, utilize o comando:

```bash
make
```

Este comando irá gerar o executável `webserv`.

## Execução

Para executar o servidor, utilize o comando:

```bash
./webserv
```

Ou, alternativamente, use o comando do Makefile:

```bash
make run
```

## Estrutura do Projeto

- `src/` - Código fonte do servidor
- `includes/` - Arquivos de cabeçalho
- `resources/` - Documentação e recursos do projeto
- `tests/` - Testes automatizados

## Autores

- António Sebastião Pedro
- Gilson Bravo Chipombo
- Domingos Germano

## Licença

Este projeto é parte do currículo da 42 School.
