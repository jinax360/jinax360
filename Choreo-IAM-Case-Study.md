# How I separated client sign-in from project access

**Jinuka Nejan** · PHP, SQLite, JavaScript, Choreo IAM and OpenID Connect

[Portal entry point](https://jinukanejan.site/portal/) · [Implementation article on Medium](https://medium.com/@nejanjinuka/why-my-client-portal-asks-for-approval-after-a-successful-choreo-iam-login-4f3669e34ce6)

A freelance client may need an account before I have a deliverable ready. I built a portal that lets me approve the account today and share a project later. The client can then review milestones, exchange feedback and download files. The public link opens the sign-in screen. This walkthrough uses synthetic examples so reviewers can evaluate the design without requesting access to client work.

## Three decisions behind one screen

| Decision | Implementation | Client experience |
| --- | --- | --- |
| Who signed in? | Choreo IAM handles sign-in with an email challenge. PHP uses the authorization code flow with S256 PKCE and checks the ID token. | The callback resolves a local account using issuer and subject. |
| Has the owner approved this account? | The portal reads the active flag. Protected requests from pending clients receive HTTP 403. | A signed-in client can still see “Access pending.” |
| What has the owner assigned? | The PHP API filters project and item queries by the local client ID from the session. It also checks the requested project against that scope. | An approved client can have an empty workspace. |

## A deployment that looked healthy

During development, the sign-in flow stopped before the client received an email code. The deployment was synchronized and the email template was present. The email step had no delivery provider selected. After configuring and selecting the provider, I redeployed the flow and checked delivery with a separate test identity. I now include an actual sign-in in my deployment checks.

## What I tested

In the recorded development run, I used separate owner and client sessions. The client moved from pending access to an empty workspace after approval. The sample project appeared after assignment. I exchanged feedback between the sessions and checked that a reply persisted after refresh.

The upload handler rejects files larger than 8,000,000 bytes. A PNG I had prepared just below 8 MiB was already 388,607 bytes over that decimal limit. The recorded PNG tests accepted 7,999,999 and 8,000,000 bytes and rejected 8,000,001. Five downloaded images matched their originals byte for byte. These are development observations, not a new production test.

## Checking project visibility with SQLite

I extracted the project list, item list and project lookup queries from the archived PHP API and ran them against an isolated in-memory SQLite database. I supplied the client filter for each synthetic user. Each project had one item.

| Client | Project list | Items belong to | Lookup 10 | Lookup 20 |
| --- | --- | --- | --- | --- |
| A | 10 | 10 | Match | No match |
| B | 20 | 20 | No match | Match |
| C | Empty | None | No match | No match |

All 12 assertions passed. The most useful case was C. Even with two projects in the database, the unassigned client received no rows from either list.

The fixture checks SQL selection only. It does not exercise PHP sessions, file delivery or the deployed identity provider. My next check is a two-client development run covering file access, message visibility and revocation while a workspace is open.

## What I would change

I would distinguish an oversized file from a PHP upload failure in the error message and show the exact limit. I would also keep the empty workspace as a permanent regression test. It captures a business rule that a successful sign-in alone cannot demonstrate.
