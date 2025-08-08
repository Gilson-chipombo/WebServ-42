#!/usr/bin/python3
import cgi, os
import cgitb; cgitb.enable()

form = cgi.FieldStorage()
fileitem = form['file']

if fileitem.filename:
	fileName = os.path.basename(fileitem.filename)
	if os.environ.get("UPLOAD_AUTHORIZATION") == "1":
		uploadPath = os.environ.get("UPLOAD_PATH")
		open(uploadPath + fileName, 'wb').write(fileitem.file.read())
		message = 'The file "' + fileName + '" was uploaded successfully'
	else:
		message = 'Uploading files from the clients to the server is not authorized'
else:
	message = 'No file was uploaded'

html_content = f"""
<html>
   <body>
      <p>{message}</p>
   </body>
</html>
"""
   
print("Content-Type: text/html\r")
print("Content-Length: " + str(len(html_content.encode('utf-8'))) + "\r")
print("\r")
print(html_content, end="")