#!/usr/bin/php-cgi
<?php
$sessions_dir = __DIR__ . "/sessions";
if (!file_exists($sessions_dir)) {
	mkdir($sessions_dir, 0755, true);
}
session_save_path(__DIR__ . "/sessions");
session_start();

function redirectToSite() {
    header("Location: site.html", true, 303);
}

if (isset($_POST['action']) && $_POST['action'] === 'logout') {
	session_unset();
    session_destroy();
    redirectToSite();
}

if ($_SERVER['REQUEST_METHOD'] === 'POST' && !empty($_POST['email'])) {
    $email = htmlspecialchars($_POST['email']);
    $_SESSION['email'] = $email;
    $_SESSION['login_time'] = time();
    redirectToSite();
}

$email = htmlspecialchars($_SESSION["email"] ?? '');
$loginTime = $_SESSION["login_time"] ?? time();
$sessionId = session_id();

header("HTTP/1.1 200 OK\r\n");
header("Connection: keep-alive\r\n");
header("Content-Type: text/html; charset=UTF-8\r\n");
header("\r\n");

$bodyContent = "";
if ($email) {
    $formattedTime = date("d/m/Y H:i:s", $loginTime);
    $bodyContent = <<<HTML
	<div class="text-center mb-4">
		<h1 class="form-header-title">Usuário Logado</h1>
		<p class="form-header-subtitle">Bem-vindo!</p>
	</div>
    <div class="user-profile">
        <p><strong>Seu Email:</strong> $email</p>
        <p><strong>Status:</strong> <span style="color: green;">Logado</span></p>
        <p><strong>Logado desde:</strong> $formattedTime</p>
        <p><strong>ID da Sessão:</strong> $sessionId</p>
        <form method="POST" action="login.php">
            <input type="hidden" name="action" value="logout">
            <button type="submit" class="btn btn-danger btn-block">Logout</button>
        </form>
    </div>
HTML;
} else {
    $bodyContent = <<<HTML
	<div class="text-center mb-4">
		<h1 class="form-header-title">Login</h1>
		<p class="form-header-subtitle">Acesse sua conta</p>
	</div>
    <form id="loginForm" method="POST" action="login.php">
        <div class="form-group">
            <label for="email" class="form-label">E-mail</label>
            <input
                type="email"
                id="email"
                name="email"
                class="form-control"
                placeholder="Digite seu e-mail"
                required
            >
        </div>
        <button type="submit" class="btn btn-primary btn-block">
            Entrar
        </button>
    </form>
HTML;
}

echo <<<HTML
<!DOCTYPE html>
<html lang="pt-BR">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Login - WebServ</title>
    <link rel="stylesheet" href="/webserv-bootstrap.css">
</head>
<body class="body-gradient">
    <header class="navbar">
        <div class="container">
            <div class="navbar-content">
                <a href="site.html" class="navbar-brand">WebServ</a>
                <nav>
                    <ul class="navbar-nav">
                        <li><a href="site.html" class="nav-link">Início</a></li>
                        <li><a href="formulario.html" class="nav-link">Formulário</a></li>
                        <li><a href="upload.html" class="nav-link">Upload</a></li>
                        <li><a href="/cgi-bin/list_files.py" class="nav-link">Arquivos</a></li>
                        <li><a href="/pegar-dados" class="nav-link">Meus Dados</a></li>
                        <li><a href="login.php" class="nav-link">Login</a></li>
                    </ul>
                </nav>
            </div>
        </div> 
    </header>

    <main class="main-content">
        <div class="container">
            <div class="container-form fade-in-up">

                $bodyContent

                <a href="site.html" class="back-link">Voltar para página inicial</a>
            </div>
        </div>
    </main>

    <script>
        const inputs = document.querySelectorAll(".form-control");
        inputs.forEach(input => {
            input.addEventListener("focus", function() {
                this.parentElement.style.transform = "translateY(-2px)";
            });
            input.addEventListener("blur", function() {
                this.parentElement.style.transform = "translateY(0)";
            });
        });

        document.getElementById("loginForm")?.addEventListener("submit", function(e) {
            const email = document.getElementById("email").value;

            if (!email) {
                e.preventDefault();
                alert("Por favor, preencha o e-mail.");
            }
        });
    </script>
</body>
</html>
HTML;
