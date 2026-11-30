# Facility action and script work storage

## Action-model blend amounts (facility/cmbActionTargetModelStorage, 12 bytes)

The array at 0x574990 holds three binary32 blend amounts. The action
initializer clears exactly three words. The action update loads and stores
two entries with single-precision arithmetic, and the model drawing loop
reads up to three and converts each to the integer blend argument. The
separate four-byte gap at 0x57499C stays raw, not a fourth model entry.

## Facility script values (facility/fclWorkValueStorage, 64 bytes)

The bank at 0x5749A0 holds sixteen signed 32-bit slots. The setter uses
four-byte indexed stores, and the script getter passes the full indexed
word to the integer result provider. The byte-returning getter's existing
narrowing and all index handling remain unchanged. The movie viewer work
at 0x5749E0 and later storage stay raw.

Neither change modifies a consumer or adds matching instruction bytes.
