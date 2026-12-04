# Changelog

## [3.6.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v3.5.2...v3.6.0) (2026-12-04)


### Features

* **animgraph:** sequence, cycle and AnimGraph2 parameter exports ([90f8a90](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/90f8a90bf2a8cd693005bcc940d75092913d79a9))
* sourcesdk 779a9ad0, listeners and exports for plugin gamedata, vtable slots from the SDK ([4e8524e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4e8524ef5e4443d0e4cd99c9099ae8e2798474de))


### Bug Fixes

* address review on [#169](https://github.com/untrustedmodders/plugify-plugin-s2sdk/issues/169) ([25bbdd2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/25bbdd21e01b8681b0a060a594998ab938f153a0))

## [3.5.2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v3.5.1...v3.5.2) (2026-11-26)


### Bug Fixes

* find the item system global instead of its instance ([e8a563e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/e8a563e48cd26c744c89388d0197fd5f87fc2edf))
* **hooks:** match the Windows CreateFakeClient ABI ([6d3efc1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/6d3efc19d23a5884e4b3fb416c324ab18f965720))
* set server language as default for translations ([6be0923](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/6be0923041b9868491662c1e161d150d28c2af85))

## [3.5.1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v3.5.0...v3.5.1) (2026-11-24)


### Bug Fixes

* allocate glove attributes zeroed instead of constructing CNetworkVarChainer ([ed64b9f](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/ed64b9fc1cd7d5cc38bd8e01b82eeece6622ade2))

## [3.5.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v3.4.3...v3.5.0) (2026-11-24)


### Features

* add CModule::GetVirtualTablesByName ([dbc565b](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/dbc565bdadc1dfcc1f80a91272337427d77b08ce))
* add GetSchemaFieldSize export ([a7d150f](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/a7d150fdc50e7e68edf8e3ff2e28082e5497f97c))
* add GiveClientDefaultWearables export ([a82d613](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/a82d613967caa1a57e9fd5e89d0b1d238ab4861f))
* add inventory api ([6d93d81](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/6d93d81ffbbc5eb8db3b93f35f0a523d2ac1d00a))
* add loadout slot lookup, inventory update event and loadout change blocking ([ea801cc](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/ea801cc11460781979199aad1854b473beac5e51))
* create own SO cache when GC sends no inventory ([bf5c1b8](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/bf5c1b805503de74142186eaba0a418685ef7adb))


### Bug Fixes

* check gpGlobals before validating player slots ([98d8459](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/98d8459b6b5686bd1bef60167c6ed0e305de37fa))
* crash on reload related to freed decorated names ([9d17a61](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/9d17a615d65e4e3e3b7e92dcda477a319be0109e))
* do not notify non-entity schema classes without a chain ([55eeec8](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/55eeec88af50aee1d1fbd85c61c049db528f342f))
* drop the extra addon reconnect on join and map change ([1465d72](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/1465d720e4bd947169292b4d3afe38fc3857b1f9))
* **gamedata:** disambiguate windows remove item signature ([fa72bff](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/fa72bff4a36f247297d31f27567be0393cce7b95))
* guard vscript calls while the script vm is not set ([f26cba9](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/f26cba9260dc377e7f8d1a2e3571f9deec58a204))
* inventory loadout hook re-entrancy, schema map lookups and review cleanups ([d13a537](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/d13a537d9d6d68987a303f3fcbb114f3b6c1e1d5))
* member calls on MSVC ([8c7322a](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/8c7322a9cd793f7321372577e4dac655995230bc))
* notify CEconItemView fields through its NetworkVar wrapper ([9d8fc39](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/9d8fc39bdfe5b77635fbba9cb3839c15cb25a85a))
* pass template arguments to CallMember in vscript bindings ([3dab993](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/3dab9934c356bdb112892786e475515c10d3fd60))
* refactor member and virtual call ([04623f9](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/04623f9fa356a1717fa7838d60692123c1b81c6c))
* remove call macro ([0cbd133](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/0cbd133aa250cf1001455d3129779bb95016c473))
* restore inventories on unload and take game rules from terminate round args ([239eccb](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/239eccb83fe15e901a0825d79d7bc977573f3546))
* retry missing vscript bindings instead of caching them ([872bc0e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/872bc0e760c975edc21c6d1d39d12e72596e98e3))
* unmount addons by their mounted path and reconnect once to apply overriding addon files ([f50c098](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/f50c09800bc331816d74fd95e2e4b5bfea289586))
* update sdk ([214e10e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/214e10e5504e2fc1ade40486d309933dc5489ec6))
* update sourcesdk for the ISource2Server vtable change ([fb14616](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/fb14616ee8696f5ed05d73722da3597eb08f94f4))

## [3.4.3](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v3.4.2...v3.4.3) (2026-11-12)


### Bug Fixes

* FireOutputInternal delay argument order and hammer id storage, fixes [#161](https://github.com/untrustedmodders/plugify-plugin-s2sdk/issues/161) ([3da92c4](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/3da92c4f71f90c79f7711e3717886cf305dfae4d))
* update sdk ([e0215b9](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/e0215b904ba44634284fcd1e9c55f617d59618b7))

## [3.4.2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v3.4.1...v3.4.2) (2026-11-12)


### Bug Fixes

* update sdk ([d157aa4](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/d157aa4433193291f995c8e0306f04948d0abe92))

## [3.4.1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v3.4.0...v3.4.1) (2026-11-11)


### Bug Fixes

* update vote counts after each vote cast ([3ffb296](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/3ffb296c881f797422307ebe0563979188cd0910))

## [3.4.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v3.3.1...v3.4.0) (2026-11-10)


### Features

* add array schema methods ([ec2ad8b](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/ec2ad8b98c8cd85162d94a36b29b7ad767163f63))
* add SendVoiceData to send Opus voice to clients ([18910ae](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/18910aed7f744bb551430541f7f7a468f8d49c61))
* add voice speaking listeners and HookClientVoiceData ([79082da](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/79082da18fef33ed1cda16e73520b6e11ecf68d6))
* store configs as &lt;plugin&gt;.*.jsonc in per-plugin folders ([baffb39](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/baffb399f8a09d0eb85173e24dc6a232911600cc))


### Bug Fixes

* add uint64 values in PbAddUInt64 with AddUInt64 ([b7f0e22](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/b7f0e220911369557d3e2782c2ff660905b16efa))
* build issue ([2cce5d9](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/2cce5d94ad81dd92c806eacd555a3d2558ea2c0c))
* build issue (2) ([76eac99](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/76eac99cd6bfe8a888d0642e8d3b87267a677201))
* check net channel in GetClientTime and GetClientLatency ([4391146](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4391146bb6950b57ec8e3f87081b0166ac12cf27))
* pass entity handles to EntityIO script functions as ehandle ([6a96f95](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/6a96f95620cd6db26844a1cdc54ef74cef48b2d0))
* re-register removed commands and skip callback on failed add ([12112dd](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/12112dd0baf2db0fd8f7d505f68b5f65a95ff211))
* read manifest version from version.txt on every configure ([e85d6ef](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/e85d6ef86d31dab390cc2e86d1020fabd2c86ca0))
* remove model and body exports whose script functions the game no longer has ([6a3b5c3](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/6a3b5c367b246e1e122ca3d95c4f7f4f2dcc0aaa))
* rename CCheckTransmitInfo wrapper methods to match exports ([1d6abb3](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/1d6abb352c12fe7b0e691795072c9ec5e50721ee))
* reuse gameconfig only for the same set of paths ([eac0932](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/eac0932281bba4bb3281178be2225fcf769d5ecc))
* run ServerCommandEx commands right away and return their own output ([cd87ec7](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/cd87ec771718bd2a8d2fc2135ced4bfca1a8f7e4))
* track existing convars in CreateConVar so change hooks work ([258bb08](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/258bb0893c28a2ce71394e3a4494d19dc4d88648))
* zero-extend unsigned schema values and check array element types ([ed22e6f](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/ed22e6f710136ac3c843988e658ef1921ae9ccab))

## [3.3.1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v3.3.0...v3.3.1) (2026-11-07)


### Bug Fixes

* add load, save and iteration methods for KeyValues ([3f680d3](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/3f680d3391cc716eb3110c971c96c63ee90034dc))
* add remove, copy, escape and export methods for KeyValues ([edc848d](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/edc848d4b5f016ddc5eaf63075b7665fb9ef2b91))

## [3.3.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v3.2.0...v3.3.0) (2026-11-06)


### Features

* add chat flags and listen overrides for clients ([6dcfb22](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/6dcfb22b6f50c2bbad4f183cc6e8c31cbfee8f60))
* add HookSendNetMessage to block net messages ([c8ff7ec](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/c8ff7ec5dd91a42537046944d08cb3b8593a4976))
* add voice flags and listen overrides for clients ([3c2ceca](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/3c2ceca97117e47f9eaf8ee569b8cdf878c36446))


### Bug Fixes

* remove deleted point_script from scripts list ([d94ded9](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/d94ded942895e08df9d1b172dc0f2c9c8aea68f2))
* restore console cleaner ([08d4caa](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/08d4caaf58d049b7fffaede24c2ff3b6aa1d3535))

## [3.2.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v3.1.1...v3.2.0) (2026-11-06)


### Features

* expose debug overlay helper functions in the API ([4e15a3a](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4e15a3a9f0b83091ef50f7e0117e2ffd5f77b5dd))
* expose listener priorities through On*_Register2 in the manifest ([026816f](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/026816fe56a206375ec4e9324591bcc546cfdc47))
* track client sessions across map changes ([640fa0d](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/640fa0da73d4297cc32772b5d087b3a1c27a24f2))


### Bug Fixes

* allow clearing the entity owner ([7de8d55](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/7de8d558ae7e665d18e5d30089b726644e79916b))
* avoid DestroyDamageInfo double release in damage exports ([3a49391](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/3a49391baca3e85a726e3f03936ce876940472c3))
* bind RandomFlt to the RandomFloatWrapper script function ([71a931e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/71a931ef85448685b77d43e42c6df1ca5a05744c))
* check admin command access with a Steam-validated SteamID ([33a0ce7](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/33a0ce7335cd848b72e72837541f87e5e6f9cd1d))
* check nested message type in protobuf vector and color accessors ([350f6d7](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/350f6d753724ea0d4982e87f1aeeee0a974b759e))
* collect vote recipients from all slots ([13ca8e6](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/13ca8e6a35d656ebfa92a594f28d6d4704f852fe))
* connect entity and client outputs through a redirect to self ([c5832a5](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/c5832a509ef1ef3d46a87b5399aeaba226b536e2))
* create a child key in Kv1CreateKey instead of a peer ([10b1736](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/10b17364b4dd1eab0494244036d3181a9f5c1008))
* declare bool return of HookConVarChange and UnhookConVarChange in the manifest ([8597322](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/8597322b0d5d0259a7fda69dc24d4a4385415a69))
* declare m_iTeamNum as uint8 to match the schema ([2c19148](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/2c191483c4fe2f79a7cde6a5727d1367001e2360))
* expire client addon cache on connect ([23290f7](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/23290f7f34f56a043cafed5d33bff2edac59aa77))
* handle unknown modules in QueryInterface ([adf5da2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/adf5da2d6a6358328836de553a4a27d5201c1fae))
* hide private addons from the server info message ([f63c9bb](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/f63c9bbae703329e331f663cf7c4cc330db753c5))
* ignore server-only entities in SetTransmitInfoEntity ([d1cb409](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/d1cb409509ffb5360daf29109f5fe53ee303230c))
* keep other event hooks when unhooking one mode ([9844f9b](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/9844f9b3177e11ddf6f4f12a4e055af84bb58422))
* keep output hook lists per call and honor Stop in entity output hooks ([64081f7](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/64081f7bfd0c4af5c06f62047f836cf3089b9a55))
* log the addon list once per connection ([4330e9e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4330e9ed27c481ae8f48af93b3ca06f546c09fd5))
* match game ABI in angle and vector script bindings ([90f04d2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/90f04d2eec76a44d03600e9a347a1b26098cd97a))
* match game ABI in the remaining vector script bindings ([5520916](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/5520916e4f67ac809935a1f50914ee5939e02e12))
* pass attachment name in follow merge exports ([9257c8c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/9257c8c76788bd5be3058694a41c1fb7e994274f))
* pass the expected keys to TraceHull and default trace outputs ([d74f424](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/d74f424dd5dc6ce8b3922cb7fc6f7f5db307509e))
* print the no-access message once per command ([e748c1d](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/e748c1d8465db946f83d7aa984ccae9307f1d489))
* raise addon connection timeout and add it to the config ([5033c44](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/5033c4446ce69d9c5f0280ab053921316e065a0b))
* read and set the full recipient mask ([5962b4e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/5962b4ea204fb7f15df676cfee693675295d9227))
* remove extra string argument from FindInSphere ([338cde5](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/338cde5069e68c4faf616bb498ac768a7ca9dd79))
* remove padding in Player ([bbb5f52](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/bbb5f52526b8192f22dc30a72295d5f6eab2e7bd))
* remove unimplemented user flag exports ([fffca49](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/fffca4918a9f56d247473ff5106defdc1e49bc4f))
* return m_name from GetEntityName instead of the global name ([42e0c0e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/42e0c0e8a7a5038947859f10b8da5b50e4ade3f4))
* return null when creating an unknown user message ([7cdd2f5](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/7cdd2f5e27769e74f0698b7b6656fbfa87b72e06))
* return render color by value ([c0c907b](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/c0c907bcdd85fd4227c40c5794476d888ae4ae63))
* return zero latency for bots ([0867caf](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/0867caff3ea93dd64083ab32e1fb5f80159ca51f))
* save KeyValues3 into text buffers ([c49e5c6](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/c49e5c6f19e71c2acf947799ff7ff569150a837f))
* skip OnClientFullyConnect for SourceTV spectators ([859c498](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/859c4988f6ce2bd8538d3d814a86f6971941f987))
* skip post event hooks when an event is blocked in pre ([4f08641](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4f0864145e7877e9e91312ff81877c672ddf0ef6))
* strip the full chat trigger and leading spaces from commands ([85d84a6](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/85d84a60a8fc96392f0a8f155d7a7cd742fc55a4))
* update zombie_mod to the current API ([40545c2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/40545c25bd16d0cfbbf15c7c7cf20e4cf78e21ef))
* use targetname key when spawning point_script ([a0657c0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/a0657c0c715232e190899aea92bab06132b60678))
* vscript debug ([0836db8](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/0836db8e09ab237de317b3bca5b09c04efc00d3b))

## [3.1.1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v3.1.0...v3.1.1) (2026-11-02)


### Bug Fixes

* replace Cyrillic letter in schema mismatch warning ([3e6ac10](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/3e6ac10b5ad3dedce9cfc163f2cc9ab5be69cc5d))
* skip size check for schema wrappers and chain entity ([4aef9d9](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4aef9d977354f29554cb172429723ed380604cd6))

## [3.1.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v3.0.6...v3.1.0) (2026-11-02)


### Features

* add private addons and addon exports ([a909889](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/a909889afbc102633866557e1178f32202988fce))


### Bug Fixes

* bind `CNetworkGameServer` hooks to object lifecycle ([9571269](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/9571269b86f601f14b37b16b4f6bb506cccc9773))

## [3.0.6](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v3.0.5...v3.0.6) (2026-10-30)


### Bug Fixes

* skip configs without the key in GetGameConfig*All ([3ef0ca6](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/3ef0ca6b562822430f1f0d6f21176acc20830486))

## [3.0.5](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v3.0.4...v3.0.5) (2026-10-29)


### Bug Fixes

* change invalid ids to 0 for easy default initialization ([bc47906](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/bc479063e131be11495c0e0905b64472c6bfd206))
* port MultiAddonManager fixes from the metamod version ([#150](https://github.com/untrustedmodders/plugify-plugin-s2sdk/issues/150)) ([b47440c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/b47440cde1e02e9b82a796002515e34d36d4f3db))
* prevent recursion with no delay ([b170110](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/b17011002cf64396030c785f0f3327cf1b9f2d9e))

## [3.0.4](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v3.0.3...v3.0.4) (2026-10-25)


### Bug Fixes

* bump version polyhook and configs ([7adef37](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/7adef37b5124663cc5b6d44c331a6526592a6781))
* **vscript:** declare field bindings for debugger ([9a4548d](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/9a4548d060cd5b3756efb513ccf957157784ff05))

## [3.0.3](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v3.0.2...v3.0.3) (2026-10-25)


### Bug Fixes

* call vscript members through member pointers and guard missing bindings ([65ab703](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/65ab7038b3c8f80079db40843d475d7ac1890107))
* close dlopen handles so libraries can unload on reload ([874721c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/874721c7dade4163e97869530ca37c98066848bd))
* don't cache missing vscript bindings ([40feb9c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/40feb9c1bdac9e0d0f3dbe6264a16be9ec085778))
* keep the workshop map when reloading mid-map ([fe4c028](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/fe4c028796446120aed0654dac330e0c63afc664))
* load multi_addon_manager config on plugin start ([f03111c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/f03111c73a94fd3ef503931f7b5139e2ec9ee2ad))
* read extra addon convars on plugin start ([4fa0ccf](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4fa0ccfcb526e956d80119a2d798e85b943c0ba1))
* reload the current map when plugins are loaded mid-map ([f1307e6](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/f1307e6934fd857e2bfedde3b9173fee050b4a89))
* remove game event listener on plugin unload ([9f417cc](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/9f417cc7add08ab1c5ef06cd39749f7e97b39ca5))
* skip UpdatePlayers when Steam API is not available ([25a3f3e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/25a3f3ecea366c2bbfa9678301b77c8fb45aa6a3))
* unregister convars on plugin unload ([8d22b59](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/8d22b59527b460c42a256870207809105ab1e184))

## [3.0.2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v3.0.1...v3.0.2) (2026-10-23)


### Bug Fixes

* update sourcesdk for 1.41.9.2 ([17c98de](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/17c98de818c6265169f9bef6a195a6a5a2f6742a))

## [3.0.1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v3.0.0...v3.0.1) (2026-10-23)


### Bug Fixes

* update gamedata for 1.41.9.2 ([697d7ea](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/697d7ea34fdd44c479dbb1e697de5edd757c0e58))

## [3.0.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.18.5...v3.0.0) (2026-10-17)


### ⚠ BREAKING CHANGES

* rework client connect and disconnect listeners
* rename TransmitInfoTargetSlot methods to TransmitInfoTargetSpawnGroup
* update sourcesdk

### Features

* rename TransmitInfoTargetSlot methods to TransmitInfoTargetSpawnGroup ([87de888](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/87de888ddc7802504aeb66e4fd4c57d20e767af1))
* rework client connect and disconnect listeners ([647d8c6](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/647d8c67c77da3d2eba773da648360d2deca1913))
* update sourcesdk ([8135cfe](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/8135cfe2af0868034c917bfd14974e7ccbdc00a2))


### Bug Fixes

* client lookup and bot net channel crashes ([3215f77](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/3215f7752aaa4717f9322e6ebcabafc9da4f9ccc))
* duplicate OnClientActive call and loadGame param name ([fe312c6](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/fe312c6ab41f9ef5fe83878bc470716e2e24f43e))

## [2.18.5](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.18.4...v2.18.5) (2026-10-16)


### Bug Fixes

* permission dependency check ([dce1e1d](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/dce1e1d30ff40a06ac271c42afb8c71982a35aa5))

## [2.18.4](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.18.3...v2.18.4) (2026-10-14)


### Bug Fixes

* check command permission ([5e86c23](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/5e86c23d21bfcf542c457d7b950b70c6a7159c7d))
* update permissions bindings to 1.3.1 ([71e1ab9](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/71e1ab92160ac96cfc8a676c7fbb238371259861))

## [2.18.3](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.18.2...v2.18.3) (2026-10-14)


### Bug Fixes

* migrate conda packaging to rattler-build ([1123820](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/11238200d58bb46b99c4e8691681b5226337b4e3))
* return CSource2Server::Init signature ([6728585](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/6728585be3371932d406d620a02cef3909544c42))

## [2.18.2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.18.1...v2.18.2) (2026-10-05)


### Bug Fixes

* hoist shared prototypes and enums into top-level manifest arrays ([8d3e0ed](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/8d3e0edaff736dc635821d4d9982242ace9df961))
* minor fixes ([59563c5](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/59563c562ce06e70d1ea13cc91b25716344ce34f))
* replace callerHandle with activatorHandle ([a3d7d61](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/a3d7d61e2015e21c8338db56d97d98c1753a547d))
* signature OnClientDisconnect ([bd0a337](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/bd0a33733fe44dcfae4b6feb03e56d96277de0cb))
* signature SetEventPlayerController, GetSoundDuration ([ff55581](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/ff555816ff1ccd7d0f4d627fc59b570560c6a3ec))
* windows signatures ([efece3e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/efece3e9e9fe224867590e55eecc34151dfa7d78))

## [2.18.1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.18.0...v2.18.1) (2026-09-26)


### Bug Fixes

* mark hidden entities as dont_transmit to prevent client crash ([db26956](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/db26956c5e19840d4cc31a4e8aba1007120b5d77))
* update deps ([684885d](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/684885d04c815cb9990eeb07c6e78c55d2b8cf2a))

## [2.18.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.17.0...v2.18.0) (2026-09-25)


### Features

* add new methods ([b523bda](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/b523bda5e062ae7e2bded2ccf5bb1953ff264655))


### Bug Fixes

* offset `CBasePlayerPawn::CommitSuicide` ([9c8a122](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/9c8a122befe68bb1df49c03fa1375dcfe187cca8))
* update external `sourcesdk` ([18575ed](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/18575ed3422e9491ffd9f93ec1b05fa2236635a7))
* update signatures and offsets ([8df15c8](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/8df15c8afe22e8aa39334d41ce45b96ff10553fc))
* update sourcesdk ([8a66121](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/8a66121e947a1884c27b3e62e440ee0d2fc01c9c))
* update sourcesdk ([a1d8b6d](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/a1d8b6d6b2f646217f626719dd78cdcb4ce2c514))
* update sourcesdk ([8ebe6ff](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/8ebe6ffbc4ac5ce1c569b2cf33ced7d23da3a74a))
* update sourcesdk, entity output signatures ([12d459b](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/12d459b5688ef5d4872566cb17ab3663af2c692e))

## [2.17.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.16.2...v2.17.0) (2026-08-28)


### Features

* add translation file to build ([ef75fec](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/ef75fec834fb5508b39ae5eb0feda2318ac65256))

## [2.16.2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.16.1...v2.16.2) (2026-08-26)


### Bug Fixes

* add `SetConVarDefault` in manifest ([6ce9ddd](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/6ce9ddd433c389508c0a51facf14bb6ddc719040))
* update signature ([8f2b047](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/8f2b04777757a184f88a104d369440a2cc89fe87))

## [2.16.1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.16.0...v2.16.1) (2026-08-24)


### Bug Fixes

* remove error on missing resolver ([378d1b4](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/378d1b4e38b8acb3e5c0b09c28f171609e22bef5))

## [2.16.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.15.1...v2.16.0) (2026-08-23)


### Features

* add `OnSendNetMessage`/`OnSerializeMessage` listeners ([33cfedd](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/33cfeddbc967b49460cef74b3e629370584e0e7d))


### Bug Fixes

* add permission dependency for command registration ([87c2853](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/87c2853a7a79064a1c584f215543a07df43720b3))
* add translation dependency ([15319ad](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/15319ad34df146f124ec8a06daa20c58e7952dfa))
* add translation file to build ([23b9f84](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/23b9f84fb95a80aa639e229438476c609fd57ff7))
* add translations for menus ([317772c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/317772c426c7150bbe416de8af0a3aa8b390b054))
* build ([7441f2b](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/7441f2b7d5899b2103242ea4c35adab009a9f46e))
* event not copied for post hook when pre hook registered first ([86477ac](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/86477acb0312ba053e9fc7f2407c2df30333434d))
* invalid fire output hook ([e926fed](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/e926fed4592d16ef511db254aab70f761e54fb79))
* invalid param in teleport ([654906a](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/654906acd251a7cde11a0263f37068d7d07df46a))
* manifest and prevent passing null ptr to listeners ([f87daa8](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/f87daa8a21719dd803bb68f459d2a037d7a1b49b))
* rework localization a bit ([38f3744](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/38f37441052508885a971be6c874d00f5161c8dc))
* uncomment cs script fix ([35a1ec9](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/35a1ec95aa401fb63e7bd49a37ffb8c89141ba31))
* uncomment v8 fix ([8873e2d](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/8873e2d78b848884cd610fe4462e676df4868eab))

## [2.15.1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.15.0...v2.15.1) (2026-08-04)


### Bug Fixes

* add missing handle alias to classes ([b06c5b2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/b06c5b27660dd6166b6cc7fa6c3ae103ad33d4a5))

## [2.15.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.14.1...v2.15.0) (2026-08-02)


### Features

* show a just-spawned pawn for one tick before hiding it ([#125](https://github.com/untrustedmodders/plugify-plugin-s2sdk/issues/125)) ([7511fcf](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/7511fcf0cbe453b38ca9acda2c4440ab36aed155))


### Bug Fixes

* improve event lookup ([3b1785b](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/3b1785bc3260c3db2a5768edf902d249a381b779))
* lin build ([90b7709](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/90b7709800587a4d683f0e19051e8255bb949e57))
* small refactor ([619a8d5](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/619a8d596040747ec8ef856aedb6d3ab6662ca12))

## [2.14.1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.14.0...v2.14.1) (2026-08-02)


### Bug Fixes

* update sdk ([c9544d1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/c9544d1e2a6e04801b07330119f6b268d31e75cc))

## [2.14.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.13.0...v2.14.0) (2026-08-01)


### Features

* **claude:** add menus api ([651774b](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/651774bc7ee3d64d9752537db7f8a14dc49c5e81))


### Bug Fixes

* `SetClientName` ([03a04e1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/03a04e17315985359bece5756544a3968fca6878))
* add aliases to config and timer ids ([13346c6](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/13346c6218767f1af37340f3a1626a27eae46c46))
* add menu sounds (2) ([dac45d4](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/dac45d40c4030c0aad25d5d59e34ec2b3a741856))
* add setters for arrays ([a536e80](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/a536e80202693c5007d8f0affc7cb319732cc1f8))
* **claude:** add font class style ([45f6439](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/45f643966c0c22d66e42a15e6eee769d09ac671d))
* **claude:** add font style ([b7ac47a](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/b7ac47a9e38af624a5adca6279a828e08f0a9ed6))
* **claude:** add icons to buttons ([ec99dba](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/ec99dba738c39d9c93cc48d0fe13f9d044dbf917))
* **claude:** add icons to menus ([28e3b46](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/28e3b465743c83d29172022738207ed0b915f98c))
* **claude:** more menu improvements ([6d835c5](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/6d835c5a19562c6d57c3d26654b92087a450bba3))
* **claude:** more menu improvements ([71e63f6](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/71e63f695d291b3771b4cf49b73b324b0f84272e))
* **claude:** move pagination to settings ([6918dda](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/6918ddaedf18ceebd1fe16cfb5b260bb54927ae1))
* improve formatting ([22b59fe](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/22b59feed5a72044a6114f4d006ffe09cf08c612))
* issue with empty strings and _S_empty_rep due to static linkage for protobufs ([3d93b6d](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/3d93b6dd140732516d4d99ccc819612376f798c0))
* more menu improvements ([dd8dc77](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/dd8dc77f4feb960b487ddabd5e5515e6a3013efa))
* more menu improvements (2) ([84f6a24](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/84f6a2460aba658789944ac11dc4d0de73dab703))
* rename prev opt ([cbbadaa](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/cbbadaafe0fec590e4ba7ab0c94d52cbcfee6aa3))
* some improvements ([d90fdef](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/d90fdeff98ec1081a52b2ad9b0e4841c443dec24))
* some improvements (2) ([e8b1acb](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/e8b1acbcd4b97c57a6fa62a94543f5b2249f8465))
* some improvements (3) ([6c3d5b4](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/6c3d5b4211196022730d8f86afaf4bf9e0367c18))
* update `ResolveModule` signature ([fca3bd3](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/fca3bd3179277364172d0cca183eaa8fa96004b9))
* update menu methods ([48e8182](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/48e818267d4b82bb74e39b0c9cac6ea34635f9b6))
* update ScriptGetAddon on windows ([fb5b229](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/fb5b229182d3bb0af6607d80572ed2da5cb6507c))

## [2.13.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.12.1...v2.13.0) (2026-07-20)


### Features

* add `SetClientName` ([0bd5d1c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/0bd5d1c412cebef76a009ba69d88a8d0e6edb380))


### Bug Fixes

* add exluding option to gamedata refs ([8cef6e4](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/8cef6e403069475fabd0930e5515b72226065ae4))
* update multi addon manager ([586cbe2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/586cbe2fb09db972478442d5216634e71e01adce))

## [2.12.1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.12.0...v2.12.1) (2026-07-10)


### Bug Fixes

* update gamedata & sdk ([81699f4](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/81699f446189e5400b599375cd1cc4b9483c612a))
* update sdk ([b147c94](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/b147c94e8e95e9f0c20985bfeb076c34193afb4c))

## [2.12.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.11.1...v2.12.0) (2026-07-09)


### Features

* rename transmit methods ([45e2191](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/45e21919fc71c92467dec1965c6c0a4e8e2e7595))


### Bug Fixes

* add bitwise enum operators ([395395e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/395395ef502ea89bb608abceba0f3689ba6afbc3))
* add empty name checks ([011a008](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/011a008fb982a443b95843cca00a5c4cee855cae))
* build ([9821d41](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/9821d41a1687cfad8909351a1a3c61adb3be7867))
* build on linux ([d218064](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/d2180641aec9072a99bd0872538985f32b1c8292))
* compilation issues ([e282fd8](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/e282fd862c56fd7e65c7ae7cd5539ba796a3b9e2))
* compilation issues (2) ([bf15967](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/bf1596755804ea2eb42c3909528f249cda040d9d))
* improve performance of listeners ([6c9cf78](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/6c9cf78c99085b0a285877f42659a7794886f65e))
* improve performance of singletons and remove mutex from logger ([64f208e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/64f208ebb444ce71c3d891e8d17eb66dbff6eb0c))
* more improvements ([f42bf3f](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/f42bf3fd0f550a8073adea922e214abda623afb0))
* remove copy ctors ([51c2fc3](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/51c2fc35dc9b4e76f321ff31ff162b99f4bcf65e))
* remove hybrid vectors ([06c5971](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/06c597185540fb7b692eedb9056097ff24e7dd58))
* remove listeners ([e73d265](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/e73d2650548e8d54ff13e1c4b1ce5b0c4d7bc8b7))
* replace atomic flags by bools ([96b756d](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/96b756dd13896192f7b1743291b1a3c651dd2e86))
* replace warn ignore by plugin's macro ([ccfb288](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/ccfb28891bad0043082b03c94261b0e1719d7b3f))
* some issues with listeners ([f89b83f](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/f89b83f99e83e38c8c893b5e08294b0f87c81c6a))
* transmit crash client ([4c44a22](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4c44a229d325206553c3c85c7d837a3c94b16908))
* update deps ([aeb3ff8](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/aeb3ff86d18d8a018097226df62dc39e950feaf0))
* update hashers ([db24a23](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/db24a2364583f3e70d988a3e244c8d9f1cd744f1))
* update sdk ([971f207](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/971f207e406997e265f75d7878c223539d442321))

## [2.11.1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.11.0...v2.11.1) (2026-06-25)


### Bug Fixes

* redirect to server console when playerSlot &lt; 0 ([197f6e9](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/197f6e9dae8fb28e1a8e21bdf0b17fcd1b0ba5fb))

## [2.11.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.10.0...v2.11.0) (2026-06-14)


### Features

* add changeteam and fix switchteam ([9396798](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/939679845434ae2b30d0c36af8176a0b45f49e64))
* add method ChangeClientTeam ([6334e47](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/6334e47db8d4579d357b196d4594f827b880d9a3))
* add TransmitManager ([026f935](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/026f93513f7c61146cace7c25b9151335ecc3267))


### Bug Fixes

* name and check ([753fbb2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/753fbb21fc66b8aea46337ec4ff83f026e46d89b))
* remove set pawn team ([182870e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/182870ec2469447fd8bf1df35d0b7babc35da989))

## [2.10.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.9.1...v2.10.0) (2026-06-09)


### Features

* add IEntityListener hooks and new callback ([99fd5ea](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/99fd5ea7424ef6a7933e852997581d856aa04bfb))


### Bug Fixes

* add LoggingRareOptions_t to log ([b2b89a3](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/b2b89a3047f065465c64815ffb0c74e9732fb5ce))
* add more address wrappers ([5719208](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/5719208305a205cf6e32b3216e98937fe37d24f0))
* add more verbose warnings for gameconfigs ([6c2fc07](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/6c2fc078308f4156795f5190c54f488c2f5e936a))
* compilation fixes on windows ([6d53cb6](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/6d53cb60896819ba9c9e356ece2064ed66c481c2))
* cvar lookup ([0cdee82](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/0cdee82d4310611cb88d4aca42441068c8e86b38))
* disable tier0 stripping ([3bd5f08](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/3bd5f08e32dd931d052fdfc3e146a312b2cf2814))
* imrpove vtabledump on linux ([9cd271d](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/9cd271d28a6e0ec39ebd4debe82349594a913c34))
* make interface querys run first ([f32f914](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/f32f914cd75babe1273eb499a3dbcdb327035b88))
* make ref search by all occurrences ([25ba209](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/25ba209c0764b6b0d2d7a263654441196bf071a9))
* more improvements for MSVC ([c18a218](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/c18a218e1fff6b38c6b4626a32339698eba62927))
* more improvements of CAddress ([e7592d0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/e7592d0ab3b5c4dd0e663085f5a79b1e9aab66d8))
* more improvements of configs ([dcf6def](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/dcf6defdca2e94c224de02a192fff12c3f51a542))
* more refactor ([7604443](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/7604443ea2cfb35d94a03437b9bb2b81c0df5065))
* other improvements of gameconfigs ([eb50624](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/eb5062481d76235316a89b41b06d28dd1de29b85))
* remove par policy ([594fdfa](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/594fdfa174c77d2c112943454e874ae960a15dc6))
* replace some algo by ranges variant ([12fd028](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/12fd0280e4af7962e1aa8866480ea0e145c0b694))
* revert changes to segments back ([de5564e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/de5564e693e8c0ec7290a694385b6e8244fc41eb))
* revert ref search by all occurrences ([fc477af](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/fc477af6c7776792958457e105781331caa0f616))
* rework entity listener hook params ([36b28d4](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/36b28d409eb27b3ba2efcb73634e6141f12a1d5c))
* some addr lookup improvements ([4b9af09](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4b9af095a5b5022b7576facb731a10fb0437a656))
* some addr lookup improvements (2) ([e0eb90e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/e0eb90ee8a93e82cd2ec4778e10da2dad97d99d2))
* some compilation warnings on win ([0126033](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/012603326021ce5fbd67c9f0c46d59bb33e6c375))
* typo in formatter ([e67f004](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/e67f004a819561e7ecfd2a0fa6102c7042d61095))

## [2.9.1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.9.0...v2.9.1) (2026-05-31)


### Bug Fixes

* add semver constraints for deps ([cd60882](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/cd60882bed4363820d8c1c9957af648df026d5f0))
* implement EmitSoundToClient with CS2 EmitSound_t layout ([5dd70ee](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/5dd70ee597f63878022cd05ebf93e3e804e8f666))
* remove some old func ([e4302d6](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/e4302d66bf02a4938f972ff80f5b6c36e0402909))
* start use handle for EmitSoundToClient ([688d899](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/688d8990f88cdb42d0c3193be9615a51c47f0d1e))
* update for new polyhook ([aa35dc2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/aa35dc2358b5067a53ff392bf54af7ba8053ce3d))

## [2.9.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.8.3...v2.9.0) (2026-05-30)


### Features

* add module loader ([b2c8329](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/b2c8329ba3478043db3d47f84d62a4316e43ce7a))


### Bug Fixes

* add configs as plugify dep ([6f61d11](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/6f61d117511bec8d5f8df67e6b942be3b1af2d17))
* add zydis ([be4e5aa](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/be4e5aac1e41a6b58c3c95a27c335039081fe902))
* add zydis ([5a2017e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/5a2017e901b2de1424f546d96dc9f771bb046311))
* improve gameconfig ([4b2261c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4b2261c409d69e10662d43d11e12fc12df33372f))
* improve hooking manager ([19a0e76](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/19a0e76a2178418efcf2054c1950a9f5a5500220))
* improve listeners by adding profiler scopes ([489fa34](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/489fa34dd4a15302b6fedcfa39bfedd011bec817))
* linux issues ([2b02a1d](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/2b02a1d82d7d0193accf0d1e5b1c33ed1f06d2ed))
* module loading under different launchers ([316836e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/316836e3e8b981064ad14d52715a14e0219d3a32))
* moving configs to plugin methods ([0707398](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/07073983f1e16ee5fa831b3185352a3e829d2e46))
* other hook improvements ([498e727](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/498e7274327f9d1f21a9f4cf515cfde5b604d361))
* remove dep ([08487bb](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/08487bb49d8024517faaf8c6b6ca9958408044cb))
* remove dynlibutils code ([d6985e2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/d6985e258a6a080210c22131dcabf98f67f460dd))
* small path changes ([29cfff0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/29cfff08aee2dbbfae77e6e0880f4af94fc57ace))
* small refactor of listeners ([3606dc4](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/3606dc4271c38cd2dc5d97995e5804488f762613))
* some gcc warnings ([078321d](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/078321da9c1f97a08637bc7189c7fa933413aaa9))
* update polyhook ([86a7937](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/86a7937278350918c0e8cc84eaa110ace655f554))
* update schema ([1e08a87](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/1e08a87dde637b3b65449a23eca6f806a252f33f))

## [2.8.3](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.8.2...v2.8.3) (2026-05-25)


### Bug Fixes

* add scopes check ([8cbb919](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/8cbb919e179b077abe2a5ecc051b2b31da94090b))
* update for new sourcesdk ([e576178](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/e57617884c60d7f5d04427d4d5d30222b0f87dd1))

## [2.8.2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.8.1...v2.8.2) (2026-05-24)


### Bug Fixes

* update for new plugify ([f32a08c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/f32a08ce703197dd837170c23484c2ad81cb2802))

## [2.8.1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.8.0...v2.8.1) (2026-05-19)


### Bug Fixes

* `TerminateRound`, `BotNavIgnore`, `BotNavIgnorePatch` ([ebe6375](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/ebe637520b86a761e1a118acbc8c6bf4a6883a25))
* EmitSoundToClient to vscsript ([4b34219](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4b3421991f831cd5e8a857e0fd2c487de115ee63))
* remove compile warnings ([59146a2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/59146a2eadba6af8dd8d58bbad85a653622c9b5f))
* repair `CBasePlayerController::SetPawn` signature ([28fab47](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/28fab4764af554dfcb3952041532ad566ee4d8e9))
* update emit sound to client ([424aaeb](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/424aaeb737aafd4ddd54427c0af299286651e1fe))
* update methods in manifest ([6902908](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/690290868e4cf0ab55ad720c0bca3905b82d6226))
* update ResolveModule sigs and other addresses ([e28373d](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/e28373dfd34e624c4b45498ffd11f9bfb7155db5))

## [2.8.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.7.6...v2.8.0) (2026-04-23)


### Features

* update for new sourcesdk ([fb9e645](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/fb9e64513e4b80bba64caef482ac889f9aaf9d96))


### Bug Fixes

* typo in symbols ([0c3d8ae](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/0c3d8ae5fa0a1ceb84b6d212e586addb37ef4b4c))
* update linux gamedata ([d7fcaf2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/d7fcaf2896c892dd362dfdce036d53754bcc7efc))
* update network field detection ([d6cf843](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/d6cf8439448c0d44ecd7431ce9438b3f31c97507))
* update offsets ([37d145c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/37d145cf463199c5be8d91ea4920a77e52d7f839))
* update win sigs and lin build ([300f566](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/300f56673a3f5fed872b1a636576218bcb695f39))

## [2.7.6](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.7.5...v2.7.6) (2026-04-20)


### Bug Fixes

* force build ([40ca043](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/40ca04353591bfb01fb9f63c279c3d48c31da00b))

## [2.7.5](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.7.4...v2.7.5) (2026-04-20)


### Bug Fixes

* remove comments ([b6aa7e9](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/b6aa7e9736f26251a4c6c63ef7959a5decf5afb3))
* update readme ([d59923a](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/d59923a865758295c6425a774859ae93ec666420))

## [2.7.4](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.7.3...v2.7.4) (2026-04-19)


### Bug Fixes

* revert commented log ([fee302c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/fee302cf93fb02a4360339f0b938f0c0284e5730))

## [2.7.3](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.7.2...v2.7.3) (2026-04-19)


### Bug Fixes

* remove commented log ([251bc46](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/251bc46145234fd341762ebb88e951a59e895482))

## [2.7.2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.7.1...v2.7.2) (2026-04-19)


### Bug Fixes

* description `GetSchemaOffset` & `GetSchemaChainOffset` in manifest ([125b4a8](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/125b4a831e01309f52072bf42f38dfd30e5b9d72))
* recipient filter 64-bit readback + early return when no hooks ([#99](https://github.com/untrustedmodders/plugify-plugin-s2sdk/issues/99)) ([ea6029a](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/ea6029aeab91f1d34be0807358d0c5523026f86e))
* remove several patches from s2sdk ([cf56b5c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/cf56b5c67ecc76f79d0745011614cc1e50233cc4))
* support CUtlSymbolLarge in SetEntDataCString2 ([52927d4](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/52927d40d4c0f3d3490c326b304f0b95ae667b13))
* symbols for api hub ([5499f78](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/5499f78dd1d915d6a4590d92430c0ff8671b95e3))

## [2.7.1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.7.0...v2.7.1) (2026-03-19)


### Bug Fixes

* update TerminateRound ([011e8fc](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/011e8fc628e8c96dd22d139871c2b6d187b23b12))

## [2.7.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.6.0...v2.7.0) (2026-03-15)


### Features

* add CString methods for schema ([0066037](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/00660379f08b77d547e36918afae31e5ff9a245c))
* rework Get/Set for schema vector and add new methods ([61f1b2d](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/61f1b2df148f3f9b377df28c45ddc5353ad1724e))

## [2.6.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.5.1...v2.6.0) (2026-03-10)


### Features

* add schema entity handle push erase ([c0d8c22](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/c0d8c22689f727f0f60d6e7757a63606f0d49f97))

## [2.5.1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.5.0...v2.5.1) (2026-03-10)


### Bug Fixes

* rework logging severity ([b5632e2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/b5632e2e50395db57b54cc6d6dcd4b9ccd26bb57))

## [2.5.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.4.2...v2.5.0) (2026-03-10)


### Features

* add UserMessageRemoveAllRecipient export ([96aaa11](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/96aaa11f9011b81288bc0811a8924c57e5e2b841))


### Bug Fixes

* remove FreeEvent call in FireEventToClient ([fa92032](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/fa92032a0ac2e4d5af124a9e450c11edc7633c39))
* update plugify ([d4df211](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/d4df21104378160e3942fd5aec099cbdee0537b4))

## [2.4.2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.4.1...v2.4.2) (2026-02-26)


### Bug Fixes

* change `LoggingSystem_Log` with `LoggingSystem_LogDirect` ([f10dcb0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/f10dcb0fdc8bd7a48e82ed8cacc5d425d0ee9f53))
* rework SafeNetworkStateChanged for new invalid offset ([e089b6e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/e089b6e624a7c43fb7e25a5a38808ec3a56a8138))

## [2.4.1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.4.0...v2.4.1) (2026-02-25)


### Bug Fixes

* add offset methods ([6a9f6c6](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/6a9f6c6d0756c79c9a0676adc84d58e036557eda))
* collect base classes for schemas ([ba71450](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/ba71450d1b1712a45ef023988dd5e553db5bba3c))
* make invalid offset -1 ([4da9db4](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4da9db47d937d29a6122ad0a7affc8e78e2c15fb))
* move notify after change ([324b75e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/324b75e71cac4a6b9f6b7bc4a89a62a83d455841))
* prevent symbols to optimize from schema if unused ([85af6e5](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/85af6e5e54ca325bf733b05fe0b6079d83b5d0c6))
* remove SCHEMA_FIELD_POINTER ([14a75dc](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/14a75dc544230ad8e42da93ccf1e6d3467b60fd5))
* small typo ([045d306](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/045d306d8cf5b6148032f09349be5e3fa2c3cd4a))
* update CPlayerControllerComponent ([952ea8e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/952ea8e776b37feee58a4654cb93a0a08234e165))

## [2.4.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.29...v2.4.0) (2026-02-15)


### Features

* remove FindModule & FindInterface ([6adca06](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/6adca06c374e1df3b393445d36b88e8a6d2d457d))


### Bug Fixes

* add event listener `OnBuildGameSessionManifest` ([2dc5a35](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/2dc5a358c380314a74175ee780f808d3eedce179))
* add rcast ([4f706b6](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4f706b6571fbb49c4b06517ac0def8b3090c6bd5))
* add schema size validation ([03bdbe3](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/03bdbe3047ec56ad7240379058f365e1c7b62ad3))
* allow origin be null ([22c36f6](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/22c36f6d7d029788bc47659d3ac158be4a05bc0d))
* multi addon offset ([eaaab92](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/eaaab92075b381b56bfd2991c4f0db1c9f3aa027))
* precache ([e0cfad1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/e0cfad1b69cc538050f8190a4b655eaa8b37d50e))
* small refactor ([381faff](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/381faff96acb627300bffa2341b3afacc68eed90))
* some schema improvements ([b1f00eb](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/b1f00ebc0e6bffafd0392aea807185c9d06f8687))
* string parsing correction ([7b9a571](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/7b9a571400f2d757d1fa0408899c5d02886b753b))
* update formatters for MSVC ([525eae7](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/525eae73419377da6daa4e25f885cf116f5ba76c))
* update vfunc hooks for new polyhook ([8644ec3](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/8644ec347805f40506842052722a49aba5b266ab))
* use `CPrintChat` for `ReplyToCommand` color support ([2a9b978](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/2a9b9788caa723c438c6f7380036a9bd5f570afe))

## [2.3.29](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.28...v2.3.29) (2026-01-25)


### Bug Fixes

* multi addon manager ([5785851](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/578585157c3de5c0a3452f98a12883d498a6d354))
* update multi addon manager ([576dbb7](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/576dbb708d60fdb421c928e72f98222b2adb6a8f))
* update offsets ([be367ec](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/be367ec72be400807c59ff6dc0cd106170a844f6))
* update polyhook headers ([35ef4d2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/35ef4d26f6b73936c25bc7c830153f9a0a1d81a1))
* update utils for polyhook ([13774d2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/13774d26e8b4d3bd9a6a722d019770e25f7be189))

## [2.3.28](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.27...v2.3.28) (2026-01-24)


### Bug Fixes

* update config ([5ac6d7b](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/5ac6d7bcee32108b2052499cfcf3d2bd552add14))

## [2.3.27](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.26...v2.3.27) (2026-01-23)


### Bug Fixes

* revert cs2 macro for networktable ([4a8131c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4a8131c0d68efb29cb8f20cb3beb8a14a61d0d03))
* update offsets ([4bfd26d](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4bfd26d23df6cbcca214b748eab2261249be550c))
* user message crash ([e3f7704](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/e3f77049c03fd448b5e1ee6734502b3e67332f58))

## [2.3.26](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.25...v2.3.26) (2026-01-23)


### Bug Fixes

* replace `CKeyValues3Context` with new `CKV3Arena` & replace `networksystem` with `engine2` ([42ac962](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/42ac962135bcfb59fc0b76b4218249e5e65d8ead))
* update sdk ([a8f42f3](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/a8f42f3b1645e461b5333a4a60f0964f33b25c84))

## [2.3.25](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.24...v2.3.25) (2026-01-22)


### Bug Fixes

* add missing nested messages protobufs ([800f60f](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/800f60f86c2384bc677df9e9a9c7916f5ecdbedc))
* deadlock build issues ([0631854](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/063185402c7dfda054c35b35424dab95a41dd84a))
* deadlock build issues (2) ([8042ac9](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/8042ac9164e72c4331421d8e7748dc60c15c4c9f))
* temp disable addon manager for deadlock ([d3cf560](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/d3cf5605701696dfc8904a143d78210c2c67560f))
* update s2sdk ([d04c485](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/d04c4853e62513ad9785bda2fe303e65ffedbd98))
* update sdk ([61acbec](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/61acbecf71cad401b7ec4a71a99e73a63d0c8609))
* update sigs ([0e2b313](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/0e2b313f7a6fc773132bc6636298754611cf22f1))
* update syms ([ccb7681](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/ccb7681ce85ecbe74da14aee1a19e3d531f88a2d))

## [2.3.24](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.23...v2.3.24) (2026-01-16)


### Bug Fixes

* rework scope and setparent to vscript ([99b5b89](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/99b5b8925a1789a8da2141bbac239f4d6ff58d9b))
* update deps ([4cc5fc0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4cc5fc06ba7c6df2fcee6f95705e159630caeb7e))
* update sdk ([08e17e4](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/08e17e4f3b814e3d5224d6f6fa2ab4064973806e))

## [2.3.23](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.22...v2.3.23) (2026-01-11)


### Bug Fixes

* AcceptInput crash ([0fdfb74](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/0fdfb742d70b8d7b0ba6d58956fe5a2863397f11))
* add Invalid types for config datas ([a0dcf32](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/a0dcf32cb6387fc5e732056747269e2152647077))
* add new fixes ([85c5c4a](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/85c5c4ab08d847b2ae6a399581235f38bc81e6df))
* add new patches from cs2 fixes ([9bab1cb](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/9bab1cb571d39a7fb04b10675a3d0eb3314c7b91))
* some issue with vtables ([1d8520c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/1d8520c4def2ee2c6766216b76862dd21ee64838))

## [2.3.22](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.21...v2.3.22) (2026-01-07)


### Bug Fixes

* add address methods and motd fix ([1cfa877](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/1cfa877bf59cafe95cfe69fd7b1edf2b5a41fbf1))
* add null term for motd string ([5463a52](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/5463a52e7a218b09f9fa38d0d591690c492f121b))
* add reason enum to KickClient ([011cecb](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/011cecb4cf4e47d99b30a510905a525a7475af25))
* prevent player language from resetting on map change ([3ac8f05](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/3ac8f054d9c3d5c493cbf8f520748c0d48204f02))
* rework hscript params ([53fed5a](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/53fed5a0ff04fc6f7990f60c4b7ef7ddeeb5ca32))
* update sdk ([5b30b95](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/5b30b957acc0250e8c9387322e2083bb378b96a1))

## [2.3.21](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.20...v2.3.21) (2026-01-03)


### Bug Fixes

* add build type to configure step ([1e2445b](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/1e2445b921ed7aea39c72165d4b23af5b197ec29))
* add GetEventPlayerSlot/SetEventPlayerSlot ([efdedc3](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/efdedc31e266c177788665eb34933462de885b20))
* win build ([6e3ff4a](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/6e3ff4ae3af3ba88ed968bec3e57f03e5f1e5d94))

## [2.3.20](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.19...v2.3.20) (2025-12-30)


### Bug Fixes

* more fixes ([34d4714](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/34d47146a79da55910cfc06528240c5c9ccb322d))

## [2.3.19](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.18...v2.3.19) (2025-12-30)


### Bug Fixes

* add schema colors getter/setter and replace all unsafe casr by std::bit_cast ([8a35f61](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/8a35f61d13d402058661f3189096a8b59e6d61f8))
* update manifest with set set schema methods ([801e7df](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/801e7dff57f7331eb2863381183d991ac75a7ebd))

## [2.3.18](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.17...v2.3.18) (2025-12-29)


### Bug Fixes

* add color for schema ([d65c7bf](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/d65c7bf7f53d1bafea564b4d6fae4015f04c2bcb))
* add lookup methods for configs ([c2864ba](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/c2864bad520442c17c70c3291339ed44829b4d05))
* rework color to vec4 ([cc4192d](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/cc4192dd082be11b0427ecfb359bf2e9f629c989))
* rework color to vec4 (2) ([fd41b20](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/fd41b20a3544d8354f60b546592dbb3767c8264d))
* SetEntityParent rework ([957d0e9](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/957d0e9c0627d5d7a311a9d4ec26d6b1b8e2e9df))
* update manifest ([46ada4f](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/46ada4fd2f4d4358fbe8092bf8d4c144426a1e56))

## [2.3.17](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.16...v2.3.17) (2025-12-27)


### Bug Fixes

* win build ([133d94e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/133d94eb79867fe017661be09bf056e6b0319629))

## [2.3.16](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.15...v2.3.16) (2025-12-27)


### Bug Fixes

* add FixFlashAlertMessage parameter ([315dc52](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/315dc52bf54a8d6d2ce6e59df2ff3047c478e380))

## [2.3.15](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.14...v2.3.15) (2025-12-26)


### Bug Fixes

* add cvar/command getters ([348349c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/348349ced888b1377ea5a1ae67bc2a66ceb29fdf))
* update AcceptInput sig ([f6045fb](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/f6045fbca5c391410d5bb52b5e6240cf2d3b6b34))

## [2.3.14](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.13...v2.3.14) (2025-12-25)


### Bug Fixes

* add nulltermination to schema strings ([72f4e4d](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/72f4e4db5b2d5eeb4590fbff296719b3868ac0dd))

## [2.3.13](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.12...v2.3.13) (2025-12-23)


### Bug Fixes

* m_pButtonStates crash ([050bb8f](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/050bb8f299ff56eeb2168cefbe1c806b53a8d9b4))
* refactor atomic category handling in schema ([dc8299a](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/dc8299a4f1bda15236b387c01c7f621b1e12096a))

## [2.3.12](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.11...v2.3.12) (2025-12-13)


### Bug Fixes

* add unsafe view ([7bb0cf9](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/7bb0cf9498ab1306e9b513c2ae6adc1fabbcb504))
* update plugify ([7b015ef](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/7b015ef694e306b1f026fe9b927ed1320c0a678b))
* update plugify ([c37a19e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/c37a19e93e219fec0b0cf8d23fb9d8cf45cf4be7))
* update sdk ([659c97c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/659c97c7c99838a93cf4218be49d1624753691cb))

## [2.3.11](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.10...v2.3.11) (2025-12-03)


### Bug Fixes

* add entity iteration with handles ([96cda9c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/96cda9cac0885fc38d0dbf222510c475b0feb768))
* add missing methods in manifest ([a893855](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/a893855dda85666cc81fe0f6f326042fe4972eed))
* move kv3 class to kv3 group ([aa2f701](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/aa2f70110e7b147d326c3a696dcdbb52516f6e23))
* pass nullptr on invalid vec3's ([5a1dd0d](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/5a1dd0daf71307e498780c6cb91714645660f105))
* remove GetConcreteEntityListPointer, add GetPrev and GetNext ([788c13f](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/788c13fce8895c70d807800b29b22ad500160205))
* rework EventManager ([088dff0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/088dff01090de6058ae3c3d8c49db077a550d5bc))
* typo in manifest classes ([b3d363b](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/b3d363b75b41aae00256eaf67269d8d5b86f5169))
* update manifest ([7817294](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/7817294f6789e0eba05d8360b1cda3e93113c329))

## [2.3.10](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.9...v2.3.10) (2025-12-02)


### Bug Fixes

* add class wrappers ([3f01ac2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/3f01ac23df5d1d8bd9472b87deb3b8e2e52a3db0))
* rename kv methods ([4fb4ceb](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4fb4ceb99ea20026c60b606cb9d294dd8e553c7c))

## [2.3.9](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.8...v2.3.9) (2025-12-01)


### Bug Fixes

* add event info validation ([9347087](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/9347087a31b0b0f428603fcb3fc71ff6b49943ce))
* add newline to console message output ([5cc8a75](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/5cc8a75bd2f7070c015800fb1cb628e89b10d8bf))
* add OnServerCheckTransmit listener ([77a0503](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/77a0503238dd193d8a37dcffb120513db67411d8))
* add transmit functions ([cf4731e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/cf4731e562a07f7a34413395f3b33508fece6de6))
* manifest teleport types ([588febb](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/588febbff89264b98c182da9cad602791e8e5ac6))
* some comp warnings ([578c493](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/578c49369095e72e78665aae1778c72f5509cc3f))
* typo in notify ([dfc2b7d](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/dfc2b7dd5a42086e8a9e2ca12041a56346509ef0))
* typo in notify ([f7858d7](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/f7858d7132fecaa41f644bf7a04cc27aeada9dd5))
* update notify ([538db2f](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/538db2fdcb23fe78200e17a222b838e145cbd68b))

## [2.3.8](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.7...v2.3.8) (2025-11-14)


### Bug Fixes

* enable MAMBA_NO_LOW_SPEED_LIMIT ([764fdb7](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/764fdb7a8881b4ebc922554a234b19583eb72af9))

## [2.3.7](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.6...v2.3.7) (2025-11-14)


### Bug Fixes

* windows build ([236bb7d](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/236bb7d3cc6d4e514d433222859560d544e9054a))

## [2.3.6](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.5...v2.3.6) (2025-11-14)


### Bug Fixes

* improve notify with multiline ([1cec3c1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/1cec3c1f31d134dc4b81c09d4e80a84e651e32c0))
* new release ([c1dd2ea](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/c1dd2ea02ea000fb202843e16eccdf036ea4759f))
* unload issue ([1ffe0ff](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/1ffe0ff3178485fffbed3a7a1461335dc1c6b1dc))
* update sdk ([963e97e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/963e97ee23a7629d0f6fc0b00ce65c704b6af87d))
* update sdk after new update ([d2cab00](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/d2cab00eb1f4680d1b0ad59b5cb1bf75eb5b7ae8))

## [2.3.5](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.4...v2.3.5) (2025-11-06)


### Bug Fixes

* replace checker ([0479e0a](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/0479e0a2d4299f5cb2d0dee5b3e848568e26d446))
* update discord notify design ([9eec010](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/9eec010d636c4671f78ca4e1f6588faccb45a3a3))

## [2.3.4](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.3...v2.3.4) (2025-11-04)


### Bug Fixes

* crash on unload (2) ([dd9cf62](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/dd9cf62007387719705ca358689e5d0d53ee20a4))

## [2.3.3](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.2...v2.3.3) (2025-11-03)


### Bug Fixes

* add formatter for VScript binding ([da1bf98](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/da1bf9866acc9607f9663bb61411fe95aae75161))
* crash on quit ([b139c35](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/b139c35bcea0732ccb5274d0f706d3fda0a8d936))
* crash on unload ([39f6ba1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/39f6ba166d8a009676bd58e6052a2e4ac3372531))
* CUtlVector synt formatting ([e2e3833](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/e2e383330071a6b0e6c901bc492bd04d4a98d44d))
* refactor of globals and more improvements ([2727315](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/2727315b16b3d469d68939519b938d0161f29e30))
* remove OverrideFriction ([1999693](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/19996935c989f2e1e6b34cf8b63c285d72f95ab4))
* rework ProcessTargetString ([5803f41](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/5803f4159521eb817b24d98bdbd296bd163751b6))
* small refactor ([1d3d25a](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/1d3d25ac2961eba4df6acd63eb0d484b82ea15e1))

## [2.3.2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.1...v2.3.2) (2025-10-31)


### Bug Fixes

* windows build ([a9a8730](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/a9a87304671e2bf3fb319d58076623b337947c72))
* windows build on older compilers ([6e7cb1b](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/6e7cb1bdab4e393380415dcde3cbd32fad871e17))

## [2.3.1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.3.0...v2.3.1) (2025-10-31)


### Bug Fixes

* update sdk ([4272b09](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4272b09d97bd776950a73f6626be356d6fcd3379))

## [2.3.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.2.1...v2.3.0) (2025-10-31)


### Features

* add Vscript raw functions support ([c762f17](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/c762f1732bf8b3e07dce3edc6639819847120618))
* massive game config rework ([926c6e2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/926c6e2ec2e21fda9a61bb5b4bc1af7e1ccc66e6))


### Bug Fixes

* `TeleportClient` param types and desc ([d1a6964](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/d1a69642f130f519324366f5a221d320938c9f1b))
* `TeleportEntity` type and desc ([57959a6](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/57959a664b210b5e6ec67be2f3d8ff59bfcb8b82))
* add `ReplyToCommand` in manifest ([31e1b95](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/31e1b95292a6b0bc57b8951b84383b99e179c37c))
* add exported symbols ([b3e4031](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/b3e4031be8c02bd86ec18e3640d1739a5479cd47))
* add GetWeaponItemDefinitionByName ([3d3b7ac](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/3d3b7ac02dd8394c1ac86480fee44cf797acea14))
* add kv3 ([17aa4d9](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/17aa4d9092e433083d7ea46812b9093283b701cf))
* add more vscript methods and refactor ([91fe3ff](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/91fe3ff675626d39b8be9002eefce662b6bcb730))
* add trace, debug & math functions from vscript ([f949293](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/f9492934af88f7213a5539951e57513e22a7916f))
* cvar callbacks ([1d9a7bb](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/1d9a7bb4c9eaa95183233416086c261b86b716c7))
* HookConVarChange ([25ea762](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/25ea76258b0fcafbea63245d288b4b28abea7bc4))
* improve clients and entities ([b99d253](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/b99d253038e39601992c096a4bd3f5f85103686e))
* initial changes related to new spawn system ([d50e889](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/d50e8894b0aa35612c4d4c4f5a84b76ff38e8f93))
* replace some functions by VScript equivalents ([0a7cb13](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/0a7cb13087e09d77b1f65edbac53bc0c85b669a1))
* replace some functions by VScript equivalents (2) ([65efeee](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/65efeeed2b83d9cddd2d2168d1fbb6c6b8b7baff))
* revert CreateEntityByName ([4264c58](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4264c582c8ebcb286963506436d28ccf16042d4e))
* rework cvar callbacks ([00c491a](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/00c491a79d7786ab687f82ed4bebe55a76bb8cc0))
* rework ServerCommandEx ([d187235](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/d1872353830abfc4ae19dccd0d9b278639a062bd))
* signature `CCSPlayer_WeaponServices::RemoveItem` ([2fe7e9e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/2fe7e9ecbe446bae2161be13a942c4593c6e26c2))
* small fixes ([d7722f6](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/d7722f6382434ca0ab6f0986ccf4af4626be3f48))
* small fixes (2) ([23fc5fe](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/23fc5fe2426d7c46a0d421cfab816b1ef1bf8ee6))
* some fixes on linux ([f70f4fa](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/f70f4fae96981c2d0fbfe4ba268b6f2caa59d49c))
* some improvements ([ee27fab](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/ee27fabbc13cb91c6838fa8c51fcc64e15a0595c))
* update `GetCSWeaponDataFromKey` signature ([e1cc3f5](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/e1cc3f5c23ed59d2aeed5da8e9ec07369fcf3fff))
* update client methods ([a905a06](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/a905a069b6bc18b7622b398769bd37ce53f3229d))
* update client methods (2) ([c0d4a98](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/c0d4a98061170f6165107179454569892d34d5dc))
* update deps ([1bf4f1e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/1bf4f1e143993fd29c3633e4f9d594b1b466be72))
* update deps ([2598ec4](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/2598ec44df15d867420366e7907d1ec44e3998a1))
* update gamedata ([bb80121](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/bb80121cd33d8ae400c8417695df7b05930ed875))
* update manifest ([7e19572](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/7e19572e18d4a0f26ece936bc0b59286006a9049))
* update some code to string_view ([c97f497](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/c97f4979d21b3ad28611dd10f5d77d312da3a5f6))
* windows build ([15e2339](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/15e23393577614deb2634fdbfe02093b6f4ae9d2))

## [2.2.1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.2.0...v2.2.1) (2025-10-21)


### Bug Fixes

* windows build ([18a5209](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/18a520905c01116f2aaea6b7b7c499201ab9bb25))

## [2.2.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.1.2...v2.2.0) (2025-10-21)


### Features

* update thread safety ([551a0d3](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/551a0d31267666ea97f0ae782c8ee1a775cbf2f5))


### Bug Fixes

* add lldb debug script for schemas ([04e0799](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/04e07994ad3152cb2c5897591c5ef423049bea5a))
* add lldb init file ([e86b9bf](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/e86b9bf7e31b61b1e7804b884ca7d3d273236725))
* add more game formatters for LLDB ([3dd4961](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/3dd4961adff79e584961bd96f181b37ab7712ae8))
* add Severity operator ([df22698](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/df22698c8ceb7bda2fe94676f43a71042298c26e))
* cvar improvements ([1b943f9](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/1b943f94cc93d3b25571ee3d3f27421ffef7d96b))
* enable debug logger ([02ef163](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/02ef16336a0f0b99bd51befaf56d5dfa1fe562b7))
* lldb 2nd script revert ([db69965](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/db699655408ee25a7c33ce824088068a8ec098b7))
* maps case ins comparator ([1837805](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/18378058d79ea3baef3f7743a09049d0c0e17a6a))
* more thread safety rework ([ed310b2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/ed310b2fa86a8e58ec4364a7849aa191cc4d2a1c))
* move schema to flat_maps and remove hashes ([0cf3854](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/0cf385457779a0315e051fbcc891518885cd749d))
* remove LoggingRareOptions_t ([683eb4a](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/683eb4a4eefde82598bd35860ed398957be7a2ae))
* rework schemas ([ec2599a](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/ec2599aca9e7b8c9854dd5569ef43b6eda016547))
* schema remove old code ([15dab23](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/15dab231bff56e0f859f7baf945a74b457da6db4))
* some build issues ([7617b69](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/7617b694c6f350b8243360c229ecee298d566ab1))
* some manager rework with containers ([61e7c2c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/61e7c2ca93aa5af5884075d036613e17d0b7068f))
* some manager rework with containers ([f221f94](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/f221f94bd90624b3a84fa6fc752e64bb9fbe9813))
* some manager rework with containers ([ab39ddd](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/ab39dddbdbe7a90ce8558d8d50b5339c87f17779))
* some refactor ([b737efb](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/b737efbf0b74e99570f24d6eba45263a37e9f1cd))
* update enum `GearSlot` ([e57f83b](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/e57f83bc8626cd3ac17cdf700264b3a0a58fc54e))
* update string ([a94da28](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/a94da28a90763298bb1adb620bc6483b444f491d))
* update SwitchTeam sig ([746658f](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/746658faea74606a9d4dda707c27d3a1e465447c))

## [2.1.2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.1.1...v2.1.2) (2025-10-15)


### Bug Fixes

* windows build ([0e54c87](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/0e54c8755a65dba03a4bf9500321279565361b6b))

## [2.1.1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.1.0...v2.1.1) (2025-10-15)


### Bug Fixes

* `GearSlot` ([3ab38ef](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/3ab38efbcce3eea785834aad8dce486423b1206c))
* `m_bGameRestart` for TerminateRound ([0c09579](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/0c09579f4de6bfef0020168a192327413272363c))
* add AutoExecConfig ([30476e1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/30476e1e6653835c4650762edece90ad050d8758))
* add missing type ([f0b88cf](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/f0b88cfec99b450177aa19d40e3ab13aa3e79617))
* add more methods to clients and entities ([fd53953](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/fd53953000a6c35f6f1ed01bd96d257aef8006f6))
* add new methods to manifests ([0dfb9f7](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/0dfb9f7ea5754029206d92af0af0ec83a7a7c3e9))
* add ReplyToCommand ([6fac901](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/6fac90131d246febaa98502c2c328d9c1a7938bb))
* add terminate round listener ([1cf38ec](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/1cf38eccd88bbd67bac09e08404d93bcd655d760))
* Added show_survival_respawn_status workaround ([7ccaae6](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/7ccaae6b609dc99ae3199b1988fa5a92d3a644f8))
* change DECLARE_SCHEMA_CLASS ([901cd79](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/901cd79118511072187f7e716b5b309acaf8e724))
* fix enum to string for cpp types ([e7028ac](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/e7028ac8a8f287e21b5f2d326c9dcf15732d1db0))
* fix zm test ([773897a](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/773897a160e6fa44e7543c77b1b51df03783e4af))
* improve hasher for schema ([4a1ac91](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4a1ac914ddb985117b9c6104b0a62274ba04ecdc))
* linux build ([f04eaed](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/f04eaed2736e940362ea59d01f748d6ad8149680))
* linux crash ([ea719ae](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/ea719ae0a43bcd3e4adee3cdb7d78ebf9701f86d))
* more fixes for zm ([af2dc5e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/af2dc5e53090fb51fbc112de1c237c7032cdf121))
* more refactor ([1ef0769](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/1ef0769ac247bb69d17e164c34b5de6ace8bdef7))
* more refactor ([739564c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/739564cfe651e731947edf1f962e8b3be235e39b))
* more string_view refactor ([811d8f2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/811d8f2cebc939fe72393a9b9e33b5860879a464))
* new methods ([1945e47](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/1945e47dba39ac6fe217c8bf1fdc9a2d790a446c))
* refactor ([fe1a719](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/fe1a7195f8b936f787f0c4d34dc9328f30b1f501))
* refactor cvars ([a77b873](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/a77b873121d09570f905317d6c2e693370de8a45))
* refactor schema ([bb6f734](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/bb6f7345d2760f589bc3fca46c0fd58237a86a2f))
* remove some testing assets from addons ([55e4200](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/55e42007e25cf0216c3c4b178e036f3e5fa4b1b9))
* remove some utils ([92556b1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/92556b162a38d98d72e42bb2300e39dca96068e6))
* replace PostEventAbstract by CNetMessage ([52d6e25](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/52d6e25a01cb54dadfb42eadcfa44bb9ea11cd1b))
* revert multi addon ([56068ff](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/56068ff52825bff563d61f8d12eaff01a403d3a2))
* rework game path ([c2f4f97](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/c2f4f972593cf755e6dd9d6849072ac3eee0c67c))
* rework logger ([fc260e1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/fc260e1a75609758f9800fc9a65fedd687ffe7ee))
* rework precache ([9948a7c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/9948a7c0b6685f2535a8ff6c8eb1bf044edcacb0))
* rework SwitchClientTeam ([773fcd6](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/773fcd62d3d2d18149ae4e86d009de9039a4b076))
* small cmake refactor of macro ([e95fc56](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/e95fc562af16aa6493f311b45e1b9dd4455c977b))
* small refactor ([fc6769a](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/fc6769a1c42c86a305b41bd979403c27daf0434c))
* small refactor ([ea79ab6](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/ea79ab60e830ab87c4e77b96ac01fd4e0d3bcf6f))
* some vote update ([4ab9d14](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4ab9d1468fd209fc23169dc59e53d81fa257e909))
* typo ([65ca3d0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/65ca3d03ee50a7c9be82ab790596dcb1b2778b33))
* update controller & pawn offsets ([c655406](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/c65540641e485524932b0b1d4356d28c278c9ee9))
* update hook api ([2e4a88b](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/2e4a88b75a91892872e19c3e0a2e86b759119d49))
* update manifest, add for gamedata new signatures, update external libs ([dc252fb](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/dc252fb043bdd170a03fbfbef08f8c44e628e411))
* update offsets ([596fd86](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/596fd867afcf9ab2b320202c562d86f427f9f817))
* update offsets and move some vtables to offset section ([dcef04f](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/dcef04f99fe95c218ed4175c3591306535579713))
* update sdk ([0a0d6ea](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/0a0d6ea7dc0e3be170f220718221d2b17e2d1c08))
* update sdk ([c5766fa](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/c5766faa4b24727718f938c767a27712b95c26e4))
* update SetModel sig ([c3cc381](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/c3cc3811f2bf3ff872f86e400c8bba394ceead8d))
* update sigs ([a4f1cde](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/a4f1cde59d9f0a4317b3f7cc92923030516dff53))
* update zm ([5ee304f](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/5ee304fbdb4200f77b439426a74882d6a9e62aa2))
* use atomics on counter ([f1a2d2c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/f1a2d2ce19ba204cf93bcabf8be3a2bdd8254a1b))
* wrong assembly load ([f45a70f](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/f45a70fc919be02cfce509879da5484307b8ea51))

## [2.1.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.0.3...v2.1.0) (2025-10-06)


### Features

* add v8 support to plugify ([b9e9268](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/b9e92680d12ddebcbe612910a5c030109dd0f243))


### Bug Fixes

* AccountId type ([37d05b3](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/37d05b39e1582fbd127a0fbb69437826d14bf1cb))
* add `ConCommandManager::AddValveCommand` logging ([63a4993](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/63a4993c31dcbd6e88234198b66c2a805b85d902))
* add linux addresses ([b70f232](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/b70f2329ebd5a93668ae3d888ce1e248e599826b))
* add v8 ([4d43d58](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4d43d58177c1c0f3bee9ec6e1fc2a08d928fd4b1))
* improve san and debug symbols on windows ([9241e5c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/9241e5ce5e6aca9f7f596b5277cc594eb95d80cd))
* isolate hook on linux ([4328e82](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4328e82451c3b7ec3a7c4a67977e5dc160f2e329))
* rework dispatch spawn ([55d305a](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/55d305a035107f677339a5256bb47ff15681f959))
* update `GetWeaponCategory` and `GetWeaponGearSlot` enum's ([e6761ca](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/e6761ca7ea79c7e178f4df2233440055cf2388a2))
* update callback `OnClientAuthenticated` ([4b1eb52](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4b1eb52ba152c70e1d2e784177e7f162dde89ed6))
* update configs ([316d45b](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/316d45bbe6fd03eb58ba30ac27d69a4788bfa3df))
* update method `GetClientAccountId` and add new method `GetClientSteamID64` ([d339101](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/d33910118c9d33c8e1b15328537f28d69b8b5fe3))
* update sigs for point script on linux ([cd1198c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/cd1198c56117842c91db5bce9e437eb796eb9390))

## [2.0.3](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.0.2...v2.0.3) (2025-09-30)


### Bug Fixes

* add method info ([079901e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/079901e42479a013349de9ba390510dd329e4172))
* add new score methods ([c91a322](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/c91a3225ecba0f5098d88805423760531372b15c))
* disable string fix for now ([ebbeb4f](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/ebbeb4ff0f662968384f2614183afd063374b18e))
* update case_insensitive_equal ([310df34](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/310df344cf89d2bc3b18b6b780f662d3482aad0c))

## [2.0.2](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.0.1...v2.0.2) (2025-09-28)


### Bug Fixes

* remove dev files ([e6d7fe5](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/e6d7fe5abb265c52d1118e547dcd587b1ea571b5))

## [2.0.1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v2.0.0...v2.0.1) (2025-09-27)


### Bug Fixes

* specify lib extension to avoid other files ([2a24d24](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/2a24d24db8f7bf015c47cfdea3a3b72571619558))

## [2.0.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v1.5.1...v2.0.0) (2025-09-27)


### ⚠ BREAKING CHANGES

* bump for new plugify

### Features

* bump for new plugify ([1be5782](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/1be57829df1d8314133a396348cf7ad50ec63368))
* update sdk ([f1a6e6d](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/f1a6e6dc4f2874825d8b85f653c7a492786f3b6c))


### Bug Fixes

* add cvar query features + client's language and os ([add3e56](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/add3e5677d7ad651b26aef4856cf58f6e504bc6b))
* add logging to pb ([7e8a11f](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/7e8a11f52e583eab121aa0d0a62827a3ae110d4f))
* add missing build macros without prefix ([c7b9b4e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/c7b9b4e516099c546a1e29eff093ab353434de4a))
* add new line to log ([7fb752c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/7fb752c0e6a702fcb227061129aba01f920f5d14))
* add new method `GetServerLanguage` ([5d88855](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/5d88855fb38bebf9050db31a6bbf9beb9277f6f4))
* another hook rework ([ca0ad44](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/ca0ad44d86707fc48bc93138a34158fca5d74b96))
* build ([94db942](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/94db942c254dbc9edcfecadec72cb501e9ccd066))
* build issue ([4fcebbe](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4fcebbecb9de3725b334558904d85d7c32bac5af))
* change some client method names ([231905b](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/231905b82a4ce3c485566eda9772385d4451153d))
* changed type of 'name' and 'value' (CvarValueCallback) from int32 to string ([c365a71](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/c365a71e65670076e609a5747b99e96bfc441eed))
* correct include directive syntax ([34a54c9](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/34a54c9de9718fa57775940d5c2fdca3a9deca96))
* enable warnings ([918bb9e](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/918bb9ee4f0f13b1487b9ff6af1e62f50311e794))
* gameconfig loading ([c9fe1d4](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/c9fe1d40c8dbfd1ec1005cb325fc2b321384eb17))
* hook for cvar respond ([9c6a7c7](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/9c6a7c75372332199853e98e6e2704557564d59c))
* make data as array for cvar query ([3488009](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/3488009bc62a7fe21eacd52d1531cc89338bbbd5))
* remove mutexes ([74a4af6](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/74a4af60b74b5a19a4c8336a42404b3935c6cb48))
* replace hook ([34bf332](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/34bf332bb2c3fe035be0f1adfda9265c0954eac4))
* replace PostEventAbstract by Send ([4a91994](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/4a9199471525ba0cad584f5883743065148d3758))
* respond hook ([6dd4706](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/6dd4706e4e1eece13b177801d0a274324783d578))
* small refactor ([a3122fa](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/a3122fa26edb6e9b074953ed29db7a3a108c1b02))
* some fixes for hooks ([502670b](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/502670b6585d64b8147131afd75821ef7790a88a))
* uncomment vote ([2cc5a7d](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/2cc5a7d893521953c40332e00319101f906326d5))
* update export symbols ([195ba8b](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/195ba8bba8ec5f96a481df19062fc8b970bdd1ff))
* update hook ([d580f77](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/d580f776766933df019c08ec086d9a9d39f0ff49))
* update plugify ([10a0ce1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/10a0ce174a10f79f91ee3b05105b573041491a0d))
* updating `ResultType` structure ([b2731b6](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/b2731b651b015f2de62ddf442386ecdf33a93b28))

## [1.5.1](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v1.5.0...v1.5.1) (2025-09-17)


### Bug Fixes

* **Logger:** include `shared_mutex` header ([b1952af](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/b1952af9f57d5c0bc9113119dcfeaa0f6c709fb3))

## [1.5.0](https://github.com/untrustedmodders/plugify-plugin-s2sdk/compare/v1.4.2...v1.5.0) (2025-09-17)


### Features

* **User message:** add `UserMessageAddRecipient` & `UserMessageAddAllPlayers` methods ([d65c60a](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/d65c60a012b80878b9448d2a12175771a83dff4c))


### Bug Fixes

* **`UserMessage`:** update consturctor ([bf80308](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/bf80308c1d744f3f7b38313044609eade2358564))
* add `CCSPlayer_WeaponServices::Weapon_Equip` signature ([f420d1c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/f420d1c8da83fad4d1893021b5f4ef626e3067ed))
* add conda recipe ([30fb5d9](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/30fb5d93d8d296440abc9170597092f2b16e9344))
* add map end and server started ([9fb88c4](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/9fb88c46d9baafc0b41af60a323236d728eaae10))
* add missing mutex to timer system ([ccf0b0c](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/ccf0b0c55850a42b71604eb3fe306bd84a6a156a))
* add new virtual functions & update gamedata ([32a688f](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/32a688f5618a55571dffdf53d915e6204875dbc2))
* linux build ([9d8b715](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/9d8b715552b20b9dd9680ecd634c058b7e40af4a))
* linux related ([b27f660](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/b27f660e2ef4450a70636ed2c76949f2d34c18ba))
* more cleanup ([5c7bdd7](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/5c7bdd7a0a8ee747bbc9a5471f2ad0e858f05f10))
* remove modules ([44e1179](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/44e11794ad40caec3fcbdefebd10589dc26f9080))
* remove multi addons ([6b2c397](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/6b2c397cba6f89562b676ebd1cbf5f1490bfc71f))
* update `gamedata` & `external/sourcesdk` ([b1580a8](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/b1580a83c05eaa347f397e354b7efba30baf5ad2))
* update clang format ([db71c4f](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/db71c4f85aec5afe98e55cdf5ee34026730acf18))
* update deps ([bf71e92](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/bf71e9263824b87f6b29e3d1e348ebea16f59616))
* update deps ([d978336](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/d978336d03068c8a92c4f4fc27feb0c57922e281))
* update deps ([acb4d81](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/acb4d819f946b36c200d7e885648dd04f4355d5f))
* update schema ([082791b](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/082791b8a497380250132ddc49b658433eeb9d80))
* update schema ([d52d504](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/d52d50411960ff2e51c23fec9431b07897854f2f))
* update submodules and api ([c424816](https://github.com/untrustedmodders/plugify-plugin-s2sdk/commit/c424816765cb4ccd76b92bb2b3e4ec8f9a173f45))

## [1.4.2](https://github.com/untrustedmodders/plugify-source-2/compare/v1.4.1...v1.4.2) (2025-09-01)


### Bug Fixes

* **`CNetworkGameServer`:** comment unhooks ([20f955d](https://github.com/untrustedmodders/plugify-source-2/commit/20f955d914eea805e0f616d507996759a34f5535))
* bug with schema ([70459ac](https://github.com/untrustedmodders/plugify-source-2/commit/70459acebff4e35d19f4d8c4438fcf309925c746))
* schema again ([90082a5](https://github.com/untrustedmodders/plugify-source-2/commit/90082a52c735944b4120a83a9b650b9ef8c86eb7))
* schema again ([8905d56](https://github.com/untrustedmodders/plugify-source-2/commit/8905d56b1400132351ee4c3179a433ed4cc411de))
* **Source SDK:** update submodule to compile user messages ([4c9c2c4](https://github.com/untrustedmodders/plugify-source-2/commit/4c9c2c414f1aa4655024c68324639e5eaa4f78df))
* update manifest ([d968a08](https://github.com/untrustedmodders/plugify-source-2/commit/d968a086bbf1387bfdd64b236acf3665aa597a29))

## [1.4.1](https://github.com/untrustedmodders/plugify-source-2/compare/v1.4.0...v1.4.1) (2025-08-18)


### Bug Fixes

* **gamedata:** update `CBasePlayerController_SetPawn` signature ([3b83bf5](https://github.com/untrustedmodders/plugify-source-2/commit/3b83bf50f02496ed416b6fc6a5a27bfaf23e39f8))

## [1.4.0](https://github.com/untrustedmodders/plugify-source-2/compare/v1.3.9...v1.4.0) (2025-08-17)


### Features

* **Plugify:** update submodule ([312dbb5](https://github.com/untrustedmodders/plugify-source-2/commit/312dbb526f57610e62d1761bfe9fb410a1efea77))


### Bug Fixes

* **`CNetworkGameServerBase`:** update hooks lifecycle ([b2a4a9f](https://github.com/untrustedmodders/plugify-source-2/commit/b2a4a9f1ab9564c4fa507dfa137be5be3a681514))
* replace `LeafCodeInfo_t` with `LoggingRareOptions_t` and precache functionality removed from engine ([4a6aaaa](https://github.com/untrustedmodders/plugify-source-2/commit/4a6aaaa679c9caf57297a6ceaee639f65cfb523b))
* **Source SDK:** update submodule ([99a78f7](https://github.com/untrustedmodders/plugify-source-2/commit/99a78f70269579ca05d280ac4679a536b1edfd66))

## [1.3.9](https://github.com/untrustedmodders/plugify-source-2/compare/v1.3.8...v1.3.9) (2025-08-06)


### Bug Fixes

* update sdk ([48bceb0](https://github.com/untrustedmodders/plugify-source-2/commit/48bceb07843653416eb3c19004938b391fb6260b))

## [1.3.8](https://github.com/untrustedmodders/plugify-source-2/compare/v1.3.7...v1.3.8) (2025-08-05)


### Bug Fixes

* add enum to hook ([9f538d6](https://github.com/untrustedmodders/plugify-source-2/commit/9f538d6acf6988bffc75a0912de57cff919299bc))
* rework command registration ([df34623](https://github.com/untrustedmodders/plugify-source-2/commit/df34623a0949dbc7e053178da8451ed67149a9b2))
* update gamedata.jsonc ([f835411](https://github.com/untrustedmodders/plugify-source-2/commit/f835411425faacfae322c43d9cef4462a104acb5))
* update sdk ([d07ff2c](https://github.com/untrustedmodders/plugify-source-2/commit/d07ff2cfde8dbdfd427f7ff607dd93d382b84dc4))

## [1.3.7](https://github.com/untrustedmodders/plugify-source-2/compare/v1.3.6...v1.3.7) (2025-07-31)


### Bug Fixes

* update sdk ([7735b8e](https://github.com/untrustedmodders/plugify-source-2/commit/7735b8e231b2850b7f387899d8a222b25f332e3f))

## [1.3.6](https://github.com/untrustedmodders/plugify-source-2/compare/v1.3.5...v1.3.6) (2025-07-31)


### Bug Fixes

* update gamedata for linux and more fixes ([315a458](https://github.com/untrustedmodders/plugify-source-2/commit/315a45866403a3ea768e3a8528482699d2caa027))
* update sdk ([beff42a](https://github.com/untrustedmodders/plugify-source-2/commit/beff42ae4cdcdfd7bfba0e706983929aae419d82))

## [1.3.5](https://github.com/untrustedmodders/plugify-source-2/compare/v1.3.4...v1.3.5) (2025-07-31)


### Bug Fixes

* bump gcc to 14 ([8cfb9db](https://github.com/untrustedmodders/plugify-source-2/commit/8cfb9db240431b58808dee372b89ce91b4de6fa3))

## [1.3.4](https://github.com/untrustedmodders/plugify-source-2/compare/v1.3.3...v1.3.4) (2025-07-31)


### Bug Fixes

* update configs ([a361895](https://github.com/untrustedmodders/plugify-source-2/commit/a361895f0395461f304bb4a8a02f670b3b64e5f0))

## [1.3.3](https://github.com/untrustedmodders/plugify-source-2/compare/v1.3.2...v1.3.3) (2025-07-31)


### Bug Fixes

* bump c++ to 23 and update deps ([17208d2](https://github.com/untrustedmodders/plugify-source-2/commit/17208d2d283a694e9310c0a54da76ccfb57d7e11))

## [1.3.2](https://github.com/untrustedmodders/plugify-source-2/compare/v1.3.1...v1.3.2) (2025-07-30)


### Bug Fixes

* for update changes ([6931a35](https://github.com/untrustedmodders/plugify-source-2/commit/6931a3583970f053637503cad42638a184188403))
* update readme and add missing permission ([430bf22](https://github.com/untrustedmodders/plugify-source-2/commit/430bf2237b6ecdf0e896c5484aaa59fbbe992d92))
* update sdk ([3889bfd](https://github.com/untrustedmodders/plugify-source-2/commit/3889bfdf2234f397b2387a2a4e7ee700e866507b))

## [1.3.1](https://github.com/untrustedmodders/plugify-source-2/compare/v1.3.0...v1.3.1) (2025-06-26)


### Bug Fixes

* add deadlock support ([b17cd53](https://github.com/untrustedmodders/plugify-source-2/commit/b17cd5341c6bd5ce3f78c57b251941841d058b16))
* add plugify for assembly staff ([f7b8501](https://github.com/untrustedmodders/plugify-source-2/commit/f7b850148a6b4e37798ec1eb7eb6ecdc43ec2f9e))
* add protobuf destructors ([fad30d8](https://github.com/untrustedmodders/plugify-source-2/commit/fad30d8d7a6effe2560c04e262355cb59516fc77))
* change build generation ([d551bea](https://github.com/untrustedmodders/plugify-source-2/commit/d551beafe54b2b31298a0237170dfe6cb3f53564))
* change msg type ([301d231](https://github.com/untrustedmodders/plugify-source-2/commit/301d231c11c54b4fc858510b82246fcb38370d03))
* cleanup schemas ([f3d4254](https://github.com/untrustedmodders/plugify-source-2/commit/f3d4254a55e69b43907b4cd9fd6473665df76530))
* fix wrong function hook ([5d3b873](https://github.com/untrustedmodders/plugify-source-2/commit/5d3b873db9ad82ebfaf8a30eb0c290f7ad94b036))
* improve voting system ([b90ca6e](https://github.com/untrustedmodders/plugify-source-2/commit/b90ca6e04c011d00969923bfd53dd41dfef42808))
* more unccoment of code ([eb47ed3](https://github.com/untrustedmodders/plugify-source-2/commit/eb47ed3d2edc91ac649c06fd0135899731243924))
* OnSendNetMessage protobuf ([2401e8f](https://github.com/untrustedmodders/plugify-source-2/commit/2401e8f468fed446df1c0994adc0cfbf6a936cea))
* refactor cmake ([95fac6e](https://github.com/untrustedmodders/plugify-source-2/commit/95fac6e3ac048311ab6acda33e64143efd242356))
* remove logging ([607eda4](https://github.com/untrustedmodders/plugify-source-2/commit/607eda42730716017fcabd37db88752c56fa0862))
* remove metamod and small other fixes ([59f57b0](https://github.com/untrustedmodders/plugify-source-2/commit/59f57b0b5dad0c2f6d536ed2eecc1598b85bc0dc))
* revert cvars changes ([f48a0e6](https://github.com/untrustedmodders/plugify-source-2/commit/f48a0e63f7e353faa2afb2a0b9ac0590e8f5bb2d))
* set _GLIBCXX_USE_CXX11_ABI to 0 ([aae1ea7](https://github.com/untrustedmodders/plugify-source-2/commit/aae1ea7db41eba9d0fe945e02a1b654805f77334))
* set PLUGIFY_USE_ABI0 to ON ([0ee3fe0](https://github.com/untrustedmodders/plugify-source-2/commit/0ee3fe02cb34976f1d5733e8b54eb178fc1c85f8))
* temp disable addons ([fc524b1](https://github.com/untrustedmodders/plugify-source-2/commit/fc524b1625e85f7781745872b50dabccda037c92))
* temp remove non working code ([ecd4eab](https://github.com/untrustedmodders/plugify-source-2/commit/ecd4eabf63a8eb897f6f80e0582029b1a0f741b5))
* typo in GetClientAddons ([43af19a](https://github.com/untrustedmodders/plugify-source-2/commit/43af19a3304d873781d0abe9d95f0893fd19ae7d))
* update arch tags for action build ([6cad2ca](https://github.com/untrustedmodders/plugify-source-2/commit/6cad2caa54bea10265f315441c1bcf073c9b95e1))
* update deps ([9584a29](https://github.com/untrustedmodders/plugify-source-2/commit/9584a2903c6567e10c683bafb3268cdd723cd3e4))
* update plugify ([9f51e1e](https://github.com/untrustedmodders/plugify-source-2/commit/9f51e1e8067ef01a5736e836f5689966c178c2b5))
* update plugify ([0894fb9](https://github.com/untrustedmodders/plugify-source-2/commit/0894fb922bb6ea62a6486860fe9cc84d55162c2b))
* update plugify ([82d1120](https://github.com/untrustedmodders/plugify-source-2/commit/82d1120366dec631c146fd01ab0f1fa6d89f5d97))
* update plugify ([2b67f8f](https://github.com/untrustedmodders/plugify-source-2/commit/2b67f8f7a60687cf5d24f67386206713b8fd0d48))
* update plugify ([8f46b68](https://github.com/untrustedmodders/plugify-source-2/commit/8f46b6875e86cdce54f21ee208acb7b86ebba05b))
* update protobufs ([7baee3a](https://github.com/untrustedmodders/plugify-source-2/commit/7baee3a49f00f06d3199efe5d0937b91609bbafc))
* update sdk ([ec191b2](https://github.com/untrustedmodders/plugify-source-2/commit/ec191b211027252d37347db0db6244918074c70f))
* update sdk ([ff09aa1](https://github.com/untrustedmodders/plugify-source-2/commit/ff09aa1252b5e99c78e6ea885cde1b5f2632122f))
* update sdk ([dc85838](https://github.com/untrustedmodders/plugify-source-2/commit/dc85838279e5981e1f2f0ffc18df2b989ef34a05))
* update sigs for deadlock ([92a770a](https://github.com/untrustedmodders/plugify-source-2/commit/92a770aab4c3ce019335910354f04fe2e833c09e))
* update some sigs ([3b759a3](https://github.com/untrustedmodders/plugify-source-2/commit/3b759a35254eb570ddac5388ac250ed065025da5))
* update usermessage things ([36dbf6f](https://github.com/untrustedmodders/plugify-source-2/commit/36dbf6fa93f8f27b8e22475514131843f94a4c92))
* update userMessageId from uint16 to int16 ([33285f9](https://github.com/untrustedmodders/plugify-source-2/commit/33285f9533a56700745fe2e6a8fdf0e05eb2697a))
* update version naming ([c483df9](https://github.com/untrustedmodders/plugify-source-2/commit/c483df9cc8d222c122991bf4cbe07c7ef4ba3199))

## [1.3.0](https://github.com/untrustedmodders/plugify-source-2/compare/v1.2.1...v1.3.0) (2025-05-27)


### Features

* add `GetGameRulesProxy` method ([b65b162](https://github.com/untrustedmodders/plugify-source-2/commit/b65b162ea9f859c7bde3b6a9c52b3c330807541a))


### Bug Fixes

* add `GetGameRulesProxy` method to export maps ([6e55fbb](https://github.com/untrustedmodders/plugify-source-2/commit/6e55fbbd7476dba8f7708d0ac718f597b9c89610))
* add export symbols ([3ee3868](https://github.com/untrustedmodders/plugify-source-2/commit/3ee3868e5ca22e16b5370286f18eee17c131f7d5))
* add missing param to QueryInterface ([42e1ba4](https://github.com/untrustedmodders/plugify-source-2/commit/42e1ba4348a8dd4e4b519db9d6c427e3f06ff703))
* add missing symbols ([5d51b0b](https://github.com/untrustedmodders/plugify-source-2/commit/5d51b0ba0e46a81cbd42d69fa1ed262e8d32a6f9))
* **CMake - Linux:** update `S2SDK_GAME_BINARY` value ([3ac3624](https://github.com/untrustedmodders/plugify-source-2/commit/3ac3624ea8237bdc89eee4ea31f5b656eebf14cd))
* declare `CHostStateRequest` as sturcture ([ceed97d](https://github.com/untrustedmodders/plugify-source-2/commit/ceed97de5a866901053d8792a2d209533ab7363c))
* fix multi-addon and more ([47d5b2e](https://github.com/untrustedmodders/plugify-source-2/commit/47d5b2e531929cdbd768f5bdd71bdce0b5d4e54e))
* **GameData - Linux:** update `CSource2Server::Init` signature ([bf56349](https://github.com/untrustedmodders/plugify-source-2/commit/bf563493020b3beac98df3c6e935196690abd190))
* just mark the entity as state changed without chain offset ([c67a436](https://github.com/untrustedmodders/plugify-source-2/commit/c67a436e0288306cc908b18a7851d34513154b62))
* **Linux:** update DynLibUtils module ([59a4de5](https://github.com/untrustedmodders/plugify-source-2/commit/59a4de5b2c7bc45ca55623713e3aefd0b8465f68))
* move fatal logs to warning level ([09ad23a](https://github.com/untrustedmodders/plugify-source-2/commit/09ad23abd912388a4c0b68b58052ea697dda4171))
* update `AppSystemCreateInterfaceFn` signature ([df3d6fd](https://github.com/untrustedmodders/plugify-source-2/commit/df3d6fd84791bd057d426645081f0a5aec26fbdf))
* update `GameConfig::GetModule` default return value ([7b73784](https://github.com/untrustedmodders/plugify-source-2/commit/7b737849fcf047d2387df12a785d4c279de96140))
* update DynLibUtils module ([1b4ed31](https://github.com/untrustedmodders/plugify-source-2/commit/1b4ed3190dac73c53c569a2cf27cee18e89cab19))
* update DynLibUtils module (2) ([e11f613](https://github.com/untrustedmodders/plugify-source-2/commit/e11f613aa5d744959f98ee49b985e735c2453db2))
* **Windows:** correct `CModule::InitFromName` method ([9a1106a](https://github.com/untrustedmodders/plugify-source-2/commit/9a1106ab83702f21e48cff1d367dfc016fcbb00a))
* **Windows:** fix `GetVirtualTableByName` method ([510e9ba](https://github.com/untrustedmodders/plugify-source-2/commit/510e9baf41d692cf9917dc3b7e0030ccec97760c))

## [1.2.1](https://github.com/untrustedmodders/plugify-source-2/compare/v1.2.0...v1.2.1) (2025-05-04)


### Bug Fixes

* **GitHub workflows:** fix gamedata filename ([79d0a77](https://github.com/untrustedmodders/plugify-source-2/commit/79d0a779d169b30ae239459a0471bf5378eb35c2))

## [1.2.0](https://github.com/untrustedmodders/plugify-source-2/compare/v1.1.15...v1.2.0) (2025-05-04)


### Features

* **Dependencies:** update submodule staff ([47e20fe](https://github.com/untrustedmodders/plugify-source-2/commit/47e20fe13d57fb557517eefd1bbc13aa25dda277))


### Bug Fixes

* add change level hook ([c52f465](https://github.com/untrustedmodders/plugify-source-2/commit/c52f465089e558d894ee1bff83beab5e300e4425))
* add console cleaner ([064eec4](https://github.com/untrustedmodders/plugify-source-2/commit/064eec4eb92a6b8da099a236baad904ad2787170))
* add console cleaner and addon manager ([7371001](https://github.com/untrustedmodders/plugify-source-2/commit/7371001841b86c7838929a54e788eac0ca3dd2c4))
* add detour by address ([a0be065](https://github.com/untrustedmodders/plugify-source-2/commit/a0be065e2a3afb11571771f97f1b1ff2de6fccbe))
* add GetCSWeaponDataFromKey ([932ae5f](https://github.com/untrustedmodders/plugify-source-2/commit/932ae5f9c0bc270d479d63b4c1ecc7e62dc71ede))
* add panarama vote ([277667c](https://github.com/untrustedmodders/plugify-source-2/commit/277667c84ff3c09384b6c5faa47aa15b56a59880))
* build warnings ([613d30a](https://github.com/untrustedmodders/plugify-source-2/commit/613d30ac5d8a315428a0c89bd4c48318770e38e6))
* **CMake:** move fetch content hashes to Git submodules ([92483be](https://github.com/untrustedmodders/plugify-source-2/commit/92483be96810f0484603be3ca727aadd638fd66f))
* configs linkage errors on Linux ([85a84cf](https://github.com/untrustedmodders/plugify-source-2/commit/85a84cf9aa1a28ec6a53ce9da6f5e1e225b12780))
* g_pGameRules static cast ([0c3b511](https://github.com/untrustedmodders/plugify-source-2/commit/0c3b5118f5b4df5a2360fd93ffea9dbd22277c7a))
* GameConfig::GetAddress wrong deref ([6e02669](https://github.com/untrustedmodders/plugify-source-2/commit/6e0266982519868e0cdad1ebc4c7a33463e2605b))
* **Git:** downgrade DynLibUtils module ([13c1492](https://github.com/untrustedmodders/plugify-source-2/commit/13c1492851ecf8952b415d713f517c4035e7e699))
* invalid function return ([73fd77c](https://github.com/untrustedmodders/plugify-source-2/commit/73fd77c69ee09accf8464396a1accd071b1bd547))
* missing s2sdk ([77c8a13](https://github.com/untrustedmodders/plugify-source-2/commit/77c8a1323262c3c83fb41ebc9ea80d2097cef915))
* more formating ([253c14b](https://github.com/untrustedmodders/plugify-source-2/commit/253c14be92ec65f2afd03e388635936a188febf9))
* more improvements ([be26473](https://github.com/untrustedmodders/plugify-source-2/commit/be26473515b3a7e8ab65238c1671c482c61e8f9d))
* remove unused function ([c7af37a](https://github.com/untrustedmodders/plugify-source-2/commit/c7af37a26ec42812cd3177764cc6f2dc37828b1f))
* rename commands ([be17844](https://github.com/untrustedmodders/plugify-source-2/commit/be17844b298ac01e4f42d5c75748552273bff920))
* revent dynlibutils ([c83ff8b](https://github.com/untrustedmodders/plugify-source-2/commit/c83ff8bef754d3b1532735baa84f2f642c960c45))
* rework format to std::format ([c852bb4](https://github.com/untrustedmodders/plugify-source-2/commit/c852bb4bed4266c0abd1da31e92041b3dc31a54c))
* rework schemasystem ([ae0a058](https://github.com/untrustedmodders/plugify-source-2/commit/ae0a058be9faf676b7eba23ffd96d2503ebe3d0b))
* small refactor of IVEngineServer2 ([720915e](https://github.com/untrustedmodders/plugify-source-2/commit/720915e793abd69062f34147100eb98da712a98a))
* some recipient changes ([0b05488](https://github.com/untrustedmodders/plugify-source-2/commit/0b054887da81af20c933964965bdc32b315cd5aa))
* **Source SDK:** update submodule ([690947c](https://github.com/untrustedmodders/plugify-source-2/commit/690947c37612f588f7e861ddd1617d9fb2271015))
* **Source SDK:** update submodule ([bf4a3ed](https://github.com/untrustedmodders/plugify-source-2/commit/bf4a3ed7c5ae2ce32575ed6fb2c7a97b13aabb5b))
* update clang tools ([f229969](https://github.com/untrustedmodders/plugify-source-2/commit/f22996970763a12520ddfe1ffaa6ee3633c6e1be))
* update configs ([083486f](https://github.com/untrustedmodders/plugify-source-2/commit/083486f982a50b56d2fb1a58edb81e40776ef4fd))
* update configs again ([f871641](https://github.com/untrustedmodders/plugify-source-2/commit/f8716415d852dbc918e0de5530809e33614cf010))

## [1.1.15](https://github.com/untrustedmodders/plugify-source-2/compare/v1.1.14...v1.1.15) (2025-03-31)


### Bug Fixes

* add metamod workaround for lib load ([3d88d64](https://github.com/untrustedmodders/plugify-source-2/commit/3d88d649a8a68d98a75762688f67a18890a77b07))
* add modules export methods ([da5799d](https://github.com/untrustedmodders/plugify-source-2/commit/da5799d6dece7d6bbafb63d3fc19479ec3c4b6b0))
* add new methods to manifest ([d3be34d](https://github.com/untrustedmodders/plugify-source-2/commit/d3be34d8862840a004b35d66036236f8ca29a902))
* add protobuf methods ([7d70d1e](https://github.com/untrustedmodders/plugify-source-2/commit/7d70d1e0038dea732df87b691ee85d7dc2674040))
* add schema for gamedata ([c7ba244](https://github.com/untrustedmodders/plugify-source-2/commit/c7ba24489a0a58fa9820e8ae78434c09f33a4b30))
* add weapon enums ([b877397](https://github.com/untrustedmodders/plugify-source-2/commit/b8773976d67161e79422a669430a1401a9af541a))
* added IAppSystem module and interface lookup ([2e33840](https://github.com/untrustedmodders/plugify-source-2/commit/2e3384097b9f4b1e9968f648c6dfa08af6592881))
* added new config system instead of keyvalues ([4f4271f](https://github.com/untrustedmodders/plugify-source-2/commit/4f4271fb55e4aefc27639c00f8d266c549956a99))
* build issue ([8c5d504](https://github.com/untrustedmodders/plugify-source-2/commit/8c5d504dced001016c3b3393a1ad81b592726776))
* change post event abstract ([97a86fb](https://github.com/untrustedmodders/plugify-source-2/commit/97a86fbd24d99aab45471f1ba93a07aa7b19fcac))
* Linux build ([dcbc2c3](https://github.com/untrustedmodders/plugify-source-2/commit/dcbc2c3ad7a6cae09fbfe99fec724118deb62d1e))
* remove reduntant ([9dd753b](https://github.com/untrustedmodders/plugify-source-2/commit/9dd753b025469aef104ca7881179853ebda77c1a))
* rename schema ([0e8c0b5](https://github.com/untrustedmodders/plugify-source-2/commit/0e8c0b595ab9b77f5f72c85676f2e449d8ace879))
* replace find by queries ([af10db5](https://github.com/untrustedmodders/plugify-source-2/commit/af10db52c57561511d27079c2a5c846c7e2c3e51))
* rework gameconfigs ([233e2c4](https://github.com/untrustedmodders/plugify-source-2/commit/233e2c489ab508f294880dab2b3c017f78487edd))
* rework timers ([e3e3b78](https://github.com/untrustedmodders/plugify-source-2/commit/e3e3b780d67b05edce3e03a4bcf125b9643475eb))
* timer improvements ([d9090bd](https://github.com/untrustedmodders/plugify-source-2/commit/d9090bde48bdb375a356f154f60f1ad3cf2aa1aa))
* update build action ([706e620](https://github.com/untrustedmodders/plugify-source-2/commit/706e620e65abc68e6b69a9860352b4209ae911a4))
* update deps ([8ece453](https://github.com/untrustedmodders/plugify-source-2/commit/8ece453f6837906a05702d9269a6189fd25560b4))
* update gamedata.jsonc ([65019b3](https://github.com/untrustedmodders/plugify-source-2/commit/65019b3e0d89d5d2487cc2c8a04acb1bd566a77e))
* update manifest ([747023b](https://github.com/untrustedmodders/plugify-source-2/commit/747023b821598562a8384506c977b624446efaf4))
* update schema ([a837645](https://github.com/untrustedmodders/plugify-source-2/commit/a837645a15c0e1fbbb967af0b841f84419553672))

## [1.1.14](https://github.com/untrustedmodders/plugify-source-2/compare/v1.1.13...v1.1.14) (2025-03-17)


### Bug Fixes

* bug with chat command ([2807ebf](https://github.com/untrustedmodders/plugify-source-2/commit/2807ebfc1ed4f31ea55665bfa51586ddaa0f9c1b))
* bug with triggers ([879cd85](https://github.com/untrustedmodders/plugify-source-2/commit/879cd85b22619436d365e3aedc38c57ad612d5a0))
* linux crash ([d1e2134](https://github.com/untrustedmodders/plugify-source-2/commit/d1e2134b002d186c7cd0deeb502b6ab916d5f5a9))
* update callbacks with new enum instead of bool ([69f5b4c](https://github.com/untrustedmodders/plugify-source-2/commit/69f5b4c8297df5fb55a14c1dc00c47b8beed1687))
* update plugify ([1418be3](https://github.com/untrustedmodders/plugify-source-2/commit/1418be3b0cdcebb54e1094b452747b226e03ae07))

## [1.1.13](https://github.com/untrustedmodders/plugify-source-2/compare/v1.1.12...v1.1.13) (2025-03-16)


### Bug Fixes

* metamod issue ([0f7a699](https://github.com/untrustedmodders/plugify-source-2/commit/0f7a6997c194acceae5752b8bb6be2fafc9ab377))
* rename clientIndex to playerSlot and refactor logs ([c7a2514](https://github.com/untrustedmodders/plugify-source-2/commit/c7a25146c25f8f51f384d5ef9c3e858310528ef1))
* rework chat commands ([a160d3d](https://github.com/untrustedmodders/plugify-source-2/commit/a160d3d1dda757a806248b19fd6967f000314049))
* some refactor ([7637104](https://github.com/untrustedmodders/plugify-source-2/commit/76371045b05ebce3265e985c5584a6037a5cbc4b))
* update manifest ([37de938](https://github.com/untrustedmodders/plugify-source-2/commit/37de9383e1b2a9a0eccc121ff241903ebc03b9c3))

## [1.1.12](https://github.com/untrustedmodders/plugify-source-2/compare/v1.1.11...v1.1.12) (2025-03-14)


### Bug Fixes

* add user messages ([e483dd6](https://github.com/untrustedmodders/plugify-source-2/commit/e483dd673d2e32bb63731b800c24b1db25f7c2c0))
* update commands ([15092aa](https://github.com/untrustedmodders/plugify-source-2/commit/15092aac16df3b0640bcd3e3c378fd2af4f9ff1f))
* update manifest ([160c661](https://github.com/untrustedmodders/plugify-source-2/commit/160c661255e655a29d7348234800dfa61f3348f7))
* update sdk ([64d275c](https://github.com/untrustedmodders/plugify-source-2/commit/64d275c8c9d83a280fa472fc2f982fc718eae7c2))

## [1.1.11](https://github.com/untrustedmodders/plugify-source-2/compare/v1.1.10...v1.1.11) (2025-03-13)


### Bug Fixes

* update sdk ([8b76c8a](https://github.com/untrustedmodders/plugify-source-2/commit/8b76c8a4306acf195f9a3caf1ba343670b822706))

## [1.1.10](https://github.com/untrustedmodders/plugify-source-2/compare/v1.1.9...v1.1.10) (2025-03-13)


### Bug Fixes

* typo in schema warnings ([1314806](https://github.com/untrustedmodders/plugify-source-2/commit/1314806200664d0ead2f24fc391040d8d73d2fdd))
* update plugify and includes ([bb5abf4](https://github.com/untrustedmodders/plugify-source-2/commit/bb5abf4d92951b4959c30f3b6801b08605561308))

## [1.1.9](https://github.com/untrustedmodders/plugify-source-2/compare/v1.1.8...v1.1.9) (2025-03-13)


### Bug Fixes

* add `CCSPlayer_WeaponServices::Weapon_Equip` signature ([dadf9f4](https://github.com/untrustedmodders/plugify-source-2/commit/dadf9f4616b651934a27d4ad05643da3e0d3408e))
* entry macro ([87e1bbb](https://github.com/untrustedmodders/plugify-source-2/commit/87e1bbb1a7be8c2dac6bc55db9a8b25f9e1b8e9a))
* update sdk ([5046ec7](https://github.com/untrustedmodders/plugify-source-2/commit/5046ec7208b23adbd4d2bfc9f7c033ca09402efc))
* update to a newer polyhook ([a36995e](https://github.com/untrustedmodders/plugify-source-2/commit/a36995ee66216044182e29e72571f406c22668ee))

## [1.1.8](https://github.com/untrustedmodders/plugify-source-2/compare/v1.1.7...v1.1.8) (2025-03-10)


### Bug Fixes

* update sdk ([f0e49aa](https://github.com/untrustedmodders/plugify-source-2/commit/f0e49aa0b28e10686a0df1aa057df89b1af2c13b))

## [1.1.7](https://github.com/untrustedmodders/plugify-source-2/compare/v1.1.6...v1.1.7) (2025-03-09)


### Bug Fixes

* add typed findconvar method ([df171fa](https://github.com/untrustedmodders/plugify-source-2/commit/df171fa1f0185138ec750208bc920723bcd7e005))

## [1.1.6](https://github.com/untrustedmodders/plugify-source-2/compare/v1.1.5...v1.1.6) (2025-03-09)


### Bug Fixes

* use abstract ref for convar ([8bd072e](https://github.com/untrustedmodders/plugify-source-2/commit/8bd072e0d03c1903680b1c3eed289e0629da5dc3))

## [1.1.5](https://github.com/untrustedmodders/plugify-source-2/compare/v1.1.4...v1.1.5) (2025-03-09)


### Bug Fixes

* add StripDevelopmentFlags by default ([662cdbb](https://github.com/untrustedmodders/plugify-source-2/commit/662cdbb9d1f5087b925c6566c698f7252217e84b))

## [1.1.4](https://github.com/untrustedmodders/plugify-source-2/compare/v1.1.3...v1.1.4) (2025-03-09)


### Bug Fixes

* revert project version ([e2b1672](https://github.com/untrustedmodders/plugify-source-2/commit/e2b16728e2daf3fce75e9539bdfabf7b5b2256a4))

## [1.1.3](https://github.com/untrustedmodders/plugify-source-2/compare/v1.1.2...v1.1.3) (2025-03-09)


### Bug Fixes

* build versioning strip ([48fcfa5](https://github.com/untrustedmodders/plugify-source-2/commit/48fcfa592332fb3bbf931a3edbb48359313cbea2))

## [1.1.2](https://github.com/untrustedmodders/plugify-source-2/compare/v1.1.1...v1.1.2) (2025-03-09)


### Bug Fixes

* add allow dev mode to convars ([a55156a](https://github.com/untrustedmodders/plugify-source-2/commit/a55156ae6bc5da3d3baf24078903172561bd0859))
* add missing symbols ([028dbdb](https://github.com/untrustedmodders/plugify-source-2/commit/028dbdb39aa836761d72996e1bac3f6a71f9faa1))

## [1.1.1](https://github.com/untrustedmodders/plugify-source-2/compare/v1.1.0...v1.1.1) (2025-02-18)


### Bug Fixes

* **pplugin.in:** Fixed a typo in the description ([217f5bf](https://github.com/untrustedmodders/plugify-source-2/commit/217f5bff324e62b43530c018caa1b0336bb6da97))

## [1.1.0](https://github.com/untrustedmodders/plugify-source-2/compare/v1.0.3...v1.1.0) (2025-02-17)


### Features

* **ConVar Manager:** add `*ByHandle` methods ([4faac8a](https://github.com/untrustedmodders/plugify-source-2/commit/4faac8ac4c914757390aec2e98869b8c9f953963))
* **ConVar Manager:** add handle's checks ([fc9aac0](https://github.com/untrustedmodders/plugify-source-2/commit/fc9aac081c15d9f705c92c1f44d91aac56a32c4e))
* **ConVar Manager:** add handle's checks (2) ([c8c7003](https://github.com/untrustedmodders/plugify-source-2/commit/c8c7003e686a8177e70eac75281a85974641b1c6))
* **ConVar Manager:** correct `GetConVarValue` method name ([bfc1bf8](https://github.com/untrustedmodders/plugify-source-2/commit/bfc1bf80f58fc1d831076ce77f4c4475a4e3896b))


### Bug Fixes

* change pb message dtor on linux ([4b1bd8c](https://github.com/untrustedmodders/plugify-source-2/commit/4b1bd8c14b259637c407b5168939e9b767763e82))
* **CMake:** strip `S2SDK_VERSION` variable ([a86869e](https://github.com/untrustedmodders/plugify-source-2/commit/a86869e0adbaed9127bbb3abc91cc26b86d683be))
* **ConVar Manager:** correct `FindConVar` construct one ([3591632](https://github.com/untrustedmodders/plugify-source-2/commit/3591632641313eea09e9a9c7d64d814d2a56f335))
* **ConVar Manager:** correct handle's check returns ([6dedbe5](https://github.com/untrustedmodders/plugify-source-2/commit/6dedbe5f73fc88c1dcf027b37302de1b66349959))
* **ConVar Manager:** use just `ConVarRef` to cache ([861023a](https://github.com/untrustedmodders/plugify-source-2/commit/861023ad12afc725f3b4987e0e4120d75a10dd5d))
* **ConVar methods:** use `Handle` type for method arguments ([27c9709](https://github.com/untrustedmodders/plugify-source-2/commit/27c9709bb4c090430cd5f27a768128777ea26377))
* **ConVar methods:** use `Handle` type to return ([a0636e1](https://github.com/untrustedmodders/plugify-source-2/commit/a0636e10815ab9cbac1197d4090a6ddf2105ac9d))
* **Source SDK:** link `steam_api` library ([849f6de](https://github.com/untrustedmodders/plugify-source-2/commit/849f6decbffe3b4720ee052f9fd8505d4f3e9aed))
* version ([6579b6f](https://github.com/untrustedmodders/plugify-source-2/commit/6579b6febfb5a77cb106e2095b7fb70863b9cbd1))

## [1.0.3](https://github.com/untrustedmodders/plugify-source-2/compare/v1.0.2...v1.0.3) (2025-02-05)


### Bug Fixes

* crash related to invalid deallocation of protobuf message on Linux ([ea78ccc](https://github.com/untrustedmodders/plugify-source-2/commit/ea78ccc24e477f1f1bf50fb84dbfc5209f7ebaa6))

## [1.0.2](https://github.com/untrustedmodders/plugify-source-2/compare/v1.0.1...v1.0.2) (2025-02-05)


### Bug Fixes

* update sdk manifest ([8b6f0a2](https://github.com/untrustedmodders/plugify-source-2/commit/8b6f0a2e1260c9c4623b42fb32d9938c8d5977af))

## [1.0.1](https://github.com/untrustedmodders/plugify-source-2/compare/v1.0.0...v1.0.1) (2025-02-03)


### Bug Fixes

* update sdk ([4606049](https://github.com/untrustedmodders/plugify-source-2/commit/46060492eee37b6c84c688186358bc76533870cd))
