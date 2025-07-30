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

print("HTTP/1.1 301 Moved Permanently")
print("Location: /cgi-bin/list_files.py")
print("Content-Length: 0")
print("Connection: keep-alive")
print("Keep-Alive: timeout=60, max=100")
print("Host: webserv.com")