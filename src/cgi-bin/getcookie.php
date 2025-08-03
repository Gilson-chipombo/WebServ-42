#!/usr/bin/php-cgi
<?php
header("Content-Type: text/html; charset=UTF-8");

$cookie_name = "name";
if (!isset($_COOKIE[$cookie_name])) {
	echo "Cookie named '{$cookie_name}' is not set!<br>";
} else {
	echo "<strong>Nome:</strong> {$_COOKIE[$cookie_name]}<br>";
}

$cookie_age = "age";
if (!isset($_COOKIE[$cookie_age])) {
	echo "Cookie named '{$cookie_age}' is not set!<br>";
} else {
	echo "<strong>Idade:</strong> {$_COOKIE[$cookie_age]}<br>";
}