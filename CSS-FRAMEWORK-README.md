# WebServ Bootstrap-like CSS Framework

Este é um framework CSS personalizado inspirado no Bootstrap, criado especificamente para o projeto WebServ. Ele oferece classes utilitárias familiares para facilitar o desenvolvimento e manutenção.

## Estrutura

O framework está organizado da seguinte forma:

- **Reset e Base**: Configurações básicas para normalização
- **Layout**: Sistema de containers e grids
- **Componentes**: Navbars, cards, forms, buttons
- **Utilitários**: Classes para spacing, text, display
- **Responsividade**: Media queries para diferentes telas

## Classes Principais

### Containers
```html
<div class="container">        <!-- Container responsivo máximo 1200px -->
<div class="container-sm">     <!-- Container pequeno para forms -->
<div class="container-form">   <!-- Container específico para formulários -->
```

### Body Classes
```html
<body class="body-gradient">   <!-- Fundo gradiente -->
<body class="body-light">      <!-- Fundo claro -->
```

### Navbar (Navegação)
```html
<header class="navbar">
    <div class="container">
        <div class="navbar-content">
            <a href="#" class="navbar-brand">Logo</a>
            <nav>
                <ul class="navbar-nav">
                    <li><a href="#" class="nav-link">Link</a></li>
                </ul>
            </nav>
        </div>
    </div>
</header>
```

### Botões
```html
<a href="#" class="btn">Botão Padrão</a>
<button class="btn btn-primary">Botão Primário</button>
<button class="btn btn-submit">Botão Submit</button>
<button class="btn btn-block">Botão Largura Total</button>
<button class="btn btn-lg">Botão Grande</button>
```

### Cards
```html
<div class="card">               <!-- Card padrão -->
<div class="card-gradient">      <!-- Card com efeito gradiente -->
<div class="card-stat">          <!-- Card para estatísticas -->
```

### Formulários
```html
<div class="form-group">
    <label class="form-label">Nome:</label>
    <input type="text" class="form-control" placeholder="Digite...">
</div>

<input type="file" class="form-control-file">
```

### Seções
```html
<section class="section">               <!-- Seção padrão -->
<section class="section section-light"> <!-- Seção com fundo claro -->
<section class="section section-white"> <!-- Seção com fundo branco -->
<section class="section section-gradient"> <!-- Seção com gradiente -->
<section class="section section-dark">  <!-- Seção escura -->
```

### Typography
```html
<h1 class="h1">Título Principal</h1>
<h2 class="h2">Título Secundário</h2>
<h3 class="h3">Título Terciário</h3>
<p class="lead">Parágrafo destacado</p>
<p class="text-muted">Texto mais claro</p>
```

### Grid System
```html
<div class="row">
    <div class="col">Coluna</div>
    <div class="col-md-6">50% da largura</div>
    <div class="col-md-4">33% da largura</div>
    <div class="col-md-8">66% da largura</div>
</div>
```

### Display e Flexbox
```html
<div class="d-flex">                    <!-- Display flex -->
<div class="d-flex flex-column">        <!-- Flex direction column -->
<div class="d-flex justify-content-center"> <!-- Centralizar horizontalmente -->
<div class="d-flex align-items-center">     <!-- Centralizar verticalmente -->
```

### Text Utilities
```html
<div class="text-center">Texto centralizado</div>
<div class="text-white">Texto branco</div>
```

### Spacing (Margins e Paddings)
```html
<!-- Margins -->
<div class="mb-1">Margin bottom 0.25rem</div>
<div class="mb-2">Margin bottom 0.5rem</div>
<div class="mb-3">Margin bottom 1rem</div>
<div class="mb-4">Margin bottom 1.5rem</div>
<div class="mb-5">Margin bottom 3rem</div>

<div class="mt-1">Margin top 0.25rem</div>
<div class="mt-2">Margin top 0.5rem</div>
<div class="mt-3">Margin top 1rem</div>
<div class="mt-4">Margin top 1.5rem</div>
<div class="mt-5">Margin top 3rem</div>

<!-- Paddings -->
<div class="p-1">Padding 0.25rem</div>
<div class="p-2">Padding 0.5rem</div>
<div class="p-3">Padding 1rem</div>
<div class="p-4">Padding 1.5rem</div>
<div class="p-5">Padding 3rem</div>
```

### Imagens
```html
<img src="..." class="img-fluid">          <!-- Imagem responsiva -->
<img src="..." class="rounded-circle">     <!-- Imagem circular -->
<img src="..." class="team-photo">         <!-- Foto de equipe -->
```

### Lista
```html
<ul class="list-unstyled">   <!-- Lista sem marcadores -->
    <li>Item 1</li>
    <li>Item 2</li>
</ul>
```

### Badges e Skills
```html
<span class="badge">Skill</span>
<div class="skills-list">
    <span class="badge">HTML</span>
    <span class="badge">CSS</span>
    <span class="badge">JavaScript</span>
</div>
```

### Animações
```html
<div class="fade-in-up">Elemento com animação</div>
```

### Links Especiais
```html
<a href="#" class="nav-link-bordered">Link com borda</a>
<a href="#" class="back-link">Link de volta</a>
```

## Grids Específicos

### Features Grid
```html
<div class="features-grid">
    <div class="card">...</div>
    <div class="card">...</div>
</div>
```

### Team Grid
```html
<div class="team-grid">
    <div class="card-gradient">...</div>
    <div class="card-gradient">...</div>
</div>
```

### Stats Grid
```html
<div class="stats-grid">
    <div class="stat-item">...</div>
    <div class="stat-item">...</div>
</div>
```

## Responsividade

O framework inclui breakpoints para diferentes tamanhos de tela:

- **Desktop**: > 768px
- **Tablet**: ≤ 768px
- **Mobile**: ≤ 576px

As classes de grid (`col-md-*`) se ajustam automaticamente em telas menores.

## Como Usar

1. Inclua o arquivo CSS no seu HTML:
```html
<link rel="stylesheet" href="webserv-bootstrap.css">
```

2. Use as classes conforme necessário:
```html
<div class="container">
    <div class="card">
        <h2 class="h2">Título</h2>
        <p class="text-muted">Descrição</p>
        <button class="btn btn-primary">Ação</button>
    </div>
</div>
```

## Vantagens

- **Familiar**: Classes similares ao Bootstrap facilitam o aprendizado
- **Consistente**: Padrões uniformes em todo o projeto
- **Responsivo**: Funciona bem em todos os dispositivos
- **Modular**: Fácil de estender e customizar
- **Leve**: Inclui apenas o necessário para o projeto

Este framework foi criado especificamente para o projeto WebServ, mas pode ser facilmente adaptado para outros projetos.
