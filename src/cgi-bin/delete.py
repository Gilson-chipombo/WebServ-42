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
	print("HTTP/1.1 301 Moved Permanently")
	print("Location: /cgi-bin/list_files.py")
	print("Connection: keep-alive")
	print("Keep-Alive: timeout=60, max=100")
	print("Host: webserv.com\n")

def notFoundResponse():
	print("HTTP/1.1 404 Not Found")
	print("Connection: keep-alive")
	print("Content-Type: text/html")
	print("Keep-Alive: timeout=60, max=100")
	print("Host: webserv.com\n")
	print(f"""
<html lang="pt-PT">
	<head>
		<title>File Not Found</title>
	</head>
	<body>
		<h1>{message}</h1>
	</body>
</html>""")

def badRequestResponse():
	print("HTTP/1.1 400 Bad Request")
	print("Connection: keep-alive")
	print("Content-Type: text/html")
	print("Keep-Alive: timeout=60, max=100")
	print("Host: webserv.com\n")
	print(f"""
<html lang="pt-PT">
	<head>
		<title>Bad Request</title>
	</head>
	<body>
		<h1>{message}</h1>
	</body>
</html>""")


if statusCode == 200:
	redirectResponse()
elif statusCode == 400:
	badRequestResponse()
else:
	notFoundResponse()