#!/usr/bin/env bash
set -euo pipefail

# Resolve the directory this script lives in so we can reference repo files
SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"

DRY_RUN=0
SMOKE=0
for arg in "$@"; do
  case "$arg" in
    --dry-run) DRY_RUN=1 ;;
    --smoke) SMOKE=1 ;;
  esac
done

run() {
  if [[ $DRY_RUN -eq 1 ]]; then
    echo DRY: $*
  else
    echo RUN: $*
    eval "$@"
  fi
}

echo "Deploy script (dry-run=$DRY_RUN)"

# Ensure group and user exist
run "sudo groupadd -f empgroup"
run "id -u empuser >/dev/null 2>&1 || sudo useradd --system --no-create-home --gid empgroup --shell /usr/sbin/nologin empuser"

# Create folders
run "sudo mkdir -p /opt/prog1 /opt/prog2 /var/www/myapp"

# Copy binaries (use install to set perms)
run "sudo install -m 0755 \"$SCRIPT_DIR/../backend/bin/mymain1\" /opt/prog1/prog1"
run "sudo install -m 0755 \"$SCRIPT_DIR/../backend/bin/mymain2\" /opt/prog2/prog2"

# Set ownership
run "sudo chown -R empuser:empgroup /opt/prog1 /opt/prog2"

# This deployment uses Apache + CGI; systemd-based templates are deprecated and removed from the repository.

# Copy apache vhost
run "sudo install -m 0644 \"$SCRIPT_DIR/myapp.conf\" /etc/apache2/sites-available/myapp.conf"

# Deploy frontend
run "sudo rsync -av \"$SCRIPT_DIR/../web/\" /var/www/myapp/"
run "sudo chown -R www-data:www-data /var/www/myapp"

# Install CGI scripts and set perms
run "sudo mkdir -p /var/www/myapp/cgi-bin"
run "sudo install -m 0755 \"$SCRIPT_DIR/../web/cgi-bin/run_prog1.cgi\" /var/www/myapp/cgi-bin/run_prog1.cgi"
run "sudo install -m 0755 \"$SCRIPT_DIR/../web/cgi-bin/run_prog2.cgi\" /var/www/myapp/cgi-bin/run_prog2.cgi"
run "sudo chown -R www-data:www-data /var/www/myapp/cgi-bin"


# Enable apache site and reload (not enabled automatically in dry-run)
run "sudo a2enmod cgi rewrite headers || true"
run "sudo a2ensite myapp || true"
run "sudo apachectl configtest || true"
run "sudo systemctl reload apache2 || true"

echo "Deploy complete (dry-run=$DRY_RUN)"

# Optionally run smoke tests after deploy
if [[ $SMOKE -eq 1 ]]; then
  if [[ $DRY_RUN -eq 1 ]]; then
    echo "Dry-run: would run smoke tests: $SCRIPT_DIR/smoke_test.sh --dry-run"
  else
    echo "Running smoke tests..."
    run "\"$SCRIPT_DIR/smoke_test.sh\""
  fi
fi
