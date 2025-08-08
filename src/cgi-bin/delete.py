#!/usr/bin/python3
import os, cgi
import cgitb; cgitb.enable()
from jinja2 import Template

form = cgi.FieldStorage()

if form.getvalue("file"):
	file = str(form.getvalue("file"))
	uploadPath = os.environ.get("UPLOAD_PATH")
	if os.path.exists(uploadPath + file):
		os.remove(uploadPath + file)
		message = "File removed successfully"
		statusCode = 200
	else:
		message = "File not found"
		statusCode = 404
else:
	statusCode = 400
	message = "Error getting the file"	


def redirectResponse():
	print("HTTP/1.1 301 Moved Permanently\r")
	print("Location: /cgi-bin/list_files.py\r")
	print("Connection: keep-alive\r")
	print("Content-Length: 0\r")
	print("Keep-Alive: timeout=60, max=100\r")
	print("\r")

def notFoundResponse():
	html_content = f"""
<html lang="pt-PT">
	<head>
		<title>File Not Found</title>
	</head>
	<body>
		<h1>{message}</h1>
	</body>
</html>"""
	print("HTTP/1.1 404 Not Found\r")
	print("Connection: keep-alive\r")
	print("Content-Type: text/html\r")
	print("Content-Length: " + str(len(html_content.encode('utf-8'))) + "\r")
	print("Keep-Alive: timeout=60, max=100\r")
	print("\r")
	print(html_content, end="")

def badRequestResponse():
	html_content = f"""
<html lang="pt-PT">
	<head>
		<title>Bad Request</title>
	</head>
	<body>
		<h1>{message}</h1>
	</body>
</html>"""
	print("HTTP/1.1 400 Bad Request\r")
	print("Connection: keep-alive\r")
	print("Content-Type: text/html\r")
	print("Content-Length: " + str(len(html_content.encode('utf-8'))) + "\r")
	print("Keep-Alive: timeout=60, max=100\r")
	print("\r")
	print(html_content, end="")


if statusCode == 200:
	redirectResponse()
elif statusCode == 400:
	badRequestResponse()
else:
	notFoundResponse()