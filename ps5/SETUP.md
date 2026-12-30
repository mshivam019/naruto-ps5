# Naruto: Rise of a Ninja: controls and settings

See [INSTALL.md](../INSTALL.md) for current setup, manual copying, optional FTP
and validation instructions.

## Controls

| DualSense | Xbox 360 |
| --- | --- |
| Cross / Circle / Square / Triangle | A / B / X / Y |
| L1 / R1, L2 / R2 | LB / RB, LT / RT |
| Options | Start |
| Touchpad press | Back |

The game shows PlayStation button prompts. Rumble works in battles.

## Settings

Edit `narutorise.toml` in the title folder, next to `eboot.bin`, then start the game again.

| Setting | Meaning |
| --- | --- |
| `user_language` | Language the game asks for: 1 English, 3 German, 4 French, 5 Spanish, 6 Italian. The language must be on your disc. |
| `vulkan_async_submission_draws` | Shares long frames between two processor cores. Default 1500; 0 turns it off. |
| `naruto_region_spin_us` | How long a thread waits for a shared lock before it sleeps. Default 100; 0 turns it off. |
