# Repository Guidelines

Instructions for anyone, human or agent, working in this repository.

## What this is

A payload for a jailbroken PS5, launched through elfldr or Payload Manager. It detects the running game, measures play sessions, picks up earned trophies and sends them to the gowithme.club ingest API. Everything runs in one 10-second poll loop (`src/main.c`), beside two small threads that only take what the loop hands them: the page the home-screen tile opens (`src/web.h`) and the tile's registration (`src/tile.h`). Every module is a header in `src/`, and each header's top comment explains its design.

Everything sent to the server carries the platform key `ps5-cfw`, not `ps5`, which is the server's official PSN integration. The server owns all domain logic; this client only forwards events.

## Language and documents

Everything in the repository is in English except the README's translations and the strings a player sees on the console, which speak the console's language: the notifications (`src/messages.h`) and the Media tile page (`assets/page.html`) in every language the PS5 offers; the pairing screen the page frames comes from the site, in Russian or English (owner decisions, 2026-12-04 and 2026-12-05). In Arabic the page is mirrored by its `[dir="rtl"]` rules: a new rule that sets a left or right side needs its twin there. A new string goes into every language at once; `make test` checks the notifications' formats in all of them. Documents, the changelog, code comments, tool and test output and commit messages are English; test data that exercises Cyrillic handling stays as it is. `README.md` and its translations, `docs/readme/README.<lang>.md` in the 27 other languages the PS5 offers, are the public pages for people installing the payload: a change to `README.md` goes into every translation, and every page carries the same switcher of all 28 languages under the banner. `CHANGELOG.md` records user-visible changes per version.

## Build and test

```bash
make            # needs ~/ps5-payload-sdk and brew llvm@18
make test       # host tests in tests/, plain cc, no SDK, no console
```

Pure logic is guarded so it compiles on the host with `-DGWM_HOST_TEST`. When a bug is reproducible in pure logic, add a host test instead of spending a console run.

The page the tile opens (`assets/page.html`) can be worked on without a console: `python3 tools/page_preview.py` serves it with a stub state and shows it in a 1540×700 frame, the size of the console browser's window, with links to every state. The console's own font and missing monospace still differ, so check the result on the console too.

## Running on the console

Payload Manager's HTTP API on port 8084 is the way in. Every upload or launch needs the header `X-PLDMGR-Request: 1` and a POST; the upload takes `mode=new` on a console without the payload and `mode=replace` over an existing `gowithme.club` folder, and the launch takes the slot, not the file name:

```bash
curl -H 'X-PLDMGR-Request: 1' -H 'Content-Type: application/octet-stream' -X POST --data-binary @build/gowithme.club_v<version>.elf 'http://<ps5>:8084/manage:upload?filename=gowithme.club_v<version>.elf&mode=replace'
curl -H 'X-PLDMGR-Request: 1' -X POST 'http://<ps5>:8084/loadpayload:local/gowithme.club'
curl 'http://<ps5>:8084/processes_list'
```

A new copy replaces the running one by itself. Logs and state are in `/data/gowithme.club/`, readable over FTP.

## Invariants learned on the console

- `sceUserServiceInitialize` hung forever when the payload was run from elfldr. Every user-service call runs in a thread with a timeout (`src/user.h`); keep it that way.
- `app_info.title_id` is at offset 16. The SDK's `ps` sample reads 20 and gets the last five characters.
- Never hold a lock on a system database: SceShellCore writes them. Small ones are read as an in-memory copy; the telemetry journal `sl2_log.db` is ~100 MB, so it is opened in place without locks, and a read counts only if the file did not change meanwhile (`src/db.h`). Keep journal queries short: a full scan reads tens of megabytes.
- The console's clock can be off by tens of minutes, and the journal runs on its own clock. Everything is recorded in raw system time and corrected by the server's `Date` header at send time.
- `account` must be identical in heartbeat, sessions and trophies.
- A journal session is queued exactly once: its timestamps depend on the journal clock offset, and the server matches sessions by exact `startedAt` (`src/journal.h`).
- PS4 trophies exist only as notifications, which the system deletes within hours (`src/notif.h`). PS5 trophies come from the trophy files (`src/trophy2.h`).
- A real `TRPTITLE.DAT` carries the user id and the console's openPsid. `tests/fixtures/trptitle_ps5.dat` keeps only the block table and the trophy records; scrub any new console dump the same way before committing it.
- Never kill other processes by pid: every elfldr payload is named `payload.elf`.
- An import the firmware does not export stops the ELF at load, before `main`, with nothing in our log; only the kernel log says "Unable to resolve" (klogsrv, port 3232). 13.40 has no `sceAppInstUtilAppInstallTitleDir`: the tile is looked up by NID at run time and registered with `sceAppInstUtilAppInstallAll` (`src/tile.h`). Check every new import on the console.
- The shell reads notification icons by their `/user/data/...` path, not `/data/...` (`src/log.h`).
- The tile opens the console's browser in a 1540×700 window over the home screen, steered by a stick cursor whose hotspot is the arrow tip: keep targets large (`assets/page.html`).

## Public texts

Strangers read everything here: the README pages, `CHANGELOG.md`, code comments and release notes. Before publishing a release or changing one of those texts, check it against these (owner decisions, 2026-12-03):

- No test reports: nothing about how or on what a version was checked — "Run on a console before release…", "Tested on … with …" in a changelog, "host tests pass, not yet run on a console". Proof of a check goes to the owner in the session, not into the text. The compatibility line in the README stays.
- Nothing of ours: no home network addresses (write `<ps5>`), no names of our consoles or accounts, no firmware of our own console as "the test bench", none of our sessions with their dates.
- No project history: where the code used to live, which version was broken before, the diary of an investigation. A limit is stated as a fact, with its cause.
- README: the License section is the single line `[MIT](LICENSE).` and the trademark disclaimer; third-party notices stay where their licences require them (`LICENSE`, file headers). Features lists what a player gets, without small conveniences such as the new-version notice.

## Workflow

Commits land straight on `main`. Bump `GWM_VERSION` in `src/version.h` with every change in behaviour on the console.

## Brand

The product is **gowithme.club**: lowercase, never shortened to "gowithme"; `GWM` names only the friends' group. The descriptor, the slogan and how to write them live in the server repository, in [`src/public/brand.js`](https://github.com/gowithme-club/server/blob/main/src/public/brand.js) and [DESIGN.md, "Voice"](https://github.com/gowithme-club/server/blob/main/DESIGN.md#voice), with [the list of every text shown outside the site](https://github.com/gowithme-club/server/blob/main/DESIGN.md#copy-outside-the-site). Reuse that wording rather than writing a variant; when a text listed there changes here, update the list.
