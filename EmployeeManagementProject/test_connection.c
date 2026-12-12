#include <stdio.h>
#include <mysql.h>

int main() {
    MYSQL *conn = mysql_init(NULL);
    if (conn == NULL) {
        printf("mysql_init failed\n");
        return 1;
    }
    if (mysql_real_connect(conn, "127.0.0.1", "empuser", "emp123", "company", 3306, NULL, 0) == NULL) {
        printf("Connection failed: %s\n", mysql_error(conn));
        mysql_close(conn);
        return 1;
    }
    printf("Connected to MySQL!\n");

    // 1. send the SQL to MySQL
    if (mysql_query(conn, "SELECT id, name, dept_id, address, post, age, salary, phone FROM employee")) {
        printf("Query failed: %s\n", mysql_error(conn));
        mysql_close(conn);
        return 1;
    }

    // 2. bring all the rows into the program
    MYSQL_RES *res = mysql_store_result(conn);

    // 3. take one row at a time
    MYSQL_ROW row;
    while ((row = mysql_fetch_row(res)) != NULL) {
        printf("%s | %s | %s | %s | %s | %s | %s | %s\n",
               row[0], row[1], row[2], row[3], row[4], row[5], row[6], row[7]);
    }

    // 4. free the rows and close the connection
    mysql_free_result(res);
    mysql_close(conn);
    return 0;
}