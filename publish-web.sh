#!/bin/bash
# Bygger nettversjonen og legger den paa grenen gh-pages (GitHub Pages)
set -e
cd "$(dirname "$(readlink -f "$0")")"
make web-docker
touch dist/.nojekyll
export GIT_INDEX_FILE="$(mktemp -u)"
git --work-tree=dist add -A -f .
tree=$(git write-tree); rm -f "$GIT_INDEX_FILE"; unset GIT_INDEX_FILE
git fetch -q origin gh-pages 2>/dev/null && parent="-p FETCH_HEAD" || parent=""
commit=$(git commit-tree "$tree" $parent -m "Nettversjon fra $(git rev-parse --short HEAD)")
git push origin "$commit:refs/heads/gh-pages"
