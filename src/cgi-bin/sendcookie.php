#!/usr/bin/php-cgi
<?php
header("Content-Type: text/html; charset=UTF-8");

if ($_SERVER["REQUEST_METHOD"] == "POST") {
	parse_str(file_get_contents("php://input"), $_POST);
	$name = htmlspecialchars($_POST["name"] ?? "");
	$age = $_POST["age"];
}
else if ($_SERVER["REQUEST_METHOD"] == "GET") {
	$name = $_GET["name"] ?? "";
	$age = $_GET["age"] ?? -1;
}

setcookie("name", $name, time() + 300, "/");
setcookie("age", $age, time() + 300, "/");

echo "<!DOCTYPE html>
<html lang=\"en\">
<head>
	<meta charset=\"UTF-8\">
	<title>CGI PHP</title>
</head>
<body>
	<h1>Dados Recebidos</h1>
	<p><strong>Nome:</strong> {$name}</p>
	<p><strong>Idade:</strong> {$age}</p>
</body>
</html>
";
