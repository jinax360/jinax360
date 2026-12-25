# A client workspace with Choreo IAM

[Open the sign-in page](https://jinukanejan.site/portal/)

I built a PHP and JavaScript portal where clients can review milestones, exchange files and send feedback. SQLite stores the relationship between clients and projects. The live portal requires an approved account.

## What happens after sign-in?

Choreo IAM handles sign-in and email verification. The PHP application uses OpenID Connect with an authorization code and PKCE. I separated two decisions in the portal. Approval lets a client enter the workspace. A project assignment determines which work appears there.

That distinction mattered when testing a new account. After approval, the client saw an empty dashboard. Assigning a project made it visible without changing the sign-in flow.

## Debugging a missing email

After password entry, the portal displayed a cancelled sign-in and no code arrived. The deployment dashboard showed everything in sync. In the flow builder, the email step had a template but no delivery provider. That gave me a specific configuration problem to address before retrying sign-in.

## Checks from development

| Scenario | Observation |
| --- | --- |
| Upload boundary | PNG files of 7,999,999 and 8,000,000 bytes were accepted. One extra byte caused rejection. |
| Feedback | A reply from the owner remained visible to the client after refreshing. |
| Weighted milestones | Progress moved from 0% to 40% to 100%. |
| Billing simulation | Recording 4 against a sample LKR 10 invoice left 6 outstanding. Recording the remaining 6 cleared the balance. No funds moved. |

This case study excludes client files, credentials and deployment configuration. The billing check covers record keeping only.
