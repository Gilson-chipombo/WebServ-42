#!usr/bin/python3
import os
from jinja2 import Template

files = []
try:
	uploadPath = os.environ.get("UPLOAD_PATH")
	files = os.listdir(uploadPath)
except OSError as e:
	message = "Erro opening directory"

template_str = """
<html lang="pt-PT">
	<head>
		<title>Arquivos de upload</title>
	</head>
	<body>
		<h1>Todos os arquivos</h1>
		<form method="GET" action="/cgi-bin/list_files.py">
			<select name="file">
				<option value="">Selecione um arquivo</option>
				{% for file in files %}
					<option value="{{ file }}">{{ file }}</option>
				{% endfor %}
			</select>
		</form>
	</body>
</html>
"""

template = Template(template_str)
html = template.render(
	files=files,
)

print("Content-Type: text/html\n")
print(html)
