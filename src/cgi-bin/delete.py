#!/usr/bin/python3
import os, cgi
import cgitb; cgitb.enable()
from jinja2 import Template

form = cgi.FieldStorage()

if form.getvalue("file"):
	file = str(form.getvalue("file"))
	uploadPath = os.environ.get("UPLOAD_PATH")
	os.remove(uploadPath + file)
	message = "File removed successfully"
else:
	message = "Error geting the file input"	

template_str = """
<html lang="pt-PT">
	<head>
		<title>Teste</title>
	</head>
	<body>
		<h1>Feedback</h1>
		<p style="text-color: green;">{{ message }}</p>
	</body>
</html>
"""

template = Template(template_str)
html = template.render(
	message=message
)

print("Content-Type: text/html")
print(html)