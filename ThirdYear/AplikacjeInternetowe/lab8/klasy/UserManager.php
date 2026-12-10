<?php
class UserManager
{
    function loginForm()
    {
?>
        <h3>Formularz logowania</h3>
        <form action="processLogin.php" method="post">
            <table>
                <tr>
                    <td>Login:</td>
                    <td><input type="text" name="login" /></td>
                </tr>
                <tr>
                    <td>Hasło:</td>
                    <td><input type="password" name="passwd" /></td>
                </tr>
            </table>
            <input type="submit" value="Zaloguj" name="zaloguj" />
            <input type="reset" value="Anuluj" />
        </form>
<?php
    }

    function login($db)
    {
        $args = [
            'login' => FILTER_SANITIZE_ADD_SLASHES,
            'passwd' => FILTER_SANITIZE_ADD_SLASHES
        ];
        $dane = filter_input_array(INPUT_POST, $args);
        $login = $dane["login"];
        $passwd = $dane["passwd"];
        $userId = $db->selectUser($login, $passwd, "users");
        if ($userId >= 0) {
            session_start();
            session_regenerate_id(true);
            $db->delete("DELETE FROM logged_in_users WHERE userId=$userId");
            $sessionId = session_id();
            $date = (new DateTime())->format('Y-m-d H:i:s');
            $db->insert("INSERT INTO logged_in_users VALUES ('$sessionId', $userId, '$date')");
        }
        return $userId;
    }

    function logout($db)
    {
        session_start();
        $sessionId = session_id();
        $db->delete("DELETE FROM logged_in_users WHERE sessionId='$sessionId'");
        $_SESSION = [];
        if (isset($_COOKIE[session_name()])) {
            setcookie(session_name(), '', time() - 42000, '/');
        }
        session_destroy();
    }

    function getLoggedInUser($db, $sessionId)
    {
        $userId = -1;
        $sql = "SELECT userId FROM logged_in_users WHERE sessionId='$sessionId'";
        if ($result = $db->getMysqli()->query($sql)) {
            if ($result->num_rows == 1) {
                $row = $result->fetch_object();
                $userId = $row->userId;
            }
        }
        return $userId;
    }
}
?>