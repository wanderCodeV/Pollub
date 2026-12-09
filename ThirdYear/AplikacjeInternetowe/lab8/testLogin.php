<?php
include_once 'klasy/Baza.php';
include_once 'klasy/User.php';
include_once 'klasy/UserManager.php';

session_start();
$db = new Baza("localhost", "root", "", "klienci");
$um = new UserManager();

$sessionId = session_id();
$userId = $um->getLoggedInUser($db, $sessionId);

if ($userId > 0) {
    echo "<a href='processLogin.php?akcja=wyloguj'>Wyloguj</a><br />";
    echo "<h3>Dane zalogowanego użytkownika:</h3>";
    $sql = "SELECT * FROM users WHERE id=$userId";
    echo $db->select($sql, ["id", "userName", "fullName", "email", "status", "date"]);
} else {
    header("location:processLogin.php");
}
