# Posting this on GitHub

1. Fork `ep3mhb/resonik-ats-mini` (Fork button on its page).
2. Clone your fork and make a branch:
   ```
   git clone https://github.com/YOURNAME/resonik-ats-mini.git
   cd resonik-ats-mini
   git checkout -b psk-reporter-wspr
   ```
3. Copy the contents of this package over the repository, keeping the folders. The new `README.md` replaces the original one (the original text is kept inside it, below the fork section). Do **not** commit the `.bin` files: leave the `releases/` folder out (or delete it) and attach the binaries to a Release instead.
   Alternatively, from the repository root: `git apply psk-wspr.patch` (changes the source only), then copy `README.md`, `docs/PSK_REPORTER_AND_WSPR.md` and `host-tests/` by hand.
4. Add your own result to the "Testing" section of `README.md` (the italic line about WSPRnet), then commit and push:
   ```
   git add -A
   git commit -m "PSK Reporter upload, WSPR page and WSPRnet upload"
   git push -u origin psk-reporter-wspr
   ```
5. Make the branch your fork's default if you want visitors to see it first (Settings → Branches).
6. Create a Release (Releases → Draft a new release): tag `v2.48-r9-psk-wspr1`, title "PSK Reporter and WSPR (unofficial fork of RESONIK r9)", paste `RELEASE_NOTES_FORK.md` as the description, and attach the four `.bin` files and `SHA256SUMS.txt` from `releases/`.
7. Optional: open a pull request to the original repository from your branch with `PULL_REQUEST.md` as its text, or post a link to your fork in its Discussions. The maintainers may or may not take it.

Notes
* Keep the `LICENSE` file as it is (MIT, with the original copyright lines).
* Leave `VER_RESONIK` as it is unless you choose your own numbering; changing it also changes how the radio compares versions.
* The repository's GitHub Actions workflow builds on push; if it fails on your fork because of missing secrets or settings, that is independent of this change.
