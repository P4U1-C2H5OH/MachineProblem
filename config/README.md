# Config deploy helpers (CGI-based)

The deploy helpers in this directory install the static frontend, CGI bridge scripts, enable the Apache site and modules, copy the compiled C++ binaries to /opt, and perform a small cleanup of previous deployments.

Files in this folder

- `myapp.conf` — Apache vhost configured to serve `/var/www/myapp`, map `/api/prog1` and `/api/prog2` to CGI scripts, and include security headers.
- `deploy.sh` — Deploy helper (supports `--dry-run`). It now:
  - Copies built binaries from `backend/bin/` to `/opt/prog1/prog1` and `/opt/prog2/prog2`.
  - Copies the web frontend into `/var/www/myapp` and installs CGI scripts to `/var/www/myapp/cgi-bin/`.
  - Sets ownership/permissions (web files -> `www-data:www-data`, binaries -> `empuser:empgroup`).
  - Enables required Apache modules (`cgi`, `rewrite`, `headers`) and enables the `myapp` site.
  - NOTE: The script will create a system user `empuser` and group `empgroup` if they don't exist; edit the script if you'd prefer different names.
- `web/` — Frontend static files and `web/cgi-bin/` contains `run_prog1.cgi` and `run_prog2.cgi` which bridge HTTP requests to the C++ binaries.

High-level flow after deploy

1. User submits a form (or JS fetch) to `/api/prog1` or `/api/prog2`.
2. Apache rewrites the request to the corresponding CGI script in `/var/www/myapp/cgi-bin/`.
3. CGI script extracts and validates form data, then executes `/opt/prog1/prog1` or `/opt/prog2/prog2` with the sanitized arguments.
4. The binary's stdout is returned to the browser as the HTTP response.

Quick start (recommended safe path)

1. Build the binaries locally:

   make -j$(nproc)

2. Preview actions (dry run):

   ./deploy.sh --dry-run

3. Deploy for real (will modify system files):

   sudo ./deploy.sh

4. Verify service and endpoints:

   # Check Apache

   sudo apachectl configtest
   sudo systemctl status apache2

   # Test prog1 (single-word input)

   curl -v "http://localhost/api/prog1?word=hello"

   # Test prog2 (employee args):

   curl -v "http://localhost/api/prog2?name1=Alice&age1=30&years1=5&salary1=50000&name2=Bob&age2=28&years2=3&salary2=45000"

Notes, security & validation

- The CGI scripts perform basic validation (length, allowed characters, numeric checks).
- The deploy script sets binaries to be owned by `empuser:empgroup` and web content by `www-data:www-data`. Adjust as necessary for your environment.

Rollback & cleanup (how to undo changes)

- To remove the site and CGI (undo deploy):

   sudo a2dissite myapp
   sudo systemctl reload apache2
   sudo rm -rf /var/www/myapp

- To run smoke tests as part of deploy, pass `--smoke` to `deploy.sh`. The smoke test results are written to `config/smoke_test_results.txt`.

   sudo ./deploy.sh --smoke

Tips & troubleshooting

- If Apache reports missing DocumentRoot warnings, inspect all vhosts; unrelated vhosts may be misconfigured on the machine.
- If CGI responses are empty, check `/var/log/apache2/myapp-error.log` for execution errors or permission problems.
- To simulate the CGI environment for debugging as the Apache user:

  sudo -u www-data env REQUEST_METHOD=GET QUERY_STRING='name1=Alice&age1=30&years1=5&salary1=50000&name2=Bob&age2=28&years2=3&salary2=45000' /var/www/myapp/cgi-bin/run_prog2.cgi
