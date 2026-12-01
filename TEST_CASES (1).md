# Test Cases - Login Edition

| Test | Steps | Expected result |
|---|---|---|
| First run | Start with no data files | 10 sample books created |
| Registration | Choose 3; SAP 590040710; name Abhinav Kumar; password demo123 | Registration successful |
| Duplicate SAP | Register 590040710 again | SAP already registered |
| Invalid SAP | Register 12345 | Rejected: must be 9 digits |
| Wrong login | Student login with wrong password three times | Returns to main menu |
| Student access | Login as student | No add/issue/return option |
| Admin login | admin / Admin@123 | Admin menu opens |
| Issue | Admin issues book 101 to registered SAP 590040710 | Success |
| Duplicate issue | Issue book 101 again | Rejected as already issued |
| My books | Student 590040710 logs in, chooses 4 | Book 101 displayed |
| Wrong return | Admin returns 101 with wrong SAP | Rejected |
| Valid return | Admin returns 101 with 590040710 | Book available again |
| Persistence | Exit and restart program | Registered accounts and book states retained |
| Password change | Student changes password | Old password no longer works |

Use dummy/demo passwords only. Actual outputs should be captured during Lab 1 testing.

## Additional login tests

1. Student login: enter `0` at SAP ID -> main menu.
2. Wrong password: choose `0` -> main menu immediately.
3. Wrong password: choose `1` -> another login attempt.
4. Three wrong attempts -> main menu.
5. Admin login: enter `0` as username -> main menu.
6. Register, exit, restart, log in -> account persists.
