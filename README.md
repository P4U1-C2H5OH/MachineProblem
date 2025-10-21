# C2H5OH — Small C++ web demo

This repository contains two small C++ command-line programs and a lightweight web UI that runs them on-demand through Apache CGI. It is designed for classroom demonstration and grading.

Status

- Build: backend Makefile (g++ -std=c++17) builds the programs to `backend/bin/`.
- Deploy: `config/deploy.sh` installs binaries to `/opt` and web assets to `/var/www/myapp` and enables Apache modules.
- Smoke tests: `config/smoke_test.sh` validates the two endpoints.

Quick start (developer)

1. Build the C++ programs (from repo root):

```bash
make
```

2. Deploy to the local system (may require sudo):

```bash
./config/deploy.sh
```

3. Run smoke tests (verifies /api/prog1 and /api/prog2):

```bash
./config/smoke_test.sh
cat config/smoke_test_results.txt
```

Important paths

- `backend/` — C++ sources and Makefile
- `backend/bin/` — compiled binaries (local)
- `web/` — web assets (HTML/CSS/JS and `cgi-bin/` wrappers)
- `config/deploy.sh` — deployment helper script
- `config/smoke_test.sh` — smoke tests
- Deployed locations (after running `deploy.sh`): `/var/www/myapp/` (web root), `/opt/prog1/`, `/opt/prog2/` (binaries)

Design notes

- The web UI calls the C++ programs via Apache CGI wrappers. This on-demand execution model keeps things simple and avoids long-running systemd services.
- Both client-side and server-side validation are employed; the CGI wrappers validate input before calling the binaries.

Troubleshooting

- If `/api/*` endpoints return 404 while you test locally, stop any local Python simple HTTP server (it can shadow port 8000 and cause confusion). Use the smoke tests to confirm endpoints.
- Ensure Apache has `cgi` enabled. The deploy script attempts to enable necessary modules, but you may need to run:

```bash
sudo a2enmod cgi rewrite headers
sudo systemctl reload apache2
```

Contributing

- Make changes in your fork and submit pull requests. Add tests in `config/` if you extend endpoints.

Author

- Project owner: see `docs/202201129.txt` for design details and authorship notes.
