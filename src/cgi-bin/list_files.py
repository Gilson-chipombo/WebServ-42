#!usr/bin/python3
import os, cgi
import cgitb; cgitb.enable()
from jinja2 import Template

uploadPath = os.environ.get("UPLOAD_PATH")
files = os.listdir(uploadPath)

template_str = """
<html lang="pt-PT">
	<head>
		<meta charset="UTF-8">
		<title>Arquivos de upload</title>
		<link rel="stylesheet" href="{{ host }}/webserv-bootstrap.css">
	</head>
	<body class="body-gradient">
		<header class="navbar">
			<div class="container">
				<div class="navbar-content">
	                <a href="{{ host }}/site.html" class="navbar-brand">WebServ</a>
	                <nav>
	                    <ul class="navbar-nav">
	                        <li><a href="{{ host }}/site.html" class="nav-link">Início</a></li>
	                        <li><a href="{{ host }}/formulario.html" class="nav-link">Formulário</a></li>
	                        <li><a href="{{ host }}/upload.html" class="nav-link">Upload</a></li>
	                        <li><a href="/cgi-bin/list_files.py" class="nav-link">Arquivos</a></li>
	                        <li><a href="/pegar-dados" class="nav-link">Meus Dados</a></li>
	                    </ul>
	                </nav>
	            </div>
            </div>
		</header>
		<main class="main-content">
			<div class="container">
				<div class="container-form fade-in-up">
					<div class="text-center mb-4">
						<h1 class="form-header-title">Arquivos no servidor</h1>
						<p class="form-header-subtitle">Lista dos arquivos que foram feito uploads</p>
					</div>
					<form method="POST" action="/cgi-bin/delete.py" id="userForm">
						<div class="form-group">
							<label for="file" class="form-label">Nome do arquivo</label>
							<select id="file" name="file" required class="form-control">
								<option value="">Selecione um arquivo</option>
								{% for file in files %}
									<option value="{{ file }}">{{ file }}</option>
								{% endfor %}
							</select>
							<button type="submit" class="btn btn-primary mt-3">Eliminar</button>
						</div>
					</form>
					<a href="{{ host }}/site.html" class="back-link">Voltar para página inicial</a>
				</div>
			</div>
    	</main>
	</body>
</html>
"""

template = Template(template_str)
html = template.render(
	files=files,
	host="http://" + os.environ.get("HTTP_HOST")
)

print("Content-Type: text/html\r")
print("Content-Length: " + str(len(html.encode('utf-8'))) + "\r")
print("\r")
print(html, end="")
