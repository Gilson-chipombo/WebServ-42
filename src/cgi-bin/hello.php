#!/usr/bin/php-cgi
<?php

header("Content-Type: text/html; charset=UTF-8");
echo "\r\n";
echo "<html><body>";
echo "<h1>Página dinâmica gerada por um CGI!</h1>";
echo "</body>";
echo "<p>Os dados que foram enviados são:</p>";
echo "<h3>Nome: " . $_GET['name'] . "</h3>";
echo "<h3>Idade: " . $_GET['age'] . "</h3>";
echo "\r\n";


?>
