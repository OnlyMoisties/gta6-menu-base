# Natives

Every native in the GTA VI (PPSA38500 01.002.001) native table: 6472 hashes.
Call them by hash with `NativeInvoker::Call` (see `src/NativeInvoker.h`).

| | Count |
|---|---|
| Named | 2165 |
| Family only (`<?>`) | 1582 |
| Unnamed | 2725 |

## Credits

- GTA VI NativeDB from [ScriptHook VI](https://github.com/modpapi/scripthook-vi), licensed under
  [CC BY 4.0](https://creativecommons.org/licenses/by/4.0/). Changed: names and parameters merged into this table
  with our own names, argument shapes and the natives they don't cover.
- Names from [GTAVI-Native-Database](https://github.com/RAGEngineer/GTAVI-Native-Database) by RAGEngineer &
  Contributors, MIT licence (see [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md)).
- Everything else: our own work.

## Named natives

| Hash | Name | Arguments | Returns | Namespace |
|---|---|---|---|---|
| `0x5192505EB68D5FDD` | TASK_ENTER_COVER | Any any0, Any any1, Any any2, Any any3, Any* ref4, Any any5, Any any6, Any any7, Any* ref8, Any any9, Any any10, Any any11, Any* ref12, Any any13, Any any14, Any ped | void | aicoverpoint |
| `0x33E332430C7D36D3` | GET_TRANSPORT_CONFIG_FLAG | Entity transportEntity, int flagId | BOOL | aitransport |
| `0xF403FF699E619C67` | IS_PED_ENTERING_TRANSPORT | Ped ped, Entity transportEntity, BOOL p2 | BOOL | aitransport |
| `0x9FEA8FB799F9C643` | IS_PED_EXITING_TRANSPORT | Ped ped, Entity transportEntity | BOOL | aitransport |
| `0xBCFAC802777927C5` | SET_PED_OFF_TRANSPORT_SEAT | Ped ped, int flags | void | aitransport |
| `0xD9CCAFF54577E7DE` | SET_TRANSPORT_CONFIG_FLAG | Entity transportEntity, int flagId, BOOL value | void | aitransport |
| `0x77D63490511C522F` | TASK_ENTER_TRANSPORT | Any* args | void | aitransport |
| `0xB77087C73D8C5A47` | TASK_EXIT_TRANSPORT | Any* args | void | aitransport |
| `0x6DD87725A9C60415` | _CLEAR_ALL_SEAT_PREFERENCE_SLOTS | Ped ped | void | aitransport |
| `0xE5C12AEA0013B4F5` | _GET_PED_IN_TRANSPORT_SEAT | Entity transportEntity, int seatIndex | Ped | aitransport |
| `0x1231FF17EA610A49` | _IS_PED_ON_TRANSPORT_ENTITY | Ped ped, Entity transportEntity | BOOL | aitransport |
| `0xC2F89CE1D1D1F9FD` | _IS_TRANSPORT_SEAT_OCCUPIED | Entity transportEntity, int seatIndex | BOOL | aitransport |
| `0x8D7698A948F860B3` | _SET_PED_USE_TRANSPORT_SEAT_PREFERENCE | Ped ped, Entity transportEntity, int preferenceSlot, int p3, int seatIndex | void | aitransport |
| `0x44F20B4EC549384F` | IS_ENTITY_PLAYING_ANIM_SCENE | Entity entity, AnimScene animScene, Entity entity2 | BOOL | animscene |
| `0x9AA2150E664D5D1C` | _SET_BREAKOUT_ARCHETYPE | Ped ped, int archetype | int | animscene |
| `0xD6FBF21F5B371DC1` | GET_ATTRIBUTE_RANK | Ped ped, int attributeIndex | int | attribute |
| `0xA2B82B1AA25ED1FD` | SET_ATTRIBUTE_BASE_RANK | Ped ped, int attributeIndex, int newValue | void | attribute |
| `0x45D148872FEFFA2D` | ACTIVATE_AUDIO_SLOWMO_MODE | int mode | void | audio |
| `0x6601767FEAC68C54` | ADD_ENTITY_TO_AUDIO_MIX_GROUP | Entity entity, int groupName, float p2 | void | audio |
| `0xBBC6A9186A260B43` | ADD_PED_TO_CONVERSATION | int index, Ped ped, int p2 | void | audio |
| `0xB01105C17BA003C5` | AUDIO_IS_MUSIC_PLAYING | h | BOOL | audio |
| `0xA8D551A92D36E5F4` | CREATE_NEW_SCRIPTED_CONVERSATION | int convoRoot | BOOL | audio |
| `0x4CD9D3A92239CA2A` | DEACTIVATE_AUDIO_SLOWMO_MODE | int mode | void | audio |
| `0x6BF04F17565BE3E1` | DISABLE_PED_PAIN_AUDIO | Ped ped, BOOL toggle | void | audio |
| `0x686575CC36EAAA0C` | DOES_CONTEXT_EXIST_FOR_THIS_PED | Ped ped, Hash speechNameHash, BOOL p2 | BOOL | audio |
| `0x0045375EEF69681D` | DOES_PLAYER_VEH_HAVE_RADIO | h | BOOL | audio |
| `0x9808304D3EA6F829` | ENABLE_STALL_WARNING_SOUNDS | Vehicle vehicle, BOOL toggle | void | audio |
| `0xAB0564C417F0A05F` | GET_AMBIENT_VOICE_NAME_HASH | Ped ped | Hash | audio |
| `0x76F3D6A5B7FCA811` | GET_CURRENT_SCRIPTED_CONVERSATION_LINE | int p0 | int | audio |
| `0x3BEBAF84185F2DC2` | GET_MUSIC_PLAYTIME | h | int | audio |
| `0xAF1FE2180E9DF134` | GET_NUM_UNLOCKED_RADIO_STATIONS | h | int | audio |
| `0x0329D4DB2FC4C2D5` | GET_PLAYER_RADIO_STATION_GENRE | h | int | audio |
| `0x3F95236C1750883B` | GET_PLAYER_RADIO_STATION_INDEX | h | int | audio |
| `0xFB9357464D7135EA` | GET_RADIO_STATION_NAME | int radioStation | int | audio |
| `0x95D3C0006CD3D2F6` | IS_AMBIENT_SPEECH_DISABLED | Ped ped | BOOL | audio |
| `0x66F840526F8D374B` | IS_AMBIENT_SPEECH_PLAYING | Ped ped | BOOL | audio |
| `0xA05C61368D6F8DCA` | IS_ANY_SPEECH_PLAYING | Ped ped | BOOL | audio |
| `0x5BFCB7262F8CF3E0` | IS_AUDIO_SCENE_ACTIVE | int scene | BOOL | audio |
| `0xA4B4E78B991B640A` | IS_MISSION_NEWS_STORY_UNLOCKED | int newsStory | BOOL | audio |
| `0xE70BFDF3FB616C80` | IS_PED_IN_CURRENT_CONVERSATION | int p0, Ped ped, BOOL p2 | BOOL | audio |
| `0xB5DEB19A5EAE58C6` | IS_RADIO_RETUNING | h | BOOL | audio |
| `0x858898C820F2AB41` | IS_SCRIPTED_CONVERSATION_LOADED | int convoRoot | BOOL | audio |
| `0xD099E30AE1338986` | IS_SCRIPTED_CONVERSATION_PLAYING | int p0 | BOOL | audio |
| `0x338F7B0B33655E72` | IS_SCRIPTED_SPEECH_PLAYING | Ped p0 | BOOL | audio |
| `0x9328D4ED7ACF5288` | PAUSE_SCRIPTED_CONVERSATION | int p0, BOOL p1, BOOL p2, BOOL p3, BOOL p4 | void | audio |
| `0x12CC81BA129BFFE8` | PLAY_AMBIENT_SPEECH_FROM_POSITION_NATIVE | Vector3 coords, Any* params | BOOL | audio |
| `0xFC75A31343651E99` | PLAY_PAIN | Ped ped, int painId, float p2, BOOL p3, BOOL isNetwork | void | audio |
| `0xD72BDB9D71FB0122` | PLAY_PED_AMBIENT_SPEECH_NATIVE | Ped speaker, Any* params | BOOL | audio |
| `0x3BE0D15FE714B730` | REMOVE_ENTITY_FROM_AUDIO_MIX_GROUP | Entity entity, float p1 | void | audio |
| `0xE7E736536514D7A2` | RESTART_SCRIPTED_CONVERSATION | int p0 | void | audio |
| `0xAFF7A1B9425F81A6` | SET_AMBIENT_ZONE_STATE | int zoneName, BOOL p1, BOOL p2 | void | audio |
| `0x0CC9F90A76D49547` | SET_ENTITY_FOR_NULL_CONV_PED | int p0, Hash hash1, Entity entity | void | audio |
| `0xF7A6B2F189297C3E` | SET_HORN_ENABLED | Vehicle vehicle, BOOL toggle | void | audio |
| `0x1CEEAF1D4D21C514` | SET_IS_SCRIPTED_SPEECH_DISABLED | Ped ped, BOOL disabled | void | audio |
| `0x0D0F4AF9CC1C3939` | SET_POSITION_FOR_NULL_CONV_PED | int p0, int i1, Vector3 vec2 | void | audio |
| `0x04D0F85B323D4C0B` | SET_SIREN_BYPASS_MP_DRIVER_CHECK | Vehicle vehicle, BOOL toggle | void | audio |
| `0x4691430DE010F97C` | SET_SIREN_WITH_NO_DRIVER | Vehicle vehicle, BOOL toggle | void | audio |
| `0x13832A0BA744C884` | SET_VEHICLE_CONVERSATIONS_PERSIST | BOOL b0, BOOL p0, BOOL p1 | void | audio |
| `0xF407B85AD006F6F0` | SET_VEH_HAS_NORMAL_RADIO | Vehicle vehicle | void | audio |
| `0x859E14FF699C0194` | SKIP_TO_NEXT_SCRIPTED_CONVERSATION_LINE | int p0 | void | audio |
| `0x90F124F047413F35` | STOP_CURRENT_PLAYING_AMBIENT_SPEECH | Ped ped, int p1 | void | audio |
| `0x907E26F2862D0F19` | STOP_CURRENT_PLAYING_SPEECH | Ped ped, int p1 | void | audio |
| `0xAADF1C2C629B28BF` | STOP_PED_SPEAKING | Ped ped, BOOL shaking | void | audio |
| `0xACBAA14528621104` | STOP_SCRIPTED_CONVERSATION | int p0, BOOL p1, BOOL p2 | int | audio |
| `0xDB74D23E4E9A5483` | UNLOCK_MISSION_NEWS_STORY | int newsStory | void | audio |
| `0xAE2EBD5AE0226149` | USE_FOOTSTEP_SCRIPT_SWEETENERS | Ped ped, int p1, Hash hash | void | audio |
| `0xCADBD4B810AEDBD1` | _CLEAR_CONVERSATION_HISTORY_FOR_SCRIPTED_CONVERSATION | int convoRoot | void | audio |
| `0x9C643B9A8D1B2E3B` | _CREATE_NEW_SCRIPTED_PED_AMBIENT_SPEECH | Ped speaker, Any* params | Hash | audio |
| `0x897996699400483D` | _GET_LAST_PLAYED_SPEECH_FOR_PED | Ped ped | Hash | audio |
| `0x0FE6A1905D353621` | _IS_ANY_CONVERSATION_PLAYING | BOOL p0 | BOOL | audio |
| `0xEE263907AB4E780E` | _IS_PED_IN_ANY_CONVERSATION | Ped ped, BOOL p1 | BOOL | audio |
| `0x282AFA82276AFB26` | _IS_SCRIPTED_CONVERSATION_CREATED | int convoRoot | BOOL | audio |
| `0xF5F5E1980FE3A8F1` | _IS_SCRIPTED_CONVERSION_ONGOING | int p0 | BOOL | audio |
| `0xDBAB40D05DCF1C47` | _PLAY_SOUND | h, i | - | audio |
| `0xC38393964E7013EC` | _PLAY_SOUND_FROM_SCRIPTED_PED_AMBIENT_SPEECH | int scriptedSpeech | int | audio |
| `0x0AEFBBF666EBA88C` | _REQUEST_AUDIO | h, i | - | audio |
| `0x7439640C669C97E5` | _SET_WHISTLE_CONFIG_FOR_PED | Ped ped, int whistleConfig, float value | void | audio |
| `0x4877AC4CC9AA6EB7` | _STOP_ALL_SCRIPTED_CONVERSIONS | BOOL p0, BOOL p1, BOOL p2 | void | audio |
| `0x4B2BD70BFA29E6A0` | _TRIGGER_MUSIC_EVENT_WITH_HASH | Hash eventName | BOOL | audio |
| `0xD1FA2EF6BD12A94F` | ALLOW_MOTION_BLUR_DECAY | Cam cam, BOOL p1 | void | cam |
| `0x904F5A6D023F2080` | ATTACH_CAM_TO_ENTITY | Cam cam, Entity entity, Vector3 vec2, BOOL isRelative | void | cam |
| `0xB3FCDB35203E1B5B` | ATTACH_CAM_TO_PED_BONE | Cam cam, Ped ped, int boneIndex, Vector3 coords, BOOL heading | void | cam |
| `0xD81D29F467466460` | CREATE_CAMERA_WITH_PARAMS | Hash camHash, Vector3 pos, Vector3 rot, float fov, BOOL p8, int p9 | Cam | cam |
| `0x14AA6AA9FA4BE224` | DETACH_CAM | Cam cam | void | cam |
| `0xDF8B1477D845EC92` | DISABLE_CINEMATIC_SLOW_MO_THIS_UPDATE | Ped ped0 | BOOL | cam |
| `0xD560FCBB94ED0EE3` | GET_CAM_COORD | Cam cam | Vector3 | cam |
| `0xF594F09F7EFE2CD5` | GET_CAM_FOV | Cam cam | float | cam |
| `0xDAB18776640694A8` | GET_CAM_ROT | Cam cam, int rotationOrder | Vector3 | cam |
| `0xE1AF7095FB508868` | GET_FINAL_RENDERED_CAM_FOV | h | float | cam |
| `0x7A22D9359FD97A42` | GET_FINAL_RENDERED_CAM_ROT | int rotationOrder | Vector3 | cam |
| `0xF467A691A6ACDFDF` | GET_GAMEPLAY_CAM_COORD | h | Vector3 | cam |
| `0x311391AF095691A5` | GET_GAMEPLAY_CAM_FOV | h | float | cam |
| `0xFB7667553B540AC9` | GET_GAMEPLAY_CAM_RELATIVE_HEADING | h | float | cam |
| `0x57FC07D866552144` | GET_GAMEPLAY_CAM_RELATIVE_PITCH | h | float | cam |
| `0xA7D6A859FDAD2D4A` | GET_GAMEPLAY_CAM_ROT | int rotationOrder | Vector3 | cam |
| `0x46F61F889670BA90` | IS_AIM_CAM_ACTIVE | h | BOOL | cam |
| `0xE7EF47199C103381` | IS_CAM_ACTIVE | Cam cam | BOOL | cam |
| `0x55E842D4A87070E3` | IS_CAM_INTERPOLATING | Cam cam | BOOL | cam |
| `0x3AC92C60BBEA0759` | IS_CAM_RENDERING | Cam cam | BOOL | cam |
| `0x28CDFEA6D114BFD4` | IS_CAM_SHAKING | Cam cam | BOOL | cam |
| `0xCE552407408387F8` | IS_CINEMATIC_CAM_RENDERING | h | BOOL | cam |
| `0xD2E611B48C32DFC7` | IS_CINEMATIC_CAM_SHAKING | h | BOOL | cam |
| `0x7A1B32DF74B52D9A` | IS_CINEMATIC_FIRST_PERSON_VEHICLE_INTERIOR_CAM_RENDERING | h | BOOL | cam |
| `0xB4913DED09CECB3A` | IS_FIRST_PERSON_AIM_CAM_ACTIVE | h | BOOL | cam |
| `0xE391F2AC5DB3E2CB` | IS_FIRST_PERSON_CAMERA_ACTIVE | BOOL p0, BOOL p1, BOOL p2 | BOOL | cam |
| `0x02FB2A5D701F2DB0` | IS_GAMEPLAY_CAM_LOOKING_BEHIND | h | BOOL | cam |
| `0xB7CB1BED799F158E` | IS_GAMEPLAY_CAM_RENDERING | - | BOOL | cam |
| `0x5F5B241015B3A0B5` | IS_GAMEPLAY_CAM_SHAKING | - | BOOL | cam |
| `0xFDDC69CD2E8ECC64` | IS_GAMEPLAY_HINT_ACTIVE | h | BOOL | cam |
| `0x138F8EF9DAEDBE35` | IS_INTERPOLATING_FROM_SCRIPT_CAMS | h | BOOL | cam |
| `0x82BEAB87BC5462A5` | IS_INTERPOLATING_TO_SCRIPT_CAMS | h | BOOL | cam |
| `0x0430B50DC8065BD9` | IS_SCREEN_FADED_IN | h | BOOL | cam |
| `0x20D007B80AB8D37F` | IS_SCREEN_FADED_OUT | - | BOOL | cam |
| `0x005D10DBF313339C` | IS_SCREEN_FADING_IN | h | BOOL | cam |
| `0x184772FFFD0C6410` | IS_SCREEN_FADING_OUT | h | BOOL | cam |
| `0x37FE7726C15C4CAF` | IS_SCRIPT_GLOBAL_SHAKING | h | BOOL | cam |
| `0x05D67639D16BE4A0` | IS_SPHERE_VISIBLE | Vector3 coords, float radius | BOOL | cam |
| `0xE3C5BF3D6B74C6CB` | POINT_CAM_AT_COORD | Cam cam, Vector3 coords | void | cam |
| `0xF8B2C59E03D79819` | POINT_CAM_AT_ENTITY | Cam cam, Entity entity, Vector3 vec2, BOOL p5 | void | cam |
| `0x631C84D85C0A271F` | POINT_CAM_AT_PED_BONE | Cam cam, Ped ped, int boneIndex, Vector3 coords, BOOL p6 | void | cam |
| `0x783E537074EA51D6` | SET_CAM_ACTIVE_WITH_INTERP | Cam camTo, Cam camFrom, int duration, int easeLocation, int easeRotation | void | cam |
| `0x59FFED67E470C31A` | SET_CAM_CONTROLS_MINI_MAP_HEADING | Cam cam, BOOL toggle | void | cam |
| `0x09CFDEEEA1CD7E84` | SET_CAM_FAR_CLIP | Cam cam, float farClip | void | cam |
| `0x77262BD6D89991A6` | SET_CAM_FOV | Cam cam, float fieldOfView | void | cam |
| `0x9BE7E061BA0276EC` | SET_CAM_MOTION_BLUR_STRENGTH | Cam cam, float strength | void | cam |
| `0x8D59EC9B56DBFD7D` | SET_CAM_NEAR_CLIP | Cam cam, float nearClip | void | cam |
| `0x47C2B2F55B844000` | SET_CAM_PARAMS | Cam cam, Vector3 pos, Vector3 rot, float fieldOfView, int p8, int graphType1, int graphType2, int rotationOrder, BOOL p12, BOOL p13 | void | cam |
| `0x3B5BB7C7A8F1CA0A` | SET_GAMEPLAY_CAM_SHAKE_AMPLITUDE | float amplitude | void | cam |
| `0x2FAF2B180658430A` | SHAKE_CAM | Cam cam, int type, float amplitude | void | cam |
| `0x5C4C3EF3514BE106` | SHAKE_CINEMATIC_CAM | int shakeType, float amount | void | cam |
| `0xCA838E0E35E4CF5C` | STOP_CAM_POINTING | Cam cam | void | cam |
| `0x8F99EB4F48733B4B` | STOP_CAM_SHAKING | Cam cam, BOOL p1 | void | cam |
| `0x6F049A061F21BC2D` | STOP_GAMEPLAY_CAM_SHAKING | BOOL p0 | void | cam |
| `0x30F1AEAC73838008` | STOP_RENDERING_SCRIPT_CAMS_USING_CATCH_UP | BOOL render, float p1, int p2, BOOL p3 | void | cam |
| `0x1A708DE222F483A5` | _IS_CAM_DATA_DICT_LOADED | int cameraDictionary | BOOL | cam |
| `0x389BC6BE95B2DDB0` | _LOAD_CAMERA_DATA_DICT | int cameraDictionary | void | cam |
| `0x11C1E06D679085AE` | _REACTIVATE_PED_HEADSHOT_EXECUTE_SLOWCAM | Ped ped, BOOL b1, BOOL p1 | void | cam |
| `0x0B0E404D1B486BA1` | _SET_CAM_DOF_PARAMS | Cam cam, Any* args | void | cam |
| `0xE48A98CDEE0CD449` | _SET_CAM_FOCUS_DISTANCE | Cam cam, float distance | void | cam |
| `0x6C6C9CD486741BC3` | _UNLOAD_CAMERA_DATA_DICT | int cameraDictionary | void | cam |
| `0x15B993B9A8320786` | CREATE_CAM | Hash camHash, BOOL p1 | i | camera |
| `0x2802AEBAB1981F49` | DESTROY_CAM | Cam cam, BOOL bScriptHostCam | - | camera |
| `0x89B028FBEAC52BA8` | DOES_CAM_EXIST | Cam cam | b | camera |
| `0x13D4BE90ACAD1FDA` | GET_FINAL_RENDERED_CAM_COORD | - | vec | camera |
| `0x1B6BD1B0CCD7EE98` | RENDER_SCRIPT_CAMS | BOOL render, BOOL ease, int easeTime, BOOL p3, BOOL p4, int renderingFlags | - | camera |
| `0x9EC7FF3778D6A435` | SET_CAM_ACTIVE | Cam cam, BOOL active | - | camera |
| `0x611B6219061182BE` | SET_CAM_COORD | Cam cam, Vector3 pos, BOOL b2 | - | camera |
| `0xF52878E69C20597E` | SET_CAM_ROT | Cam cam, Vector3 rot, int rotationOrder, BOOL b3 | - | camera |
| `0xAFADFAD6264CE4B9` | SHAKE_GAMEPLAY_CAM | int shakeName, float intensity | - | camera |
| `0xF800DCFF50A3EC2B` | _SET_FIRST_PERSON_VIEW | b | - | camera |
| `0x19A22EB794602C16` | _SET_GAMEPLAY_CAM_RELATIVE_ROTATION | vec rot | - | camera |
| `0x88FE2CC95483DAE3` | ADD_TO_CLOCK_TIME | int hours, int minutes, int seconds | - | clock |
| `0x3ABB7F5A20D02869` | GET_CLOCK_DAY_OF_MONTH | - | i | clock |
| `0x804CFF89B22FD2B3` | GET_CLOCK_DAY_OF_WEEK | - | i | clock |
| `0x3D4E6E6637D30DF7` | GET_CLOCK_HOURS | - | i | clock |
| `0x47DC2440B1E9DDCE` | GET_CLOCK_MINUTES | - | i | clock |
| `0x86154E53D2BB1703` | GET_CLOCK_MONTH | - | i | clock |
| `0x9D4A0F7F49EFE541` | GET_CLOCK_SECONDS | - | i | clock |
| `0x73B5B7451EC9235D` | GET_CLOCK_YEAR | - | i | clock |
| `0x587B1BAA6FCC752B` | GET_POSIX_TIME | int* month, int* day, int* hour, int* minute, Entity entity4 | void | clock |
| `0x6D40C881B2E5A6F3` | PAUSE_CLOCK | BOOL toggle, BOOL unused | - | clock |
| `0xA9D6BE1DFD52CF6D` | SET_CLOCK_DATE | int day, int month, int year | - | clock |
| `0x04D21127C5AD3A60` | SET_CLOCK_TIME | int hour, int minute, int second, BOOL b3 | - | clock |
| `0x78887E27C51AC622` | _ADD_TIME_TO_DATE_TIME | ptr datetime, i year, i month, i day, i hour, i minute, i second | - | clock |
| `0xE464B64A5E486E31` | _ADD_TIME_TO_DATE_TIME_2 | ptr datetime, i, i, i, i, i, i | - | clock |
| `0xB0C7B08B39252AA9` | _CONVERT_POSIX_TIME | i posix, ptr year, ptr month, ptr day, ptr hour, ptr minute, ptr second | - | clock |
| `0x96963E57B68D659A` | _CONVERT_POSIX_TIME_2 | i, i, ptr, ptr, ptr, ptr, ptr, ptr | - | clock |
| `0xED1BC94D87027417` | _GET_CLOCK_TOTAL_SECONDS | - | i | clock |
| `0xB900CCD4D815908B` | _GET_GAME_CLOCK_AS_POSIX | i, ptr, ptr, ptr, ptr, ptr, ptr | - | clock |
| `0xC2141194B0CD85A4` | _GET_GAME_CLOCK_AS_POSIX_2 | i | i | clock |
| `0xE140157F368C1995` | _IS_CLOCK_PAUSED | - | b | clock |
| `0x323021395B59566A` | _POSIX_TIME_SET_FIELD_A | ptr time, i | - | clock |
| `0x7C6034E238A3B554` | _POSIX_TIME_SET_FIELD_B | ptr time, i | - | clock |
| `0xAF864E5A1784B7A6` | _POSIX_TIME_SET_FIELD_C | ptr time, i | - | clock |
| `0xB973BE8AF0D5B150` | _POSIX_TIME_SET_FIELD_D | ptr time, i | - | clock |
| `0xC3A458699A45079D` | _POSIX_TIME_SET_FIELD_E | ptr time, i | - | clock |
| `0xCE7502732F028AF2` | _POSIX_TIME_SET_HOUR | ptr time, i hour | - | clock |
| `0x14C14198DE653C4E` | _POSIX_TIME_SUBTRACT_SECONDS | ptr time, i seconds | - | clock |
| `0xE0770B51E335258D` | _SET_CLOCK_TIME_FROM_SECONDS | i hour, i minute, i second | - | clock |
| `0x9D152BCB9D354824` | _COLLECTABLE_CATEGORY_GET_NUM_COLLECTABLES | Hash collectableCategory, Hash collectableSubcategory | int | collectable |
| `0x2FF01EA5AB9E37DE` | _COLLECTABLE_CATEGORY_GET_NUM_FOUND | Hash collectableCategory, Hash collectableSubcategory | int | collectable |
| `0xB6EC5FB8C59A0B7B` | _COLLECTABLE_CATEGORY_GET_NUM_TURNED_IN | Hash collectableCategory, Hash collectableSubcategory | int | collectable |
| `0xE5A161098DA2AD0D` | _COLLECTABLE_GET_CATEGORY | Hash collectableItem | Hash | collectable |
| `0xB2C37E9607C2C225` | _COLLECTABLE_GET_NUM_FOUND | Hash collectableItem | int | collectable |
| `0x2BB9115365FC0DD5` | _COLLECTABLE_GET_NUM_TURNED_IN | Hash collectableItem | int | collectable |
| `0x99A897B09FAD4B21` | _COLLECTABLE_GET_SUBCATEGORY | Hash collectableItem | Hash | collectable |
| `0x0C793668C159D1A9` | _COLLECTABLE_INCREMENT_NUM_FOUND | Hash collectableItem, int amount | void | collectable |
| `0x7DA68AEDA8F87B28` | DATABINDING_READ_INT | int p0 | int | databinding |
| `0xD1358F29436A2C51` | _DATABINDING_ADD_DATA_BOOL_BY_HASH | int p0, Hash p1, BOOL p2 | Hash | databinding |
| `0xA4497DA86744EBCB` | _DATABINDING_ADD_DATA_CONTAINER_BY_HASH | int p0, Hash p1 | Hash | databinding |
| `0x8717141B28246B54` | _DATABINDING_ADD_DATA_CONTAINER_FROM_PATH_BY_HASH | const char* p0, Hash p1 | Hash | databinding |
| `0x0BCAF521D9806AD8` | _DATABINDING_ADD_DATA_INT_BY_HASH | int p0, Hash p1, int p2 | Hash | databinding |
| `0x92832914A11042B4` | _DATABINDING_READ_DATA_BOOL | int p0 | BOOL | databinding |
| `0xFABE0D25F5166C72` | _DATABINDING_REMOVE_DATA_ENTRY | Hash entryId | void | databinding |
| `0x6EFB988F547774B4` | _DATABINDING_WRITE_DATA_BOOL | int p0, BOOL p1 | void | databinding |
| `0x14EA256C20AFB413` | _DATABINDING_WRITE_DATA_FLOAT | int p0, float p1 | void | databinding |
| `0xC8994726CCA3C094` | _DATABINDING_WRITE_DATA_INT | int p0, int p1 | void | databinding |
| `0x2B9FD3899FC53CA0` | PARSEDDATA_IS_FILE_LOADED | int fileHandle | BOOL | datafile |
| `0xAE6A18549414E972` | _PARSEDDATA_GET_NUM_CHILDREN | int p0, int p1 | int | datafile |
| `0xA0EA9D0D2682726F` | _PARSEDDATA_LOAD_FILE_HASH | Hash p0 | int | datafile |
| `0x3FA07E46ED6A980F` | _PARSEDDATA_UNLOAD_FILE | int fileHandle | void | datafile |
| `0x62632AEC5980F4FC` | PRINTBOOL | BOOL b0 | void | debug |
| `0x9610EA9C780FFA36` | PRINTFLOAT | float f0 | void | debug |
| `0xCF25848518D1DCB4` | PRINTINT | int i0 | void | debug |
| `0x5B0F1F5A271C2DD5` | PRINTSTRING | const char* str0 | void | debug |
| `0xBF463411DC335470` | PRINTVECTOR | Vector3 vec0 | void | debug |
| `0x8FF02DDB3D89C6BE` | VI_CRASH_NOW_INT | int i0 | void | debug |
| `0x2F379AA0F02C1306` | VI_CRASH_NOW_STRING | const char* str0 | void | debug |
| `0xCB9B2320262E3240` | DECOR_EXIST_ON | Entity entity, int propertyName | BOOL | decorator |
| `0x8E544E68210C0E4F` | DECOR_GET_BOOL | Entity entity, int propertyName | BOOL | decorator |
| `0x889D0264BB249D8D` | DECOR_GET_INT | Entity entity, int propertyName | int | decorator |
| `0x3F960D8D8DCAAD87` | DECOR_IS_REGISTERED_AS_TYPE | int propertyName, int type | BOOL | decorator |
| `0xB1C3C94CF4DAC29B` | DECOR_REGISTER | int propertyName, int type | void | decorator |
| `0x85F775E2D4580A78` | DECOR_REMOVE | Entity entity, int propertyName | BOOL | decorator |
| `0x64E3C88D01D91B9F` | DECOR_SET_BOOL | Entity entity, int propertyName, BOOL value | BOOL | decorator |
| `0xAD59F6F01770B280` | DECOR_SET_INT | Entity entity, int propertyName, int value | BOOL | decorator |
| `0x00850203F98E3E5C` | DECOR_SET_STRING | Entity entity, int propertyName, int value | BOOL | decorator |
| `0xD7B73299BFA908E6` | DECOR_SET_TIME | Entity entity, int propertyName, int timestamp | BOOL | decorator |
| `0x7748093DBA78C8B0` | _DECOR_REGISTER_NETWORKED | int propertyName, int type, BOOL isNetworked | void | decorator |
| `0x6F9A64F38E2B40A7` | GET_IS_LOADING_SCREEN_ACTIVE | - | BOOL | dlc |
| `0x2591839EDC08B3D0` | ADD_BLIP_FOR_ENTITY | Hash blipHash, Entity entity, Hash hash2, int i3, Vector3 vec4, BOOL b5 | i | entity |
| `0xCCC0F63B0EA170A2` | APPLY_FORCE_TO_ENTITY | Entity entity, int forceFlags, Vector3 coords, Vector3 off, int boneIndex, BOOL isDirectionRel, BOOL ignoreUpVec, BOOL isForceRel, BOOL p12, BOOL p13 | - | entity |
| `0xACCB24C8CE258313` | APPLY_FORCE_TO_ENTITY_CENTER_OF_MASS | Entity entity, int forceType, Vector3 coords, BOOL p5, BOOL isDirectionRel, BOOL isForceRel, BOOL p8 | void | entity |
| `0x54F86920946442C7` | ATTACH_ENTITY_TO_ENTITY | Entity entity1, Entity entity2, int boneIndex, Vector3 vec3, Vector3 vec4, BOOL p9, BOOL useSoftPinning, BOOL collision, BOOL isPed, int vertexIndex | - | entity |
| `0x5E9BCB7E49D65BC3` | ATTACH_ENTITY_TO_ENTITY_PHYSICALLY | Entity entity2, int p18 | void | entity |
| `0xB23102F044E65382` | CLEAR_ENTITY_LAST_DAMAGE_ENTITY | Entity entity | void | entity |
| `0x04C3BBD9F967B74C` | CREATE_MODEL_HIDE | Vector3 coords, float radius, Hash modelHash, BOOL b3, BOOL p5 | void | entity |
| `0x65554E822EC9F6F5` | CREATE_MODEL_HIDE_EXCLUDING_SCRIPT_OBJECTS | Vector3 coords, float radius, Hash modelHash, BOOL p5 | void | entity |
| `0xDF490A53EF4DDE7C` | CREATE_MODEL_SWAP | Vector3 coords, float radius, Hash originalModel, Hash newModel, BOOL p6 | void | entity |
| `0x18DF83E9A16B15F6` | DELETE_ENTITY | ptr entity | - | entity |
| `0x42E65B68B32C7387` | DELETE_ENTITY | Any* entity | void | entity |
| `0x4071352C9B321629` | DETACH_ENTITY | Entity entity, BOOL dynamic, BOOL collision | - | entity |
| `0x341ECCCD9DD4E67F` | DOES_ENTITY_BELONG_TO_THIS_SCRIPT | Entity entity | BOOL | entity |
| `0xD1F0E9882BD42914` | DOES_ENTITY_EXIST | Entity entity | BOOL | entity |
| `0x5650E9B5DFB780F2` | DOES_ENTITY_HAVE_DRAWABLE | Entity entity | BOOL | entity |
| `0x4D5F4AE35AED4C0E` | DOES_ENTITY_HAVE_PHYSICS | Entity entity | b | entity |
| `0xC2B0E577B36169B8` | FORCE_ENTITY_AI_AND_ANIMATION_UPDATE | Entity entity, BOOL p1 | void | entity |
| `0x294E68AB82610485` | FREEZE_ENTITY_POSITION | Entity entity, BOOL toggle | - | entity |
| `0x3C9102249E6EBDF6` | GET_CARRIABLE_ENTITY_STATE | Entity entity | Hash | entity |
| `0xB050D415E44AFE9D` | GET_ENTITY_ALPHA | Entity entity | int | entity |
| `0x61D7758C9D8ADFC7` | GET_ENTITY_ANIM_CURRENT_TIME | Entity entity, int animDict, int animName | f | entity |
| `0x75A99B7EA928EC77` | GET_ENTITY_ATTACHED_TO | Entity entity | Entity | entity |
| `0xF0BA562555D0522C` | GET_ENTITY_COLLISION_DISABLED | Entity entity | BOOL | entity |
| `0x6C660BB25792A0F9` | GET_ENTITY_COORDS | Entity entity, BOOL alive | vec | entity |
| `0xA44F6468DBED263F` | GET_ENTITY_FORWARD_VECTOR | Entity entity | Vector3 | entity |
| `0x91D0AAF83DCF226A` | GET_ENTITY_HEADING | Entity entity | f | entity |
| `0x158C3F087DC97878` | GET_ENTITY_HEALTH | Entity entity | i | entity |
| `0xBB8B4C8AD6921437` | GET_ENTITY_HEIGHT | Entity entity, Vector3 coords, BOOL atTop, BOOL inWorldCoords | float | entity |
| `0x5F709C16F2C4A451` | GET_ENTITY_HEIGHT_ABOVE_GROUND | Entity entity, BOOL b1 | f | entity |
| `0xD56B797C20DBF2F3` | GET_ENTITY_LOD_DIST | Entity entity | int | entity |
| `0x17CDB10CB8FF5BE9` | GET_ENTITY_MAX_HEALTH | Ped ped | i | entity |
| `0x92E8F3C3EA28A89F` | GET_ENTITY_MAX_HEALTH | Entity entity, BOOL p1 | int | entity |
| `0x6DEF2C9A2589560C` | GET_ENTITY_MODEL | Entity entity | Hash | entity |
| `0xF47CF152597E83EE` | GET_ENTITY_PLAYER_IS_FREE_AIMING_AT | int i0, Any* entity | b | entity |
| `0x492847A4521D779D` | GET_ENTITY_POPULATION_TYPE | Entity entity | i | entity |
| `0x2EDAE1E0ED4ED0A7` | GET_ENTITY_QUATERNION | Vector3 vec0, Vector3* x, float* y, float* z, float* w | void | entity |
| `0x3CD34B701F635079` | GET_ENTITY_ROTATION | Entity entity, int rotationOrder | vec | entity |
| `0x9749C5EA51F1FB46` | GET_ENTITY_ROTATION_VELOCITY | Vector3 vec0 | vec | entity |
| `0x5B4D4934A2E49B9E` | GET_ENTITY_SCRIPT | Entity entity | Hash | entity |
| `0x5ACC207E04945AEF` | GET_ENTITY_SPEED | Entity entity | f | entity |
| `0x95BE623A0D24F67E` | GET_ENTITY_SPEED_VECTOR | Vector3 vec0, BOOL relative | vec | entity |
| `0xC02617CEB5883C08` | GET_ENTITY_SUBMERGED_LEVEL | Entity entity | float | entity |
| `0x5B994B1F68096953` | GET_ENTITY_TYPE | Entity entity | i | entity |
| `0xAE9F3C41A9C67419` | GET_ENTITY_UPRIGHT_VALUE | Entity entity | f | entity |
| `0x0BAB99D665EFF0E3` | GET_IS_ANIMAL | Entity entity | BOOL | entity |
| `0xD6BD37C27B33065E` | GET_MATCHING_ENTITIES | Volume volume, ItemSet itemSet, int entityType, int p3, Hash p4, const char* p5 | int | entity |
| `0xD3651963B68394E5` | GET_OFFSET_FROM_ENTITY_GIVEN_WORLD_COORDS | Entity entity, Vector3 pos | Vector3 | entity |
| `0x4F1ED7B7E7660CD7` | GET_OFFSET_FROM_ENTITY_IN_WORLD_COORDS | Entity entity, Vector3 offset | Vector3 | entity |
| `0xCB97E35A7D305AF1` | GET_WORLD_POSITION_OF_ENTITY_BONE | Entity entity, int boneIndex | Vector3 | entity |
| `0xBFA0B5F8A7AE33B7` | HAS_ANIM_EVENT_FIRED | Entity entity, Hash actionHash | BOOL | entity |
| `0xAD4630A3414E9FF6` | HAS_COLLISION_LOADED_AROUND_ENTITY | Entity entity | BOOL | entity |
| `0xEC63BA54940423B9` | HAS_COLLISION_LOADED_AROUND_POSITION | Vector3 vec0 | BOOL | entity |
| `0x7F32DC598C4489C7` | HAS_ENTITY_BEEN_DAMAGED_BY_ANY_OBJECT | Entity entity | BOOL | entity |
| `0xD2AD278166CB163B` | HAS_ENTITY_BEEN_DAMAGED_BY_ANY_PED | Entity entity | BOOL | entity |
| `0x219A3BDC96A283D9` | HAS_ENTITY_BEEN_DAMAGED_BY_ANY_VEHICLE | Entity entity | BOOL | entity |
| `0xEEBC537984918413` | HAS_ENTITY_BEEN_DAMAGED_BY_ENTITY | Entity entity1, Entity entity2, BOOL p2, BOOL p3 | BOOL | entity |
| `0x394591B3F36240B7` | HAS_ENTITY_CLEAR_LOS_TO_COORD | Entity entity, Vector3 coords, BOOL b2, BOOL flags | BOOL | entity |
| `0xD2DC5E5303200848` | HAS_ENTITY_CLEAR_LOS_TO_ENTITY | Entity entity1, Entity entity2, BOOL b2, BOOL traceType | BOOL | entity |
| `0x38B06F0020E78AE1` | HAS_ENTITY_COLLIDED_WITH_ANYTHING | Entity entity | BOOL | entity |
| `0x5C8A0210F5D85AB9` | IS_ENTITY_AN_OBJECT | Entity entity | b | entity |
| `0x40A63F48119529C5` | IS_ENTITY_ATTACHED | Entity entity | BOOL | entity |
| `0x870FE54CCF93E09E` | IS_ENTITY_ATTACHED_TO_ANY_OBJECT | Entity entity | BOOL | entity |
| `0x12D3576537BEEAC2` | IS_ENTITY_ATTACHED_TO_ANY_PED | Entity entity | BOOL | entity |
| `0xD18C98B6ED2091F2` | IS_ENTITY_ATTACHED_TO_ANY_VEHICLE | Entity entity | BOOL | entity |
| `0x6B68FAC1EAB5C3AD` | IS_ENTITY_ATTACHED_TO_ENTITY | Entity from, Entity to | BOOL | entity |
| `0xFD16B8E7A1A7CBD9` | IS_ENTITY_AT_COORD | Entity entity, Vector3 vec1, Vector3 vec2, BOOL p7, BOOL p8, int p9 | BOOL | entity |
| `0x7C85D8093FA80FD4` | IS_ENTITY_AT_ENTITY | Entity entity1, Entity entity2, Vector3 vec2, BOOL p5, BOOL p6, int p7 | BOOL | entity |
| `0xB24B442EEC7E6F09` | IS_ENTITY_A_MISSION_ENTITY | Entity entity | b | entity |
| `0x18AFB44582A4E077` | IS_ENTITY_DEAD | Entity entity | BOOL | entity |
| `0xB68DFF497791C813` | IS_ENTITY_IN_AIR | Entity entity | BOOL | entity |
| `0xF5E9E6C1F3D9CB3B` | IS_ENTITY_IN_AREA | Entity entity, Vector3 vec1, Vector3 vec2, BOOL p7, BOOL p8, int p9 | BOOL | entity |
| `0x53BB98DC221A3EDA` | IS_ENTITY_IN_WATER | Entity entity | BOOL | entity |
| `0x7B9BA9DBEBFE7717` | IS_ENTITY_OCCLUDED | Entity entity | BOOL | entity |
| `0x31DA83C1E4283C8E` | IS_ENTITY_ON_FIRE | Entity entity | b | entity |
| `0x272487E09EC3EA2A` | IS_ENTITY_ON_SCREEN | Entity entity | BOOL | entity |
| `0x593B6EB7211B62A3` | IS_ENTITY_PLAYING_ANIM | Entity entity, int animDict, int animName, int taskFlag | b | entity |
| `0x5F09479E79B97520` | IS_ENTITY_STATIC | Entity entity | BOOL | entity |
| `0xB3C37BDC65DCFB59` | IS_ENTITY_TOUCHING_ENTITY | Entity entity, Entity targetEntity | BOOL | entity |
| `0x21468974D51C1437` | IS_ENTITY_TOUCHING_MODEL | Entity entity, Hash modelHash | BOOL | entity |
| `0x2B04D9A709095027` | IS_ENTITY_UPRIGHT | Entity entity, float angle | BOOL | entity |
| `0xBE5526B5EF621C25` | IS_ENTITY_UPSIDEDOWN | Entity entity | b | entity |
| `0x805BFB3500369134` | IS_ENTITY_VISIBLE | Entity entity | BOOL | entity |
| `0x1880CDE50DEC38DB` | IS_ENTITY_VISIBLE_TO_SCRIPT | Entity entity | BOOL | entity |
| `0x23CEEE22A1E33D17` | IS_ENTITY_WAITING_FOR_WORLD_COLLISION | Entity entity | BOOL | entity |
| `0x6AB078F6E00BBE28` | IS_MAP_ENTITY_PINNED | int p0 | BOOL | entity |
| `0x75B661AD90CF97DA` | PIN_CLOSEST_MAP_ENTITY | Hash modelHash, Vector3 coords, int flags | int | entity |
| `0x6188D2D66A786EC4` | PLACE_ENTITY_ON_GROUND_PROPERLY | Entity entity, BOOL p1 | BOOL | entity |
| `0x8909DEC5C0C7567A` | REMOVE_MODEL_HIDE | Vector3 coords, float radius, Hash modelHash, BOOL p5 | void | entity |
| `0x5EB347E87DB1E3D9` | REMOVE_MODEL_SWAP | Vector3 coords, float radius, Hash originalModel, Hash newModel, BOOL p6 | void | entity |
| `0xB88626548BB4610B` | RESET_ENTITY_ALPHA | Entity entity | - | entity |
| `0xA1F17A1773FC3294` | SCRIPT_OVERRIDE_ENTITY_LOOT_TABLE_PERMANENT | Entity entity, Hash lootTable | BOOL | entity |
| `0x057706287F9B98BB` | SET_CAN_AUTO_VAULT_ON_ENTITY | Entity entity, BOOL toggle | void | entity |
| `0xF706C3B3DB512D59` | SET_CAN_CLIMB_ON_ENTITY | Entity entity, BOOL toggle | void | entity |
| `0xE2618458F20896D4` | SET_ENTITY_ALPHA | Entity entity, int alphaLevel, BOOL skin | - | entity |
| `0x6C024422F1CAC1EA` | SET_ENTITY_ANGULAR_VELOCITY | Entity entity, Vector3 coords | - | entity |
| `0xF7D1A79123E63D77` | SET_ENTITY_AS_MISSION_ENTITY | Entity entity, BOOL bScriptHostObject, BOOL bGrabFromOtherScript | void | entity |
| `0xE9D4698BB68E2D07` | SET_ENTITY_AS_NO_LONGER_NEEDED | Any* entity | void | entity |
| `0x46F179E0F2F92ADD` | SET_ENTITY_CAN_BE_DAMAGED | Entity entity, BOOL toggle | - | entity |
| `0x79B61FEAF10E504E` | SET_ENTITY_CAN_BE_DAMAGED_BY_RELATIONSHIP_GROUP | Entity entity, BOOL bCanBeDamaged, Hash relGroup | void | entity |
| `0xD7B2F04892F60CD1` | SET_ENTITY_CAN_BE_TARGETED_WITHOUT_LOS | Entity entity, BOOL toggle | void | entity |
| `0xB7EC78A51FA7F137` | SET_ENTITY_COLLISION | Entity entity, BOOL toggle, BOOL keepPhysics | - | entity |
| `0xF6BAC47309907DF6` | SET_ENTITY_COLLISION | Entity entity, BOOL b1, BOOL toggle, BOOL keepPhysics | void | entity |
| `0xA3DF0FC3F6E71CA9` | SET_ENTITY_COORDS | Entity entity, Vector3 vec1, float heading, BOOL p5, BOOL p6, float f5 | - | entity |
| `0xF9F5FD94F97BC258` | SET_ENTITY_COORDS | Entity entity, Vector3 vec1, BOOL xAxis, BOOL yAxis, BOOL zAxis, BOOL clearArea, float f6 | void | entity |
| `0x53E25C7ADC65CCAE` | SET_ENTITY_COORDS_NO_OFFSET | Entity entity, Vector3 vec1, BOOL xAxis, BOOL yAxis, BOOL zAxis, float f5 | - | entity |
| `0x09931CBB0403BB8C` | SET_ENTITY_DYNAMIC | Entity entity, BOOL toggle | void | entity |
| `0x5EF7C058F31248D7` | SET_ENTITY_HAS_GRAVITY | Entity entity, BOOL toggle | void | entity |
| `0xBA3B9AE430D463F9` | SET_ENTITY_HEADING | Entity entity, float heading | - | entity |
| `0x742054EA53D89812` | SET_ENTITY_HEALTH | Entity entity, int healthAmount, Entity entityKilledBy, BOOL b3, BOOL b4 | - | entity |
| `0x3BD903475A3C78C9` | SET_ENTITY_INVINCIBLE | Entity entity, BOOL toggle | - | entity |
| `0xBB34DE76F5A2E8F3` | SET_ENTITY_IS_TARGET_PRIORITY | Entity entity, BOOL p1 | void | entity |
| `0x470123D0D1D2BAAB` | SET_ENTITY_LIGHTS | Entity entity | void | entity |
| `0x12B7F8D164611CE5` | SET_ENTITY_LOAD_COLLISION_FLAG | Entity entity, BOOL toggle | void | entity |
| `0x58378840A04BF80F` | SET_ENTITY_LOD_DIST | Entity entity, int value | void | entity |
| `0x7A68274AE9918309` | SET_ENTITY_MAX_HEALTH | Entity entity, int value | void | entity |
| `0x92685101D5F8B3BF` | SET_ENTITY_MAX_SPEED | Entity entity, float speed | void | entity |
| `0x7C4165E239B1A688` | SET_ENTITY_NOWEAPONDECALS | Entity entity, BOOL p1 | void | entity |
| `0x7DDC3C721FC840F9` | SET_ENTITY_NO_COLLISION_ENTITY | Entity entity1, Entity entity2, BOOL thisFrameOnly | void | entity |
| `0xCF6A2BCFB8CA6797` | SET_ENTITY_ONLY_DAMAGED_BY_PLAYER | Entity entity, BOOL toggle | void | entity |
| `0x0F522EFB93E0955D` | SET_ENTITY_ONLY_DAMAGED_BY_RELATIONSHIP_GROUP | Entity entity, BOOL p1, Hash relationshipGroup | void | entity |
| `0x9076F4470511F663` | SET_ENTITY_PROOFS | Entity entity, int proofsBitset, BOOL specialFlag | - | entity |
| `0x0121BBE16337CEB2` | SET_ENTITY_ROTATION | Entity entity, Vector3 vec1, int rotationOrder, BOOL p5 | - | entity |
| `0x09FD360B8BF34B0C` | SET_ENTITY_SHOULD_FREEZE_WAITING_ON_COLLISION | Entity entity, BOOL toggle | void | entity |
| `0xB47B9FED1E77D95E` | SET_ENTITY_TRAFFICLIGHT_OVERRIDE | Entity entity, int state | void | entity |
| `0x91692E90E3664484` | SET_ENTITY_VELOCITY | Entity entity, Vector3 coords | - | entity |
| `0x37B27ED0E86B4B03` | SET_ENTITY_VISIBLE | Entity entity, BOOL toggle | void | entity |
| `0x7CD027BC15860A21` | SET_ENTITY_VISIBLE | ent, b, b | - | entity |
| `0xA45A5C19C51DD214` | SET_OBJECT_AS_NO_LONGER_NEEDED | Any* object | void | entity |
| `0xC9AB631CDA6A22BD` | SET_PED_AS_NO_LONGER_NEEDED | Any* ped | void | entity |
| `0xBE729DC69D64058B` | SET_VEHICLE_AS_NO_LONGER_NEEDED | Any* vehicle | void | entity |
| `0xC556D3E2BE065033` | SET_WAIT_FOR_COLLISIONS_BEFORE_PROBE | Entity entity, BOOL toggle | void | entity |
| `0x5BB297DD3B238BE7` | START_ENTITY_FIRE | Entity entity, float intensity, int boneIndex, int fireFlags | - | entity |
| `0x79216EA6879A6E26` | STOP_ENTITY_ANIM | Entity entity, int animation, int animGroup, float p3 | void | entity |
| `0xCA847381CFB51BD1` | TASK_FOLLOW_TO_OFFSET_OF_ENTITY | Ped ped, Entity entity, Vector3 offset, float movementSpeed, int timeout, float stoppingRange, BOOL p9, BOOL walkOnly, BOOL p11, BOOL p12, BOOL p13 | - | entity |
| `0x14F2E77D95F8EDBA` | TASK_GO_TO_ENTITY | Entity entity, Entity target, int duration, float moveBlendRatio, float slowDownDistance | - | entity |
| `0x27306B56B7FA2D4E` | VI_GET_ENTITY_BONE_POSITION_PACKED | Entity entity0, int i1 | Vector3 | entity |
| `0x6C00D67ECAB9054D` | WOULD_ENTITY_BE_OCCLUDED | Hash entityModelHash, Vector3 coords, BOOL p4 | BOOL | entity |
| `0xAFC7210CE526DD54` | _ADD_ENTITY_TRACKING_TRAILS | Entity entity | void | entity |
| `0xCDE1A593D6456087` | _CREATE_FOOTPATH_TRAIL | Entity p0, int waypointRecord, BOOL bUseSnowOffset, float p3, float p4, BOOL p5, float p6, float p7, float p8, float p9, BOOL p10, BOOL bInit | BOOL | entity |
| `0x50E65678F2F24D49` | _DELETE_CARRIABLE | Any* entity | void | entity |
| `0xF272CA4D7752933E` | _DOES_THREAD_OWN_THIS_ENTITY | Entity entity | BOOL | entity |
| `0x3197B0F710D26128` | _FIND_ENTITY_LOOTING_PED | Entity entity | Ped | entity |
| `0x9DDC7D7B92A7E980` | _GET_COLLISION_INTENSITY | Entity entity | float | entity |
| `0x0F04157E0D2A0329` | _GET_DISTANCE_ENTITY_TO_COORD | ent, vec, f | f | entity |
| `0xD0BFF476779E8E5E` | _GET_ENTITIES_IN_VOLUME | Volume volume, ItemSet itemSet, int entityType | int | entity |
| `0xF9ACE1E1A64A83B4` | _GET_ENTITIES_NEAR_POINT | Vector3 coords, float radius, ItemSet itemSet, int p5 | int | entity |
| `0x0D0FFA028A20618C` | _GET_ENTITY_CAN_BE_DAMAGED | Entity entity | b | entity |
| `0x87A9219D7F7F889B` | _GET_ENTITY_CARRYING_FLAG | Entity entity, int flagId | BOOL | entity |
| `0x7704EFEB6CA5CF55` | _GET_ENTITY_FORWARD_VECTOR_YX | Vector3 vec0 | Vector3 | entity |
| `0x05EF7715930F2528` | _GET_ENTITY_PROOFS | Entity entity | i | entity |
| `0xE85EAEBA0C025659` | _GET_ENTITY_WORLD_POSITION_OF_DIMENSIONS | Vector3 vec0, Vector3* minimum, Vector3* maximum | void | entity |
| `0x8D09B8C0C54C5889` | _GET_HEADING_OF_ENTITY_BONE | Entity entity, int boneIndex, BOOL p2, int p3 | Vector3 | entity |
| `0x9ED3B6563CB95AB9` | _GET_IS_BIRD | Entity entity | BOOL | entity |
| `0x1B73B694CB0FF758` | _GET_OPTIMAL_CARRY_CONFIG | Entity entity, int index | Hash | entity |
| `0x447C2625B8CA1D5B` | _GET_PINNED_MAP_ENTITY | int p0 | Entity | entity |
| `0x59E344EF18B41429` | _IS_ENTITY_AN_OBJECT_2 | ent | b | entity |
| `0xA848BFF0F7C2B682` | _IS_ENTITY_FROZEN | Entity entity | BOOL | entity |
| `0xFD17A8A9721BE166` | _IS_ENTITY_FULLY_LOOTED | Entity entity | BOOL | entity |
| `0x4B42F2AA7A8534F5` | _IS_ENTITY_ON_TRAIN_TRACK | Entity entity | BOOL | entity |
| `0xD043456D3733248E` | _IS_TRACKED_ENTITY_VISIBLE | Entity entity | BOOL | entity |
| `0xBD3E412C555348BB` | _PIN_MAP_ENTITY | Entity entity | int | entity |
| `0xC5B54E29C0F739E9` | _REQUEST_ENTITY_VISIBILITY_TRACKING | Entity entity | void | entity |
| `0x2142081B5B71B7FE` | _SET_CARRIABLE_PICKUP_LIGHT | Entity entity, BOOL toggle | void | entity |
| `0x30B8EEA2E700CEEF` | _SET_ENTITY_CARRYING_FLAG | Entity entity, int flagId, BOOL value | void | entity |
| `0x3BF3E1677C6F8AE2` | _SET_ENTITY_COLLISION_2 | Entity entity0, BOOL p0, BOOL p1 | - | entity |
| `0x41ED1695DFC41002` | _SET_ENTITY_COORDS_AND_HEADING | Entity entity, Vector3 vec1, float heading, BOOL xAxis, BOOL yAxis, float f5 | void | entity |
| `0x9D8C4DD8A91F8CA2` | _SET_ENTITY_DISABLE_FIRE | Entity entity, BOOL toggle | void | entity |
| `0xBBFB173656E19306` | _SET_ENTITY_FADE_IN | Entity entity | void | entity |
| `0x700167729430A0C2` | _SET_ENTITY_FULLY_LOOTED | Entity entity, BOOL looted | void | entity |
| `0xD770CEF9B796C4AF` | _SET_ENTITY_HIGHLIGHT | ent, b, vec colour | - | entity |
| `0xE43A0FAFD2A6321A` | _SET_ENTITY_HIGHLIGHT_SCALE | f | - | entity |
| `0xE2F865451423ED79` | _SET_ENTITY_LIGHTS_ENABLED | Entity entity, BOOL toggle | void | entity |
| `0x46014ACA5080CF66` | _SET_ENTITY_LOCKON_POINT_OFFSET | Entity entity, Vector3 offset | void | entity |
| `0xF572D40E6E37C972` | _SET_ENTITY_MATERIAL_TINT | ent, i r, i g, i b | - | entity |
| `0xAC03F3022BA44764` | _SET_ENTITY_ROTATION_PARALLEL_TO_LINE | Entity entity, Vector3 vec1, Vector3 vec2, BOOL p7 | void | entity |
| `0x734164F8B4BC9453` | _SET_ENTITY_THREAT_TIER | Entity entity, int tier, BOOL p2 | void | entity |
| `0x4D610E569969AA00` | _SET_MATERIAL_FILL_LEVEL_FOR_ENTITY | Entity entity, int expressionType, int dofName, float fillState | void | entity |
| `0xC812A8A62D46387A` | _UNPIN_MAP_ENTITY | int pinId | void | entity |
| `0xF9F29CAB624B81E9` | IS_SHOCKING_EVENT_IN_SPHERE | int eventType, Vector3 coords, float radius | BOOL | event |
| `0xD546F23B2B85E973` | REMOVE_ALL_SHOCKING_EVENTS | BOOL p0 | void | event |
| `0xAC7B6F4BEE778C22` | REMOVE_ALL_SHOCKING_EVENTS_OF_TYPE | Hash eventType, BOOL p1 | void | event |
| `0xAC5CBAA61744C33D` | REMOVE_SHOCKING_EVENT | ScrHandle event | BOOL | event |
| `0x3224705B751D067E` | SET_DECISION_MAKER | Ped ped, Hash name | void | event |
| `0x7C7049199463A3C7` | SET_DECISION_MAKER_TO_DEFAULT | Ped ped | void | event |
| `0x9BB568019F752C95` | _ADD_MODEL_TO_EVENT_MONITOR | Hash model, BOOL p1, BOOL p2 | void | event |
| `0xC465D7B835ECEA3C` | _CREATE_SHOCKING_EVENT | Any* args | ScrHandle | event |
| `0x391E1C575270DBDB` | _EVENT_FLUSH_ALL_EVENT_TRACKERS | Ped ped | void | event |
| `0x315A427E7DD5FFE4` | _EVENT_GET_SOURCE_ENTITY_FROM_EVENT | Ped entity, Hash eventType, int p2, int p3 | Entity | event |
| `0x916B012A395823AB` | _EVENT_GET_TIME_SINCE_EVENT | Ped entity, Hash eventType, int p2, int p3 | int | event |
| `0xC2C39DAF44E1BE22` | _SET_EVENT_TRACKER_FOR_PED | Ped ped, int eventName, int p2 | void | event |
| `0x6256DACF8290A709` | ADD_EXPLOSION | Vector3 coords, int explosionType, float damageScale, BOOL isAudible, BOOL isInvisible, float cameraShake | void | fire |
| `0xC5985661AC45DA60` | ADD_EXPLOSION_WITH_USER_VFX | Vector3 coords, int explosionType, Hash explosionFx, float damageScale, BOOL isAudible, BOOL isInvisible, float cameraShake | void | fire |
| `0x9B2B2FE927B56E85` | ADD_OWNED_EXPLOSION | Ped ped, Vector3 coords, int explosionType, float damageScale, BOOL isAudible, BOOL isInvisible, float cameraShake | - | fire |
| `0x80BB7D9E49B9049A` | GET_CLOSEST_FIRE_POS | Vector3* outPosition, Vector3 coords | BOOL | fire |
| `0x0519E1F7069E8439` | GET_NUMBER_OF_FIRES_IN_RANGE | Vector3 coords, float radius | int | fire |
| `0x4005500F26917D51` | IS_EXPLOSION_ACTIVE_IN_AREA | int explosionType, Vector3 vec1, Vector3 vec2 | BOOL | fire |
| `0xEC5DA52C7C6E45BC` | IS_EXPLOSION_IN_AREA | int explosionType, Vector3 vec1, Vector3 vec2 | b | fire |
| `0x27D3446F29D227B9` | IS_EXPLOSION_IN_SPHERE | int explosionType, Vector3 coords, float radius | b | fire |
| `0xFBAFC777947C9E81` | START_SCRIPT_FIRE | Vector3 coords, float p4, const char* soundsetName, float p7, int p8 | FireId | fire |
| `0x42BDE8F724C70DB8` | STOP_FIRE_IN_RANGE | Vector3 coords, float radius | void | fire |
| `0x2308366D5BBABA6D` | _IS_ENTITY_BEING_DAMAGED_BY_FIRE | Entity entity | BOOL | fire |
| `0x3F29A69C323DACAA` | _IS_ENTITY_CONSUMED_BY_FIRE | Entity entity | BOOL | fire |
| `0x49C2A82A199DB28E` | _IS_EXPLOSION_IN_AREA_3 | ptr, i | i | fire |
| `0x3036EF851DB7DD5B` | _IS_EXPLOSION_IN_VOLUME | int explosionType, Volume volume | BOOL | fire |
| `0xB5C699FCE3E66C7D` | GET_ANIMAL_TUNING_BOOL_PARAM | Ped animal, int index | BOOL | flock |
| `0x05A68E78600E1FBD` | SET_ANIMAL_TUNING_BOOL_PARAM | Ped animal, int index, BOOL value | void | flock |
| `0x8688DBB03425DD37` | SET_ANIMAL_TUNING_FLOAT_PARAM | Ped animal, int index, float value | void | flock |
| `0x320C3FF45146827B` | _SET_ANIMAL_IS_WILD | Ped ped, int toggle | void | flock |
| `0x2FC2D1758CCAB049` | ADD_PETROL_TRAIL_DECAL_INFO | Vector3 coords, float p3 | void | graphics |
| `0xA88BA18B05AF086D` | ADD_VEG_MODIFIER_SPHERE | Vector3 coords, float radius, int modType, int flags, Entity entity4 | int | graphics |
| `0x64792738A6157FF8` | ANIMPOSTFX_IS_PRELOADING_BY_STACKHASH | Hash effectNameHash | BOOL | graphics |
| `0x9A94E2D4E005DF1F` | BEGIN_CREATE_MISSION_CREATOR_PHOTO_PREVIEW | h | BOOL | graphics |
| `0x5FE4CB1E5EA4003F` | BEGIN_TAKE_HIGH_QUALITY_PHOTO | h | BOOL | graphics |
| `0xA839634604BFA34C` | CREATE_TRACKED_POINT | h | Hash | graphics |
| `0xEF6070E3C85A66DD` | DESTROY_TRACKED_POINT | int point | void | graphics |
| `0x9A14672A29C1B934` | DOES_LATEST_BRIEF_STRING_EXIST | int p0 | BOOL | graphics |
| `0xC55C0C33D58CEC75` | DRAW_BINK_MOVIE | int binkMovie, float p1, float p2, float p3, float p4, float p5, int r, int g, int b, int a | void | graphics |
| `0xF206D80B2D261FB3` | DRAW_LIGHT_WITH_RANGE | Vector3 pos, int colorR, int colorG, int colorB, float range, float intensity | - | graphics |
| `0x9F47B86CD5A28148` | DRAW_SPRITE | h txd, h texture, f x, f y, f w, f h, f heading, i r, i g, i b, i a | - | graphics |
| `0xCBF612621AD6D7E4` | ENABLE_MOVIE_SUBTITLES | BOOL toggle | void | graphics |
| `0x03A0BBFA38903B3D` | FORCE_EXPOSURE_READBACK | int toggle | void | graphics |
| `0xC690FFD52BAAB827` | FREE_MEMORY_FOR_HIGH_QUALITY_PHOTO | h | void | graphics |
| `0xB7AE79EB148BBA50` | GET_ACTUAL_SCREEN_RESOLUTION | int* x, int* y | void | graphics |
| `0x3374F13934AF2850` | GET_SCREEN_COORD_FROM_WORLD_COORD | Vector3 world, float* screenX, float* screenY | BOOL | graphics |
| `0x8BF6DC7C2999C13C` | GET_STATUS_OF_SAVE_HIGH_QUALITY_PHOTO | h | int | graphics |
| `0x8BF742F34D776B32` | GET_STATUS_OF_SORTED_LIST_OPERATION | h | int | graphics |
| `0xC334E8DAB5C258B3` | GET_STATUS_OF_TAKE_HIGH_QUALITY_PHOTO | h | int | graphics |
| `0x6C1D4C2C58FAC6BD` | GET_TIMECYCLE_MODIFIER_INDEX | h | int | graphics |
| `0xCEA3CA9CBC0E6009` | GET_TV_VOLUME | h | float | graphics |
| `0x52ABE06D336CE110` | GET_USINGNIGHTVISION | h | BOOL | graphics |
| `0x0B15CA92A2856813` | GET_USINGSEETHROUGH | h | BOOL | graphics |
| `0x6EC70A299A448D0D` | HAS_NAMED_PTFX_ASSET_LOADED | Hash fxNameHash | b | graphics |
| `0xEA604B72344FA945` | IS_TRACKED_POINT_VISIBLE | int point | BOOL | graphics |
| `0x778CB5815BD120E1` | QUEUE_OPERATION_TO_CREATE_SORTED_LIST_OF_PHOTOS | h | BOOL | graphics |
| `0xD14F4477B658DFAA` | REMOVE_DECAL | int decal | void | graphics |
| `0x1FFECEBF04768D45` | REMOVE_DECALS_FROM_OBJECT | Object obj | void | graphics |
| `0x28D1EA2EEAD34512` | REMOVE_DECALS_FROM_VEHICLE | Vehicle vehicle | void | graphics |
| `0xFD6FD4BF7921A605` | REMOVE_DECALS_IN_RANGE | Vector3 coords, float range | void | graphics |
| `0x359DC497784A6FA1` | REMOVE_PARTICLE_FX_IN_RANGE | Vector3 coords, float radius | void | graphics |
| `0xFC04985D630E7C93` | REMOVE_VEG_MODIFIER_SPHERE | int vegModifierHandle, BOOL p1 | void | graphics |
| `0x80843699C4B400F2` | REMOVE_VEHICLE_CREW_EMBLEM | Vehicle vehicle, int p1 | void | graphics |
| `0x43F2B1700D4DCAC4` | REQUEST_NAMED_PTFX_ASSET | Hash fxNameHash | - | graphics |
| `0x7564A64B94C1FF5E` | REQUEST_STREAMED_TEXTURE_DICT | const char* textureDict, BOOL p1 | void | graphics |
| `0x0818D210D8B4C254` | RESET_PARTICLE_FX_OVERRIDE | int name | void | graphics |
| `0x8949756EA89C6027` | SAVE_HIGH_QUALITY_PHOTO | BOOL unused | BOOL | graphics |
| `0xDCB08FAB77879189` | SET_PARTICLE_FX_LOOPED_ALPHA | int ptfxHandle, float alpha | void | graphics |
| `0x4F05327FC98B0C76` | SET_PARTICLE_FX_LOOPED_EVOLUTION | int ptfxHandle, int propertyName, float amount, BOOL noNetwork | void | graphics |
| `0x25F5285564FB2B8E` | SET_PARTICLE_FX_LOOPED_FAR_CLIP_DIST | int ptfxHandle, float range | void | graphics |
| `0x36B017C42C5B56A0` | SET_PARTICLE_FX_LOOPED_OFFSETS | int ptfxHandle, Vector3 coords, Vector3 rot | void | graphics |
| `0x672F6C48E561E3F2` | SET_PARTICLE_FX_LOOPED_SCALE | int ptfxHandle, float scale | void | graphics |
| `0x58FD9315175CA6C7` | SET_PARTICLE_FX_NON_LOOPED_ALPHA | float alpha | void | graphics |
| `0x9A885CA49F47A412` | SET_PARTICLE_FX_NON_LOOPED_COLOUR | float r, float g, float b | void | graphics |
| `0x6163816A418EE5E9` | SET_PARTICLE_FX_OVERRIDE | int oldAsset, int newAsset | void | graphics |
| `0xE374C7EB303387C6` | SET_SCRIPT_GFX_DRAW_ORDER | int drawOrder | void | graphics |
| `0xF0738B2F5AC37282` | SET_SKIDMARK_RANGE_SCALE | float scale | void | graphics |
| `0xDF6B189FEBC2F881` | SET_TIMECYCLE_MODIFIER | h modifier | - | graphics |
| `0x3AB3C0C80248B363` | SET_TIMECYCLE_MODIFIER_STRENGTH | float strength | - | graphics |
| `0xBFB2B0D309025C2B` | SET_TRACKED_POINT_INFO | int point, Vector3 coords, float radius | void | graphics |
| `0xDF26AA2B44938F80` | SET_TRANSITION_OUT_OF_TIMECYCLE_MODIFIER | float strength | void | graphics |
| `0x0B7E27F3006D85F6` | SET_TRANSITION_TIMECYCLE_MODIFIER | int modifierName, float transition | void | graphics |
| `0xAFB0FFCEB90DB929` | START_PETROL_TRAIL_DECALS | int p0, float p1 | void | graphics |
| `0xF774ECC4DD68F0C5` | STOP_PARTICLE_FX_LOOPED | int ptfxHandle, BOOL p1 | void | graphics |
| `0x7FD1CCEAE434BF6D` | UI3DSCENE_CLEAR_PATCHED_DATA | h | void | graphics |
| `0x3DCB22ED5EF24F80` | USE_PARTICLE_FX_ASSET | int name | - | graphics |
| `0x4DBA312A4981EA48` | WASH_DECALS_FROM_VEHICLE | Vehicle vehicle, float p1 | void | graphics |
| `0xA46CA2766B1A6B7D` | WASH_DECALS_IN_RANGE | Vector3 coords, float range, float p4 | void | graphics |
| `0x59FEB2B005D13387` | _ADD_BLOOD_POOL | Vector3 coords, BOOL unused | void | graphics |
| `0x0C1416C020317316` | _ADD_BLOOD_POOLS_FOR_PED | Ped ped | void | graphics |
| `0x9105B6B43CB611E1` | _ADD_BLOOD_POOLS_FOR_PED_WITH_PARAMS | Ped ped, float p1, float size, float p3, int i4 | void | graphics |
| `0x8A54239508F7D679` | _ADD_BLOOD_POOL_2 | Vector3 coords, float p3, float size, float p5, BOOL permanent, float p7, BOOL p8 | void | graphics |
| `0xEACAFCDC3907E032` | _ADD_ENTITY_TO_ENTITY_MASK | Entity entity, int mask | void | graphics |
| `0xCAC3F6CA6A721426` | _ADD_ENTITY_TO_ENTITY_MASK_WITH_INTENSITY | Entity entity, int mask, float intensity | void | graphics |
| `0xE17466CC42CCDBD7` | _ADD_VEG_MODIFIER_ZONE | Volume volume, int p1, int flags, Entity entity3 | int | graphics |
| `0x6E0032647BD3336B` | _ANIMPOSTFX_GET_STACKHASH | int effectName | Hash | graphics |
| `0x651F95D81107C58A` | _ANIMPOSTFX_IS_STACKHASH_PLAYING | Hash effectNameHash | BOOL | graphics |
| `0x4750A74C6472A2B3` | _ANIMPOSTFX_PLAY_TAG | Hash effectNameHash | void | graphics |
| `0xD4042B270C1FC6CD` | _ANIMPOSTFX_PRELOAD_POSTFX_BY_STACKHASH | Hash effectNameHash | void | graphics |
| `0xE923AD9F068D0F54` | _ANIMPOSTFX_SET_POTENCY | int effectName, int p1, float potency | void | graphics |
| `0xA4D48DB9354B22D2` | _ANIMPOSTFX_SET_STRENGTH | int effectName, float strength | void | graphics |
| `0x0A91EC79125A3413` | _ANIMPOSTFX_STOP_STACKHASH_POSTFX | Hash effectNameHash | void | graphics |
| `0xABE54678528B3DD5` | _ANIMPOSTFX_STOP_TAG | int effectName | void | graphics |
| `0xEE61E22EAF3EBCD7` | _BLOCK_PICKUP_OBJECT_LIGHT | Object pickupObject, BOOL toggle | void | graphics |
| `0x953D811632D7B1D0` | _DISABLE_FAR_ARTIFICIAL_LIGHTS | BOOL disable | void | graphics |
| `0xF9F0FE6C20641BA6` | _GET_ASPECT_RATIO | h | float | graphics |
| `0x84E2FFF3873A9475` | _GET_CURRENT_NUMBER_OF_LOCAL_PHOTOS | h | int | graphics |
| `0x42128CC45D5AE796` | _IS_TEXTURE_IN_DICT | Any* ref0, Hash dict | BOOL | graphics |
| `0x25901836201CCD5A` | _NUM_PIXELS_VISIBLE_AT_TRACKED_POINT | int iTrackedPoint | int | graphics |
| `0x800ACB87A9587917` | _REMOVE_ENTITY_FROM_ENTITY_MASK | Entity entity | void | graphics |
| `0x9DD690B6913D5986` | _SET_LIGHTS_COLOR_FOR_ENTITY | Entity entity, int red, int green, int blue | void | graphics |
| `0x53A80D1BF83F0785` | _SET_LIGHTS_INTENSITY_FOR_ENTITY | Entity entity, float intensity | void | graphics |
| `0x1DC2B631B0098B0A` | ADD_BLIP_FOR_COORD | Blip blip, Vector3 pos | i | hud |
| `0x209EC5DE7DC4084E` | BUSYSPINNER_IS_ON | h | BOOL | hud |
| `0xBF7F4C4E327D05E8` | DOES_BLIP_EXIST | Blip blip | b | hud |
| `0x684259FCDFE3CE68` | GET_BLIP_COORDS | Blip blip | Vector3 | hud |
| `0x4292902F92D3BE57` | GET_BLIP_FROM_ENTITY | Entity entity, Hash hash1 | Blip | hud |
| `0x710EF4BD4C637E9D` | GET_HUD_SCREEN_POSITION_FROM_WORLD_POSITION | Vector3 world, Vector3* screenX, Vector3* screenY | int | hud |
| `0x3954A11BDFD4E440` | IS_WAYPOINT_ACTIVE | h | BOOL | hud |
| `0xB8555AB50D3C3625` | REMOVE_BLIP | Any* blip | - | hud |
| `0xE43D4BA6F6C22A5C` | SET_BLIP_NAME_TO_PLAYER_NAME | Blip blip, int i1 | void | hud |
| `0x84D05DA82C78BBE9` | SET_BLIP_SCALE | Blip blip, float scale | BOOL | hud |
| `0xF812ADA38B08B2CD` | SET_BLIP_SPRITE | Blip blip, Hash hash, BOOL p2 | void | hud |
| `0xD72A98A81AAF321E` | SET_TEXT_RENDER_ID | int renderId | void | hud |
| `0x33BAC61B8087328A` | _BUSYSPINNER_SET_TEXT | const char* text | void | hud |
| `0x05064E36467E22D2` | _GET_COLOR_FROM_NAME | Hash colorNameHash, int* red, int* green, int* blue, int* alpha | void | hud |
| `0x30B2B1F2CA2DFA11` | _GET_LOCALISED_STRING | i, ptr out | - | hud |
| `0xF03D6B0B7AB5351B` | _LOCALISED_STRING_OP | i, i, ptr | - | hud |
| `0xDDBB343E2839E45E` | _SET_BLIP_STYLE | i blip, h style | - | hud |
| `0xBEBD6CD59F6ACA73` | _UI_PROMPT_CLEAR_HORIZONTAL_ORIENTATION | int id | void | hud |
| `0xD3C7B04C517B3A11` | _UI_PROMPT_CONTEXT_SET_POINT | Prompt prompt, Vector3 coords | void | hud |
| `0x48835B97F38E7FFE` | _UI_PROMPT_CONTEXT_SET_RADIUS | Prompt prompt, float radius | void | hud |
| `0x998BDC41B2EF8BF9` | _UI_PROMPT_CONTEXT_SET_VOLUME | Prompt prompt, Entity volume | void | hud |
| `0xB2EC30A6FF121772` | _UI_PROMPT_DELETE | Prompt prompt | void | hud |
| `0xBF10F9E81F09A0F9` | _UI_PROMPT_HAS_HOLD_MODE_COMPLETED | Prompt prompt | BOOL | hud |
| `0x4A7480D7F2FF1220` | _UI_PROMPT_IS_ENABLED | Prompt prompt | BOOL | hud |
| `0xE2C0533AD878339E` | _UI_PROMPT_IS_JUST_PRESSED | Prompt prompt | BOOL | hud |
| `0xFF799680DE19F1DC` | _UI_PROMPT_IS_PRESSED | Prompt prompt | BOOL | hud |
| `0x22EA7656CB8B9604` | _UI_PROMPT_IS_VALID | Prompt prompt | BOOL | hud |
| `0xA5AE6BE6FB06821B` | _UI_PROMPT_REGISTER_BEGIN | h | Prompt | hud |
| `0x5DD527460855D969` | _UI_PROMPT_REGISTER_END | Prompt prompt | void | hud |
| `0x7C34F150A9A3E31E` | _UI_PROMPT_SET_ALLOWED_ACTION | Prompt prompt, Hash action | void | hud |
| `0x1D1E7FC0A9F1892A` | _UI_PROMPT_SET_ATTRIBUTE | Prompt prompt, int attribute, BOOL enabled | void | hud |
| `0x6B5F7DA74ACAD48B` | _UI_PROMPT_SET_CONTROL_ACTION | Prompt prompt, Hash action | int | hud |
| `0xC59CF2DE75F04B2F` | _UI_PROMPT_SET_ENABLED | Prompt prompt, BOOL toggle | void | hud |
| `0xC83EBA29C316CD18` | _UI_PROMPT_SET_HOLD_AUTO_FILL_MODE | Prompt prompt, int autoFillTimeMs, int holdTimeMs | void | hud |
| `0x14D07D2E15A330B1` | _UI_PROMPT_SET_HOLD_INDEFINITELY_MODE | Prompt prompt | void | hud |
| `0x833997FE93C6A782` | _UI_PROMPT_SET_MASH_AUTO_FILL_MODE | Prompt prompt, int autoFillTimeMs, int mashes | void | hud |
| `0xED8D8D8B8499176C` | _UI_PROMPT_SET_MASH_INDEFINITELY_MODE | Prompt prompt | void | hud |
| `0x742C3E39CD208D62` | _UI_PROMPT_SET_MASH_MANUAL_MODE | Prompt prompt, float p1, float p2, float p3, float p4 | void | hud |
| `0x80464BCE82C6C3DB` | _UI_PROMPT_SET_MASH_MANUAL_MODE_DECAY_SPEED | Prompt prompt, float speed | void | hud |
| `0x9FC957AA5F2E2863` | _UI_PROMPT_SET_MASH_MANUAL_MODE_INCREASE_PER_PRESS | Prompt prompt, float rate | void | hud |
| `0x67A7D3D6A9244D90` | _UI_PROMPT_SET_MASH_MANUAL_MODE_PRESSED_GROWTH_SPEED | Prompt prompt, float speed | void | hud |
| `0xF8E3808E209BDC40` | _UI_PROMPT_SET_MASH_MODE | Prompt prompt, int mashes | void | hud |
| `0xA105860A32E4200E` | _UI_PROMPT_SET_MASH_WITH_RESISTANCE_MODE | Prompt prompt, int mashes, float p2, float p3 | void | hud |
| `0xAE2ABD89EB8C2C50` | _UI_PROMPT_SET_PRESSED_TIMED_MODE | Prompt prompt, int depletionTimeMs | void | hud |
| `0x2F2E9D7635DB0AD7` | _UI_PROMPT_SET_PRIORITY | Prompt prompt, int priority | void | hud |
| `0x14DD376A26BA6EA8` | _UI_PROMPT_SET_REGISTER_HORIZONTAL_ORIENTATION | h | Hash | hud |
| `0x04C2DA7E85418F6A` | _UI_PROMPT_SET_ROTATE_MODE | Prompt prompt, float p1, int counterclockwise | void | hud |
| `0x66888BE43399A986` | _UI_PROMPT_SET_STANDARD_MODE | Prompt prompt, int releaseMode | void | hud |
| `0x38C599AA7891B5CA` | _UI_PROMPT_SET_TRANSPORT_MODE | Prompt prompt, int mode | void | hud |
| `0x6406DC4E0B5A3BAF` | _UI_PROMPT_SET_TYPE | Prompt prompt, int type | void | hud |
| `0xF70580D33A0BD711` | _UI_PROMPT_SET_URGENT_PULSING_ENABLED | Prompt prompt, BOOL toggle | void | hud |
| `0x021F8A118EDEA533` | _UI_PROMPT_SET_VISIBLE | Prompt prompt, BOOL toggle | void | hud |
| `0x0DD94444C5DCA0B1` | _GET_GALLERY_APP_LABEL_HASH | i index, b max | h | hud/app |
| `0xAF2338BA9F67EC6E` | _INVERSE_KINEMATICS_IS_ACTIVE | Ped ped, int ikIndex | BOOL | ik |
| `0x13AFBB72F46085FE` | _INVERSE_KINEMATICS_POINT_AT | Ped ped, Any* args | void | ik |
| `0xCBD44B3A990614BB` | _INVERSE_KINEMATICS_REQUEST_LOOK_AT | Ped ped, Any* args | void | ik |
| `0x0449C28DF1540E7D` | _INVERSE_KINEMATICS_SET_DISABLED_FOR_PED | Ped ped, int ikIndex, BOOL disabled | void | ik |
| `0xEE3128C6E8B2F554` | ACTIVATE_INTERIOR_ENTITY_SET | Interior interior, int entitySetName, int p2, BOOL b3 | void | interior |
| `0x4035EC575E89D2A4` | CLEAR_ROOM_FOR_ENTITY | Entity entity | void | interior |
| `0xF85AE000CC47E5D3` | DEACTIVATE_INTERIOR_ENTITY_SET | Interior interior, int entitySetName, BOOL p2 | void | interior |
| `0xB36896BA43D65676` | FORCE_ROOM_FOR_ENTITY | Entity entity, Interior interior, Hash roomHashKey | void | interior |
| `0xA3B96F8F322C9361` | GET_INTERIOR_AT_COORDS | Vector3 coords | Interior | interior |
| `0x5CC4EC3F5529E8F5` | GET_INTERIOR_AT_COORDS_WITH_TYPE | Vector3 coords, const char* interiorType | Interior | interior |
| `0xDE705969AFAB2E5A` | GET_INTERIOR_FROM_COLLISION | Vector3 coords | Interior | interior |
| `0xA89B909E4BE89767` | GET_INTERIOR_FROM_ENTITY | Entity entity | Interior | interior |
| `0x0EDA39AA4375D7E0` | GET_INTERIOR_FROM_PRIMARY_VIEW | h | Interior | interior |
| `0xC3D4FD797BAE1782` | GET_INTERIOR_LOCATION_AND_NAMEHASH | Interior interior, Vector3* position, Hash* nameHash | void | interior |
| `0x61E0B9FCD8284908` | GET_KEY_FOR_ENTITY_IN_ROOM | Entity entity | Hash | interior |
| `0x14AD5039F891B91F` | GET_ROOM_KEY_FROM_ENTITY | Entity entity | Hash | interior |
| `0xAE81DA4D0D6EC694` | IS_COLLISION_MARKED_OUTSIDE | Vector3 coords | BOOL | interior |
| `0xEDA0A7BDCD7EF35D` | IS_INTERIOR_ENTITY_SET_ACTIVE | Interior interior, int entitySetName | BOOL | interior |
| `0x2BA240376BEA9F2D` | IS_INTERIOR_READY | Interior interior | BOOL | interior |
| `0xAF04EFE13F20E9E6` | IS_INTERIOR_SCENE | Ped ped0 | BOOL | interior |
| `0xA6086093FE83E4CE` | IS_VALID_INTERIOR | Interior interior | BOOL | interior |
| `0x4097FE9742C2CC15` | PIN_INTERIOR_IN_MEMORY | Interior interior | void | interior |
| `0xA0E940A3A429E98C` | RETAIN_ENTITY_IN_INTERIOR | Entity entity, Interior interior | void | interior |
| `0x7EB09FAAF802E5F4` | UNPIN_INTERIOR | Interior interior | void | interior |
| `0x8EF037D92A900E8F` | _IS_INTERIOR_ENTITY_SET_VALID | Interior interior, int entitySetName | BOOL | interior |
| `0x60C53ABAFCC11B47` | INVENTORY_GET_CHILDREN_IN_SLOT_COUNT | int inventoryId, Any* guid, Hash slotId | int | inventory |
| `0xE7A37576779202C1` | INVENTORY_GET_GUID_FROM_ITEMID | int inventoryId, Any* guid, Hash p2, Hash slotId, Any* outGuid | BOOL | inventory |
| `0x3B546F7668FF1710` | INVENTORY_GET_INVENTORY_ITEM | int inventoryId, Any* inData, Any* outData, BOOL p3 | BOOL | inventory |
| `0xB5861D31A27F7772` | _CAN_AFFORD_PAYMENT | i inventory, i currency, i location, i amount, ptr out | b | inventory |
| `0xC18C6FA3D796192A` | _EXECUTE_INVENTORY_TRANSACTION | i inventory, ptr transaction | i | inventory |
| `0xA827E8BD9BAD4E2C` | _GET_DEFAULT_ITEM_SLOT_INFO | int i0, Hash item, Hash p1 | Hash | inventory |
| `0xD7FA81D97726E299` | _GET_INVENTORY_ITEM_COUNT | h | i | inventory |
| `0x0EDEAC7A7A8ED961` | _GET_INVENTORY_SERVICE_ITEM | h | i | inventory |
| `0xF130826A5222E183` | _GET_ITEM_ROLE_MAX_LEVEL_COUNT | int i0, int inventoryId, Hash eRoleMaxLevel | int | inventory |
| `0x1D895AB517F1AF41` | _GET_ITEM_SLOT_MAX_COUNT | int i0, Hash provision, Hash slotId | int | inventory |
| `0x57630A15EAAA0AC4` | _INVENTORY_COMMIT_ITEM | ptr, h | i | inventory |
| `0xC1A5C0029BF076F3` | _INVENTORY_CREATE_ITEM_COLLECTION_WITH_FILTER | int inventoryId, Any* filter, int* numInCollection | int | inventory |
| `0x7AD89F2F8CBCEE1D` | _INVENTORY_EQUIP_ITEM_WITH_GUID | int inventoryId, Any* guid, BOOL bEquipped, Hash hash3 | int | inventory |
| `0x4FC0409EFDA5E4E0` | _INVENTORY_GET_FULL_INVENTORY_ITEM_DATA | int p3, int p4 | Any | inventory |
| `0x5C09919CEC2DCB5D` | _INVENTORY_GET_INVENTORY_ID_FROM_PED | Ped ped | int | inventory |
| `0xD4C7C4BB3265B7A0` | _INVENTORY_GET_INVENTORY_ITEM_CHILD | int inventoryId, Any* parentGuid, int childIndex, Any* outInventoryItem | BOOL | inventory |
| `0x6F84BBD7653AC349` | _INVENTORY_GET_INVENTORY_ITEM_COMPATIBLE_SLOTS | Hash item, int* outSlotIds, int maxResults | BOOL | inventory |
| `0xFDC7DDEE3681F2DC` | _INVENTORY_GET_INVENTORY_ITEM_COUNT_WITH_GUID | int inventoryId, Any* guid, BOOL p2 | int | inventory |
| `0x0368842118780FA2` | _INVENTORY_GET_INVENTORY_ITEM_COUNT_WITH_ITEMID | int inventoryId, Hash eInventoryItem, BOOL p2 | int | inventory |
| `0x4DA0A53541FEDA8E` | _INVENTORY_GET_INVENTORY_ITEM_EQUIPPED_IN_SLOT | int inventoryId, Any* guid, Hash slotId, int p3, Any* p4 | BOOL | inventory |
| `0x90507B02466E01E9` | _INVENTORY_GET_INVENTORY_ITEM_FIT_SLOT | Hash p0, Any* p1, int p2 | BOOL | inventory |
| `0x2C0326487D05DB3C` | _INVENTORY_GET_ITEM_FROM_COLLECTION_INDEX | int collectionId, int itemIndex, Any* itemData | BOOL | inventory |
| `0xE6BD179ABD5D0CC5` | _INVENTORY_RELEASE_ITEM_COLLECTION | int collectionId | BOOL | inventory |
| `0xE4325CEB0D8AC296` | _INVENTORY_SWAP_INVENTORY_ITEM | int inventoryId, Any* guid2 | int | inventory |
| `0x9BD7612F1564857B` | _INVENTORY_TRANSACTION_ABORT | ptr slot, i, i | i | inventory |
| `0x3478D513180FEE2F` | _INVENTORY_TRANSACTION_ADD_OP | ptr slot, ptr op, i | i | inventory |
| `0x63DA4F4BDF9233AA` | _INVENTORY_TRANSACTION_BEGIN | h inventory, h reason, i | i | inventory |
| `0xDB7F6CAE1493F80E` | _INVENTORY_TRANSACTION_CHECK | h inventory, ptr list, i | i | inventory |
| `0x0F6ED769F4BE5742` | _INVENTORY_TRANSACTION_COMMIT | ptr slot, i, i | i | inventory |
| `0x3F096D50335764C0` | _INVENTORY_TRANSACTION_GET_STATE | i slot | i | inventory |
| `0xEE189281A02E1E0F` | _SET_INVENTORY_ITEM_COUNT | Ped ped, Hash ammoTypeHash, int ammo, Hash hash3 | - | inventory |
| `0xCAF09BEC02BE2E2B` | _SET_ITEM_PROMPT_INFO_REQUEST | Entity entity0, Any* p0 | void | inventory |
| `0xD802E54030D2C9F2` | ITEMDATABASE_FILLOUT_ITEM_EFFECT_ID_INFO | Hash key, Any* outData, int i2 | BOOL | itemdatabase |
| `0x4023EC4D016F5443` | ITEMDATABASE_FILLOUT_ITEM_INFO | Hash key, Any* outData, int i2 | BOOL | itemdatabase |
| `0xC05BDDEBB318ACDF` | ITEMDATABASE_IS_BUYABLE_AWARD_VALID | int i0, Hash award | BOOL | itemdatabase |
| `0xA88BD51A7A9006D3` | _ITEMDATABASE_CAN_EQUIP_ITEM_ON_CATEGORY | int i0, Hash key, Hash category, Hash slotId | BOOL | itemdatabase |
| `0x65186BF78E105866` | _ITEMDATABASE_CREATE_ITEM_COLLECTION | Any any0, Any any1, Any* data, Any any3, Any any4, Any any5, Any any6, int i7, int* size, int i9, int comparisonType | int | itemdatabase |
| `0xA52A97A900A04A9F` | _ITEMDATABASE_DOES_ITEM_HAVE_TAG | Hash item, Hash tag, Hash tagType | BOOL | itemdatabase |
| `0x229BB694EDE2DFFA` | _ITEMDATABASE_FILLOUT_AWARD_ITEM_INFO | Hash award, int index, Hash* outData, int i3 | BOOL | itemdatabase |
| `0x35D6BF6472FD66B7` | _ITEMDATABASE_FILLOUT_AWARD_UNLOCK_FLAG | Hash award, int index, Any* outData, int i3 | BOOL | itemdatabase |
| `0xC8D72D9C8B3C4EF6` | _ITEMDATABASE_FILLOUT_BUNDLE_UI_DATA | Hash bundle, Any* outData, int i2 | int | itemdatabase |
| `0x8985F65D4AD1DF09` | _ITEMDATABASE_FILLOUT_BUY_AWARD_ACQUIRE_COSTS | Hash award, int* outUnk, int p3 | BOOL | itemdatabase |
| `0x319E2840072F6107` | _ITEMDATABASE_FILLOUT_BUY_AWARD_UI_DATA | Hash award, Any* outData, int i2 | BOOL | itemdatabase |
| `0x23AA44196C86419F` | _ITEMDATABASE_FILLOUT_ITEM_EFFECT_IDS | Hash key, Any* outData, int i2 | BOOL | itemdatabase |
| `0x2398539F4790833D` | _ITEMDATABASE_FILLOUT_UI_DATA | Hash key, Any* outData, int i2 | int | itemdatabase |
| `0x6D2FBEBBFE02252C` | _ITEMDATABASE_GET_ACQUIRE_COSTS_COUNT | int i0, Hash key | Hash | itemdatabase |
| `0x5C7B18AA17E2FC87` | _ITEMDATABASE_GET_AWARD_COST_MODIFIERS | Hash award, Any* outData, int i2 | BOOL | itemdatabase |
| `0x86A6E89EC0556D75` | _ITEMDATABASE_GET_AWARD_ITEM_COUNT | int i0, Hash award | Hash | itemdatabase |
| `0x386C7DC8B7DD631F` | _ITEMDATABASE_GET_AWARD_UNLOCK_FLAG_COUNT | int i0, Hash award | Hash | itemdatabase |
| `0x40078091C5F49985` | _ITEMDATABASE_GET_BUNDLE_ACQUIRE_COST | Hash bundle, int index, Any* outData, int i3 | BOOL | itemdatabase |
| `0x96D4162485CA58D5` | _ITEMDATABASE_GET_BUNDLE_ACQUIRE_COSTS_COUNT | int i0, Hash bundle | Hash | itemdatabase |
| `0xF494897576E5BA69` | _ITEMDATABASE_GET_BUNDLE_ID | int i0, Hash bundle | int | itemdatabase |
| `0xFEFEA206CCCD96A4` | _ITEMDATABASE_GET_BUNDLE_ITEM_COUNT | int bundleId, Any* data, int i2 | int | itemdatabase |
| `0xB49974A8A2B75881` | _ITEMDATABASE_GET_BUNDLE_ITEM_INFO | int bundleId, Any* data, int index, int i3 | BOOL | itemdatabase |
| `0x8DF3D1BE78AF0965` | _ITEMDATABASE_GET_COMPONENT_ITEM | int collectionId, int index, Hash* outKey | BOOL | itemdatabase |
| `0x403064B9D68F2E29` | _ITEMDATABASE_GET_FITS_SLOT_COUNT | int i0, Hash category | Hash | itemdatabase |
| `0x9312AD9E88DEF3EB` | _ITEMDATABASE_GET_FITS_SLOT_INFO | Hash category, int index, Hash* outSlotId, int i3 | BOOL | itemdatabase |
| `0xA86288EFBB6EAF97` | _ITEMDATABASE_GET_HAS_SLOT_COUNT | int i0, Hash category | Hash | itemdatabase |
| `0x817C893075642F24` | _ITEMDATABASE_GET_HAS_SLOT_INFO | Hash category, int index, Hash* outSlotId, int i3 | BOOL | itemdatabase |
| `0xCEE738C70BBAD317` | _ITEMDATABASE_GET_ITEM_PATHSET | int i0, Hash key, Hash defaultPathset | int | itemdatabase |
| `0x8654F3B7B14C8554` | _ITEMDATABASE_GET_ITEM_PRICE_MODIFIERS | Hash key, Any* outData, int i2 | BOOL | itemdatabase |
| `0xB3F7481910DAB0E5` | _ITEMDATABASE_GET_PRIORITY_ACCESS_AWARD | int i0, Hash award | BOOL | itemdatabase |
| `0x916359D1BCF77ED5` | _ITEMDATABASE_IS_BUNDLE_VALID | Hash bundle, int mode | BOOL | itemdatabase |
| `0x5F9C66A1CC80771C` | _ITEMDATABASE_IS_INTRINSIC_ITEM | int i0, Hash key | BOOL | itemdatabase |
| `0x77CCC02E92A2AE4E` | _ITEMDATABASE_IS_KEY_VALID | Hash key, int mode | BOOL | itemdatabase |
| `0x76EFB79531395BE1` | _ITEMDATABASE_LOCALIZATION_GET_NUM_LABEL_TYPES | int i0, int p0 | Hash | itemdatabase |
| `0x5EC11515B677A27D` | _ITEMDATABASE_LOCALIZATION_GET_NUM_VALUES | int i0, int p0, int p1 | Hash | itemdatabase |
| `0x2FF8C2B53540A2BE` | _ITEMDATABASE_LOCALIZATION_GET_TYPE | int i0, int p0, int p1 | int | itemdatabase |
| `0x23129158651A9EF0` | _ITEMDATABASE_LOCALIZATION_GET_VALUE | int i0, int p0, Hash label, int p2 | int | itemdatabase |
| `0x056CC52134484912` | _ITEMDATABASE_RELEASE_ITEM_COLLECTION | int collectionId | BOOL | itemdatabase |
| `0xCCDFF9A55E50E9F7` | CREATE_ITEMSET | BOOL p0 | ScrHandle | itemset |
| `0xEFAB646D8ED43960` | DESTROY_ITEMSET | ScrHandle itemset | void | itemset |
| `0xF05489EDD8A5D1D3` | GET_INDEXED_ITEM_IN_ITEMSET | int index, ScrHandle itemset | ScrHandle | itemset |
| `0x539FE756AA0D1C8A` | GET_ITEMSET_SIZE | ScrHandle itemset | int | itemset |
| `0xAC10A3892CF89A2E` | IS_ITEMSET_VALID | ScrHandle itemset | BOOL | itemset |
| `0x4BD623DB3A455BCD` | REMOVE_FROM_ITEMSET | ScrHandle item, ScrHandle itemset | void | itemset |
| `0xF6411EB9DF5B40F1` | _CLEAR_ITEMSET | ItemSet itemset | void | itemset |
| `0xD7790B74961E7E88` | ARE_WITNESSES_ACTIVE | Ped player | BOOL | law |
| `0xB7E09B7422A029FE` | GET_WANTED_SCORE | Ped player | int | law |
| `0xEA75345552BFE39C` | IS_LAW_INCIDENT_ACTIVE | Ped player, int i1, BOOL b2 | BOOL | law |
| `0x6E0B837F3F717FB3` | NUM_CRIMES_SUPPRESSED | Ped player, Hash crimeType | int | law |
| `0xD8FBD72A131C3CB4` | _ARE_ANY_LAW_PEDS_INVESTIGATING | Ped ped0, BOOL b1 | void | law |
| `0x9CA6B8E35DD3B90E` | _ARE_LAW_PEDS_ENABLED_FOR_TRAIN | Ped ped0 | BOOL | law |
| `0x9DB8A12CF2B48817` | _CREATE_GUARD_ZONE_FOR_ENTITY | int guardZoneName, Vector3 coords | BOOL | law |
| `0x5B81B0768A340DF4` | _CREATE_LAW_DISPATCH_RESPONSE_FOR_COORDS | Ped ped0, Vector3 coords, int i2, int i3, Hash dispatchResponseHash, int i5, BOOL b6 | int | law |
| `0xB59B3DEC8EFBB72B` | _ENABLE_DISPATCH_LAW_2 | Ped ped0, BOOL toggle | void | law |
| `0x3C94A39B6A9AEF07` | _FORCE_LAW_ON_LOCAL_PLAYER_IMMEDIATELY | Entity entity0, int i1, Hash hash2 | int | law |
| `0xEBE3619BEB718537` | _GET_CRIME_DISPATCH_TYPE_FOR_PLAYER | Ped player, int i1, BOOL b2 | Hash | law |
| `0xE206F7AA8E825DD7` | _GET_TIME_SINCE_LAST_SEEN_BY_LAW | Ped player, int i1, BOOL b2 | float | law |
| `0xAD75FD1766BA5C1D` | _HAS_PLAYER_BEEN_FOUND_BY_LAW_ACTIVE_SEARCH | Ped player, int i1, BOOL b2 | BOOL | law |
| `0xC0B8505228BC3BD6` | _IS_GUARD_PED_INVESTIGATING | Ped ped, BOOL b1 | BOOL | law |
| `0x668D3D67FF63065D` | _SET_CUSTOM_LAW_DISPATCH_RESPONSE | Ped ped0, Hash dispatchResponseHash, int i2 | void | law |
| `0x0E8BD0B87E6522A1` | _SET_PED_LAW_BEHAVIOUR | Ped ped, int behaviour | void | law |
| `0x397CA033246E825A` | GET_CURRENT_LANGUAGE | h | int | localization |
| `0x09692FFDAAB262AC` | BLIP_ADD_FOR_COORDS | Hash blipHash, Vector3 coords | Blip | map |
| `0x15C345EFBC2ED6F4` | BLIP_ADD_FOR_RADIUS | Hash blipHash, Vector3 coords, float radius, BOOL b3 | Blip | map |
| `0x40E921D099D2C9B5` | BLIP_ADD_MODIFIER | Blip blip, Hash modifierHash | BOOL | map |
| `0xC2873E904FA62842` | BLIP_REMOVE_MODIFIER | Blip blip, Hash modifierHash | BOOL | map |
| `0x9388A28D14C34CC7` | RESET_MINIMAP_FOW | Hash hash | void | map |
| `0x57744004EC6DEFA2` | _ADD_PROP_TO_MINIMAP | Hash minimapProp, float x, float y, int i3, int p4 | void | map |
| `0x3D69D139C1A6C206` | _BLIP_ADD_FOR_STYLE | Hash styleHash | Blip | map |
| `0x5CBBC18F5910F3AB` | _BLIP_ADD_FOR_VOLUME | Hash blipHash, Volume volume, BOOL b2 | Blip | map |
| `0x665C250F429D2678` | _BLIP_ADD_STYLE | Blip blip, Hash styleHash | BOOL | map |
| `0x67B53D6E12269B48` | _BLIP_SET_STYLE | Blip blip, Hash styleHash | BOOL | map |
| `0xD1E674FEFE46D735` | _CLEAR_BLIP | Blip blip | BOOL | map |
| `0x3C0878C4D64CF2F8` | _GET_WAYPOINT_COORDS | h | Vector3 | map |
| `0x7072A1E116098987` | _IS_BLIP_ATTACHED_TO_ANY_ENTITY | Blip blip | BOOL | map |
| `0x5DD14C111FA80156` | _REMOVE_PROP_FROM_MINIMAP | Hash minimapProp | void | map |
| `0x0815AC2C9CD55EF4` | _SET_MINIMAP_FOW_SHOULD_UPDATE | BOOL toggle, Hash p1 | void | map |
| `0x439336FF59A81362` | _SET_MINIMAP_ZONE | Hash zone | void | map |
| `0xB8D738A41F77B3E7` | _SET_PAUSEMAP_COORDS_WITH_RADIUS | Vector3 coords, float radius, BOOL b2 | void | map |
| `0x5A3B2836F385DD76` | _TRIGGER_SONAR_BLIP_ON_ENTITY | Hash typeHash, Entity entity, float f2 | void | map |
| `0x15882A4EC477D569` | CLEAR_AREA | Vector3 coords, float radius, int flag | void | misc |
| `0x9551F511A302F0F2` | DELETE_INCIDENT | int incidentId | void | misc |
| `0x7EA9CE4910A25596` | DRAW_SPRITE_ALPHA_MODE_UV | uint64_t textureHash, uint64_t txdHash, float x, float y, float width, float height, float heading, int r, int g, int b, int a, int alphaScaleMode, float u1, float v1, float u2, float v2 | void | misc |
| `0x8D4DB9B0A2CE7065` | DRAW_SPRITE_HASH64_UV | uint64_t textureHash, uint64_t txdHash, float x, float y, float width, float height, float heading, int r, int g, int b, int a, float u1, float v1, float u2, float v2 | void | misc |
| `0x95D5986334365DE0` | FIRE_SINGLE_BULLET | Any* args | void | misc |
| `0x026AE368712401DA` | GET_CITY_DENSITY | h | float | misc |
| `0x97EFAD2028C369F5` | GET_COORDS_OF_PROJECTILE_TYPE_WITHIN_DISTANCE | Ped ped, Hash weaponHash, float distance, Vector3* outCoords, BOOL p4, BOOL mustBeOwnedByThisPed | BOOL | misc |
| `0x2FAB58182347222A` | GET_MODEL_DIMENSIONS | Hash modelHash, Vector3* minimum, Vector3* maximum | void | misc |
| `0x9EFA59526A876795` | GET_PROJECTILE_OF_PROJECTILE_TYPE_WITHIN_DISTANCE | Ped ped, Hash weaponHash, float distance, Vector3* outCoords, Any* outProjectile, BOOL p5, BOOL mustBeOwnedByThisPed | BOOL | misc |
| `0x3ECFDDB46CE4A0B3` | GET_RAIN_LEVEL | - | float | misc |
| `0x7F4740FDD1FC90FB` | GET_REAL_WORLD_TIME | - | Hash | misc |
| `0xBE41E8F6E1A28D8F` | GET_SNOW_LEVEL | - | float | misc |
| `0xFBEEAF5B004818B1` | GET_WIND_SPEED | - | float | misc |
| `0x30BEE7EB3EAC1A43` | HAS_BULLET_IMPACTED_IN_AREA | Vector3 coords, float radius, BOOL bIsPlayer, BOOL bIsEntry | BOOL | misc |
| `0x788D286139AD02CF` | IS_BULLET_IN_AREA | Vector3 coords, float radius, BOOL ownedByPlayer | BOOL | misc |
| `0x2BEDDB95C60D4E45` | IS_INCIDENT_VALID | int incidentId, BOOL b1 | BOOL | misc |
| `0xBC7CEFEA7DA35C12` | IS_POSITION_OCCUPIED | Vector3 coords, float range, BOOL p4, BOOL checkVehicles, BOOL checkPeds, BOOL p7, BOOL p8, Entity ignoreEntity, BOOL p10 | BOOL | misc |
| `0x020376BEFA4FF9E1` | IS_PROJECTILE_IN_AREA | Vector3 vec0, Vector3 vec1, BOOL ownedByPlayer | BOOL | misc |
| `0x1EBDCA38FB69A046` | IS_PROJECTILE_TYPE_IN_AREA | Vector3 vec0, Vector3 vec1, Hash weaponType, BOOL isPlayer | BOOL | misc |
| `0x26129B3B0AE36455` | IS_PROJECTILE_TYPE_WITHIN_DISTANCE | Vector3 coords, Hash projectileHash, float radius, BOOL ownedByPlayer | BOOL | misc |
| `0x720E1FEEB8C2F549` | IS_SCREEN_FADED_OUT | - | b | misc |
| `0x7A229EFFC2F1539C` | NETWORK_SET_SCRIPT_IS_SAFE_FOR_NETWORK_GAME | h | void | misc |
| `0x797223A4B608AE09` | REMOVE_DISPATCH_SPAWN_BLOCKING_AREA | int p0 | void | misc |
| `0x99BABF1DDA091077` | REQUEST_COLLISION_AT_COORD | Vector3 coords, Vector3 offset | - | misc |
| `0x5E2192A205C1C357` | SET_CURR_WEATHER_STATE | Hash weatherType1, Hash weatherType2, float percentWeather2, BOOL enabled | void | misc |
| `0xD74E21B50513F772` | SET_GAME_PAUSED | BOOL toggle | void | misc |
| `0x469B4D7149A5CD26` | SET_GRAVITY_LEVEL | int level | void | misc |
| `0xA57D0A7C46C570F5` | SET_MISSION_FLAG | BOOL toggle | void | misc |
| `0xD97CF029E6C203FA` | SET_RAIN | float intensity | void | misc |
| `0x1354C38D91A58041` | SET_RANDOM_WEATHER_TYPE | BOOL p0, BOOL p1 | void | misc |
| `0x58B086DFD377A745` | SET_STUNT_JUMPS_CAN_TRIGGER | BOOL toggle | void | misc |
| `0x860915E7CDEAC891` | SET_THIS_SCRIPT_CAN_BE_PAUSED | BOOL toggle | void | misc |
| `0xAF7AB7A9697D509F` | SET_TIME_SCALE | float timeScale | - | misc |
| `0xA0A82DD5D52BBF6E` | SET_WIND_DIRECTION | float direction | void | misc |
| `0x23FB56602FF3D27D` | SET_WIND_SPEED | float speed | void | misc |
| `0x389F90D37989AB34` | SHOOT_SINGLE_BULLET_BETWEEN_COORDS | Vector3 vec0, Vector3 vec1, int damage, BOOL p7, Hash weaponHash, Ped ownerPed, BOOL isInvisible, float speed, BOOL p13 | - | misc |
| `0xF485D0741C588BD1` | SHOOT_SINGLE_BULLET_BETWEEN_COORDS_IGNORE_ENTITY | Vector3 vec0, Vector3 vec1, int damage, BOOL p7, Hash weaponHash, Ped ownerPed, BOOL isAudible, float f7, BOOL isInvisible, Entity entity, Entity p14 | void | misc |
| `0x8BF8F9B5401A8A91` | SHOOT_SINGLE_BULLET_BETWEEN_COORDS_IGNORE_ENTITY_NEW | Vector3 vec0, Vector3 vec1, int damage, BOOL p7, Hash weaponHash, Ped ownerPed, BOOL isInvisible, float speed, Entity entity, BOOL p14, BOOL p15, BOOL p17, Entity p20 | void | misc |
| `0xFCB571B66B36854D` | SHOULD_USE_METRIC_MEASUREMENTS | h | BOOL | misc |
| `0x4D39395F74FBE457` | WATER_OVERRIDE_SET_STRENGTH | float strength | void | misc |
| `0xF7BDEBD95D2A5D9D` | _ADD_DISPATCH_SPAWN_BLOCKING_AREA | Volume volume | int | misc |
| `0xC681A377D032AD75` | _CLEAR_VOLUME_AREA | Volume volume, int flag | void | misc |
| `0xE6A2A7B65BB06E72` | _DEBUG_PRINT_INTS | ent, i, i, i, i, i, i, i, i, i | - | misc |
| `0x36387E8742391C9B` | _DOES_ITEM_HAVE_VALID_BASE | ScrHandle item | BOOL | misc |
| `0x2E86A683986BCAC8` | _FORCE_LIGHTNING_FLASH_AT_COORDS | Vector3 coords | void | misc |
| `0x6FD083FFCF8D1155` | _GET_CRIMINAL_PROFILE_LEVEL | h character | i | misc |
| `0x2B1050F111FB3F50` | _GET_ENTITY_FROM_ITEM | ScrHandle item | Entity | misc |
| `0x87206AAC2372D00B` | _GET_ITEM_TYPE | ScrHandle handle | Hash | misc |
| `0x5B021AE768FCC610` | _GET_NUMBER_OF_BULLETS_IMPACTED_ENTITY | Entity entity, BOOL p1, BOOL p2 | int | misc |
| `0xAFE31A23E7FECC6D` | _GET_OBJECT_FROM_INDEXED_ITEM | ScrHandle item | Object | misc |
| `0xBF98232BC004EAAC` | _GET_PED_FROM_INDEXED_ITEM | ScrHandle item | Ped | misc |
| `0x086AC7EAE4F9A5D4` | _GET_STATUS_OF_SAVEGAME_OPERATION | int p0 | int | misc |
| `0xE8C8E64C1A873751` | _GET_VEHICLE_FROM_INDEXED_ITEM | ScrHandle item | Vehicle | misc |
| `0xD0D3FDB70A5FEE95` | _IS_CONTENT_TAG_ACTIVE | h tag | b | misc |
| `0x25B9A814D864F969` | _QUEUE_SAVEGAME_OPERATION | int p0 | BOOL | misc |
| `0x247EEB5028B53208` | _SET_WEATHER_TYPE_FROZEN | BOOL toggle | void | misc |
| `0xCBA0BB22FE8830DF` | _SHOULD_USE_24_HOUR_CLOCK | h | BOOL | misc |
| `0x45ADEEF5A743238A` | _SHOULD_USE_METRIC_MEASUREMENTS_2 | h | BOOL | misc |
| `0x8A4554B000B550CD` | _SHOULD_USE_METRIC_TEMPERATURE | h | BOOL | misc |
| `0x1247A15D70DBEA80` | _SHOULD_USE_METRIC_WEIGHT | h | BOOL | misc |
| `0xCBD0EB0DF539864D` | GET_CURR_WEATHER_STATE | Hash* weatherType1, Hash* weatherType2, Vector3* percentWeather2 | - | misc (weather) |
| `0x09D5557CAEFDE2C9` | GET_NEXT_WEATHER_TYPE_HASH_NAME | - | h | misc (weather) |
| `0x4358CD16B414BD51` | GET_PREV_WEATHER_TYPE_HASH_NAME | - | h | misc (weather) |
| `0x01F6A4A5A6E8B0E5` | SET_WEATHER_TYPE_NOW_PERSIST | Hash weatherType, BOOL p1, BOOL p2, BOOL transition, float transitionTime, BOOL b5, BOOL p5 | - | misc (weather) |
| `0xB271E5BC174BBA1F` | SET_WEATHER_TYPE_OVERTIME_PERSIST | h weather, f seconds | - | misc (weather) |
| `0xA830EBBC8EF3BBB2` | _GET_OVERRIDE_WEATHER | - | h | misc (weather) |
| `0x538F38AD956F1774` | _GET_WEATHER_FLAG | - | b | misc (weather) |
| `0x0A2C87B322A9F541` | _GET_WEATHER_PERSIST_AND_OVERRIDE | Hash* weather, Hash* p1 | - | misc (weather) |
| `0x6A9F030D8D984D25` | _SET_WEATHER_OVERRIDE_FLOAT_2 | h | - | misc (weather) |
| `0x4BDD7280D3CBCA51` | _SET_WEATHER_TYPE_BY_HASH_2 | h | i | misc (weather) |
| `0x12BE9A65F39CEAC2` | _SET_WEATHER_TYPE_BY_HASH_3 | h | i | misc (weather) |
| `0xF412902D02181CB9` | _SET_WEATHER_TYPE_BY_HASH_4 | h | i | misc (weather) |
| `0xB01E03C4CC699E96` | _SET_WEATHER_TYPE_OVERTIME_2 | h weather | - | misc (weather) |
| `0xD884BE07200F2BE8` | CLEAR_PRINTS | - | - | network |
| `0x605594B785AB7801` | GET_NETWORK_TIME | h | int | network |
| `0x06DFF16076FDC044` | GET_NETWORK_TIME_ACCURATE | h | int | network |
| `0xE2B9000F5D3903FC` | GET_TIME_DIFFERENCE | int timeA, int timeB | int | network |
| `0x1EEF0DE8A8245FB6` | NETWORK_ARE_HANDLES_THE_SAME | Any* gamerHandle1, Any* gamerHandle2 | BOOL | network |
| `0x7B86339EA7F31BBC` | NETWORK_CAN_BAIL | h | int | network |
| `0x8B21E109D57EED56` | NETWORK_CHECK_ACCESS_AND_ALERT_IF_FAIL | h | int | network |
| `0xB8623387387D86A6` | NETWORK_GET_ENTITY_IS_NETWORKED | Entity entity | int | network |
| `0x94993271179FAE87` | NETWORK_GET_LOCAL_HANDLE | Any* gamerHandle | void | network |
| `0x0A5F5B6231A09763` | NETWORK_GET_PLAYER_FROM_GAMER_HANDLE | Any* gamerHandle | int | network |
| `0xDA9EFD8793F1D1FE` | NETWORK_GET_PLAYER_INDEX_FROM_PED | Ped ped | BOOL | network |
| `0x9616ACA1D6EF9966` | NETWORK_GET_THIS_SCRIPT_IS_NETWORK_SCRIPT | h | int | network |
| `0x29E1A3B35F02DE41` | NETWORK_HANDLE_FROM_MEMBER_ID | const char* memberId, int gamerHandleSize | void | network |
| `0x938C494CC7714D47` | NETWORK_HANDLE_FROM_PLAYER | Any player, Any* gamerHandle | void | network |
| `0x078513A3232AE227` | NETWORK_HANDLE_FROM_USER_ID | const char* userId, int gamerHandleSize | void | network |
| `0x30D35713A7A8A53C` | NETWORK_HASH_FROM_GAMER_HANDLE | Any* gamerHandle | Hash | network |
| `0x766B9DF8ECAC0781` | NETWORK_HAS_AGE_RESTRICTIONS | h | BOOL | network |
| `0x1FDEAE79B2C9F8F0` | NETWORK_HAS_CONTROL_OF_NETWORK_ID | Entity entity0 | int | network |
| `0xF571BECC908646C4` | NETWORK_IS_HANDLE_VALID | Any* gamerHandle | BOOL | network |
| `0x19F9E54A7C32665E` | NETWORK_IS_HOST_OF_THIS_SCRIPT | h | int | network |
| `0x968C1ECA47202CF2` | NETWORK_IS_PLAYER_ACTIVE | int i0 | BOOL | network |
| `0x4834287BC35A7093` | NETWORK_IS_PLAYER_A_PARTICIPANT | int i0 | BOOL | network |
| `0xA1256E98DAA5A109` | NETWORK_IS_PLAYER_INDEX_VALID | int i0 | BOOL | network |
| `0x557C530415DC3B61` | NETWORK_RESURRECT_LOCAL_PLAYER | Vector3 coords, float heading, int p4, BOOL p5, Entity p6, BOOL p7 | void | network |
| `0xC7A904DF8538ADEF` | NETWORK_SET_SCRIPT_READY_FOR_EVENTS | BOOL toggle | void | network |
| `0xDABC8A2006B5F2A4` | NETWORK_SPAWN_CONFIG_SET_FLAGS | int flags | void | network |
| `0x0951D0CBA6A88866` | NETWORK_SPAWN_CONFIG_SET_GROUND_TO_ROOT_OFFSET | float offset | void | network |
| `0x84673F72F9F7CD90` | NETWORK_SPAWN_CONFIG_SET_TUNING_FLOAT | Hash p0, float p1 | void | network |
| `0x5662B4D94D52A2D6` | NETWORK_TRY_ACCESS_TUNABLE_BOOL_HASH | Hash tunableContext, Hash tunableName, BOOL defaultValue | BOOL | network |
| `0xC98E688B5DA1FF94` | NETWORK_TRY_ACCESS_TUNABLE_INT_HASH | Hash tunableContext, Hash tunableName, int defaultValue | int | network |
| `0xBE5AA4907B9D41DC` | NETWORK_USE_LOGARITHMIC_BLENDING_THIS_FRAME | Object entity | void | network |
| `0xBC36A7C1593F878B` | _NETWORK_GET_PLAYER_OWNER_OF_NETWORK_ID | Entity entity0 | int | network |
| `0x38A1A230BEAB4827` | _NETWORK_RESURRECT_LOCAL_PLAYER_2 | Any any0, Any any1, Any any2, Any any3, Any* ref4, Any any5, Any any6, Any any7, Any* args, Any any9, Any any10, Any any11 | void | network |
| `0x6EEFBF06423398E4` | _NETWORK_SPAWN_CONFIG_SET_LEVEL_WATER_DEPTH | int waterDepthLevel | void | network |
| `0x0E6AB09603F21411` | _SET_SEA_LEVEL_OFFSET | f | - | network |
| `0x8F449242470AF9DF` | BLOCK_PICKUP_FROM_PLAYER_COLLECTION | Entity p0, BOOL p1 | void | object |
| `0xC22A05A7045F73AF` | CREATE_PICKUP | Hash pickupHash, Vector3 coords, Hash flags, int p5, BOOL p6, Hash modelHash, int p8, float p9, Entity entity8, int p10 | Pickup | object |
| `0x78DD3D9C6CE6EBD9` | DELETE_OBJECT | Any* object | void | object |
| `0x0BE8DEC0405B71D0` | DOES_OBJECT_OF_TYPE_EXIST_AT_COORDS | Vector3 coords, float radius, Hash hash, BOOL p5 | b | object |
| `0x52BF8B2E503E358A` | DOES_PICKUP_EXIST | Pickup pickup | BOOL | object |
| `0x0825515C26104924` | DOES_PICKUP_OBJECT_EXIST | Object pickupObject | BOOL | object |
| `0x03F702CB2068322B` | DOOR_SYSTEM_GET_IS_PHYSICS_LOADED | Any p0 | BOOL | object |
| `0xB83742EA063E97EC` | FIX_OBJECT_FRAGMENT | Object object | void | object |
| `0xB6C9BC961EBC05DD` | GET_CLOSEST_OBJECT_OF_TYPE | Entity entity0, float radius, Hash modelHash, BOOL isMission, BOOL p6, BOOL p7 | Object | object |
| `0x6472FA69490402F8` | GET_OBJECT_FRAGMENT_DAMAGE_HEALTH | Object object0, BOOL p0, BOOL p1 | float | object |
| `0x04745BDC452B1AF1` | GET_OBJECT_TINT_INDEX | Object object | int | object |
| `0x1FCA5ECCE9C1DAD2` | GET_OFFSET_FROM_COORD_AND_HEADING_IN_WORLD_COORDS | Vector3 vec0, float xPos, Vector3 vec2 | Vector3 | object |
| `0x9CF4DA51AF6643AA` | GET_PICKUP_OBJECT | Pickup pickup | Object | object |
| `0xB633BC1D754048F3` | HAS_OBJECT_BEEN_BROKEN | Object object, BOOL p1 | BOOL | object |
| `0x832176EF02C98921` | HIDE_PORTABLE_PICKUP_WHEN_DETACHED | Object pickupObject, BOOL toggle | void | object |
| `0xEEBA5EB63ACE1175` | IS_DOOR_CLOSED | Hash doorHash | BOOL | object |
| `0x77C1B37ED58F4517` | IS_POINT_IN_ANGLED_AREA | Entity entity0, Vector3 vec1, Vector3 vec2, float width, BOOL debug, BOOL includeZ | BOOL | object |
| `0x0E606D855241B7F6` | ONLY_CLEAN_UP_OBJECT_WHEN_OUT_OF_RANGE | Object object | void | object |
| `0x11DF055CA757AF15` | PLACE_OBJECT_ON_GROUND_PROPERLY | Object object, BOOL b1, BOOL p1 | BOOL | object |
| `0x91D6BFDC6D5104A0` | PREVENT_COLLECTION_OF_PORTABLE_PICKUP | Object object, BOOL p1, BOOL p2 | void | object |
| `0x5132D54DCD772753` | REMOVE_PICKUP | Pickup pickup | void | object |
| `0x106F150ABF9EC807` | SET_ACTIVATE_OBJECT_PHYSICS_AS_SOON_AS_IT_IS_UNFROZEN | Object object, BOOL toggle | void | object |
| `0xE5A04550431A6AC8` | SET_CUTSCENES_WEAPON_FLASHLIGHT_ON_THIS_FRAME | Object object, BOOL toggle | void | object |
| `0x791B61620AC7F7E6` | SET_FORCE_OBJECT_THIS_FRAME | Vector3 coords, float p3 | void | object |
| `0x34C22E2DB27629F8` | SET_OBJECT_ALLOW_LOW_LOD_BUOYANCY | Object object, BOOL toggle | void | object |
| `0x309B4C55880CC0D3` | SET_OBJECT_FORCE_VEHICLES_TO_AVOID | Object object, BOOL toggle | void | object |
| `0x9CD391093154AB0B` | SET_OBJECT_GLOW_IN_SAME_TEAM | Object pickup, float f1 | void | object |
| `0x218206F00920916F` | SET_OBJECT_PHYSICS_PARAMS | Object object, float weight, float p2, Vector3 vec3, Vector3 vec4, float p9, float p10, float buoyancy | void | object |
| `0x59989637210610E8` | SET_OBJECT_SPEED_BOOST_AMOUNT | Object object, BOOL p1 | void | object |
| `0xAAEF5A2D1490E564` | SET_OBJECT_TAKES_DAMAGE_FROM_COLLIDING_WITH_BUILDINGS | Object object, BOOL enabled | void | object |
| `0xF0A5027E758C6E96` | SET_OBJECT_TARGETTABLE | Object object, BOOL targettable | void | object |
| `0xACDB2FCC68E25FFA` | SET_OBJECT_TINT_INDEX | Object object, int tintIndex | void | object |
| `0x0DE5F3C56D17809F` | SET_PICKUP_NOT_LOOTABLE | Entity p0, BOOL p1 | void | object |
| `0xB5D931480F975EE7` | VI_CREATE_OBJECT_ASYNC | Any any0, Vector3 vec1, BOOL b2, BOOL b3, Any any4, BOOL b5, BOOL b6, int i7, Any any8, int i9 | Any | object |
| `0x5E25DF8A99A4AFA9` | _CREATE_OBJECT_FROM_DESCRIPTOR | ptr descriptor | - | object |
| `0x406466F555530CC3` | _DAMAGE_OBJECT_FRAGMENT_BY_INDEX | Object object, int index | void | object |
| `0x4F3FC8D791D557F4` | _DOOR_SYSTEM_CHECK_ACTION_FLAG | Hash doorHash, int flag | BOOL | object |
| `0x14F139BAADCF40CB` | _DOOR_SYSTEM_CLEAR_FORCED_OPEN_PLAYER | Any* ref0 | void | object |
| `0xE809A77600466002` | _SET_OBJECT_BREAK_SCALE | Object object, float scale | void | object |
| `0x2324453AD86839CC` | _SET_OBJECT_BURN_LEVEL | Object object, float burnLevel, BOOL affectAsh | void | object |
| `0x010C80883550D433` | _SET_OBJECT_INTERACTION_PRESET | Object object, int presetFlags | void | object |
| `0x2B67D96048FE825B` | _SET_OBJECT_KICKABLE | Object object, BOOL kickable | void | object |
| `0xB8E55F715DD8ED17` | _SET_OBJECT_TARGETTABLE_FOCUS | Object object, BOOL p1, BOOL p2 | void | object |
| `0xF863094301664992` | DISABLE_CONTROL_ACTION | int control, Hash action, BOOL disableRelatedActions | void | pad |
| `0xA29B3EAACAEDDFDA` | ENABLE_CONTROL_ACTION | int control, Hash action, BOOL enableRelatedActions | void | pad |
| `0x6D512745282DD0AA` | GET_CONTROL_HOW_LONG_AGO | int control | int | pad |
| `0xACD84A9C13C36472` | GET_CONTROL_NORMAL | int control, Hash action | float | pad |
| `0x13ADF63AA47B2F63` | GET_CONTROL_UNBOUND_NORMAL | int control, Hash action | float | pad |
| `0x9792D3D826A18617` | GET_CONTROL_VALUE | int control, Hash action | Hash | pad |
| `0xE224B6D0A7FBE8EF` | IS_CONTROL_JUST_PRESSED | int control, Hash action | BOOL | pad |
| `0x62C7BE19AF06BFDA` | IS_CONTROL_JUST_RELEASED | int control, Hash action | BOOL | pad |
| `0x6A8DA5B50C5DE432` | IS_CONTROL_PRESSED | int control, Hash action | BOOL | pad |
| `0x0C7788229B711C18` | IS_CONTROL_RELEASED | int control, Hash action | BOOL | pad |
| `0xED7FFEF28849EDAC` | IS_LOOK_INVERTED | h | BOOL | pad |
| `0xD81D48E75A8E2B98` | IS_USING_KEYBOARD_AND_MOUSE | int control | int | pad |
| `0xECA72F2AB74C7793` | SET_CONTROL_SHAKE | int control, int duration, int frequency | void | pad |
| `0x045C4FA1175DA798` | SET_CONTROL_VALUE_NEXT_FRAME | int control, Hash action, float value | BOOL | pad |
| `0x11D6124E121B891A` | SET_INPUT_EXCLUSIVE | int control, Hash action | void | pad |
| `0xA1732372C73E95CF` | STOP_CONTROL_SHAKE | int control | void | pad |
| `0x91AFD0A5032A371F` | ADD_NAVMESH_BLOCKING_OBJECT | Vector3 vec0, Vector3 vec1, float p6, BOOL p7, int p8 | int | pathfind |
| `0x3C5403F730DEC5A0` | ADD_NAVMESH_REQUIRED_REGION | float x, float y, float radius | void | pathfind |
| `0xE6B5C5157BEA26A4` | ARE_ALL_NAVMESH_REGIONS_LOADED | h | BOOL | pathfind |
| `0xB4ECDC66F1514F24` | DOES_NAVMESH_BLOCKING_OBJECT_EXIST | int p0 | BOOL | pathfind |
| `0xB0D1AE7ACC9AEE5C` | GET_APPROX_FLOOR_FOR_POINT | float x, float y | float | pathfind |
| `0x12754704D63DB404` | GET_APPROX_HEIGHT_FOR_POINT | float x, float y | float | pathfind |
| `0x5A8F016DECD0AD44` | GET_CLOSEST_ROAD | Vector3 coords, float p3, BOOL p4, Vector3* p6, Any* p7, Any* p8, Entity entity6, BOOL p10 | BOOL | pathfind |
| `0x34DBCCABDC3002B3` | GET_CLOSEST_VEHICLE_NODE_WITH_HEADING | Vector3 coords, Vector3* outPosition, float* outHeading, int nodeType, float p6, BOOL b5 | BOOL | pathfind |
| `0x41605FF979625534` | GET_GPS_BLIP_ROUTE_FOUND | h | BOOL | pathfind |
| `0x0A37557A444BA3C3` | GET_GPS_BLIP_ROUTE_LENGTH | h | int | pathfind |
| `0x9F9D0EB5D053DCA5` | GET_NTH_CLOSEST_VEHICLE_NODE_FAVOUR_DIRECTION | Vector3 coords, Vector3 desired, int nthClosest, int nodetype, Entity p10, int p11 | BOOL | pathfind |
| `0x58088992BEEB1557` | GET_NTH_CLOSEST_VEHICLE_NODE_ID_WITH_HEADING | Vector3 coords, int nthClosest, float* outHeading, int* outNumLanes, int nodeFlags, float zMeasureMult, BOOL b6 | int | pathfind |
| `0x737FF61BE90B904E` | GET_POSITION_BY_SIDE_OF_ROAD | Vector3 coords, int p3, Vector3* outPosition | BOOL | pathfind |
| `0xBF48C5826C1F247B` | GET_RANDOM_VEHICLE_NODE | Vector3 coords, float radius, BOOL p4, BOOL p5, BOOL p6, Vector3* outPosition, int* nodeId | BOOL | pathfind |
| `0x75BE663549E37178` | GET_SAFE_COORD_FOR_PED | Vector3 coords, BOOL onGround, Vector3* outPosition, int flags | BOOL | pathfind |
| `0x4B3E1B3FD14BEF8D` | GET_STREET_NAME_AT_COORD | Vector3 coords, Hash* streetName, Hash* crossingRoad | void | pathfind |
| `0xB3A68B1C60FDF6F6` | GET_VEHICLE_NODE_IS_GPS_ALLOWED | int nodeID | BOOL | pathfind |
| `0x2083D368D7ACC242` | GET_VEHICLE_NODE_IS_SWITCHED_OFF | int nodeID | int | pathfind |
| `0xDB211E0471728D00` | GET_VEHICLE_NODE_POSITION | int nodeId, Vector3* outPosition | void | pathfind |
| `0x578EFCBCA05A775E` | GET_VEHICLE_NODE_PROPERTIES | Vector3 coords, int* density, int* flags | BOOL | pathfind |
| `0xC06F9D5A07EC3819` | IS_NAVMESH_LOADED_IN_AREA | Vector3 vec0, Entity entity1 | BOOL | pathfind |
| `0x03AC94F6EDA40B54` | IS_POINT_ON_ROAD | Vector3 coords, Vehicle vehicle | BOOL | pathfind |
| `0x0B0F4C34A7D65FD5` | IS_VEHICLE_NODE_ID_VALID | int vehicleNodeId | BOOL | pathfind |
| `0x5DBFBFC6CB70DEE3` | NAVMESH_REQUEST_PATH | Ped ped, Vector3 vec1, Vector3 vec2, int bitFlag | int | pathfind |
| `0x6A6A83F1B9C66587` | REMOVE_NAVMESH_BLOCKING_OBJECT | Any* p0 | void | pathfind |
| `0x6111FBB121476EE9` | SIMULATED_ROUTE_GET_ETA | int p0 | float | pathfind |
| `0xC3486628DBF6EAFB` | SIMULATED_ROUTE_IS_LOADED | int p0 | BOOL | pathfind |
| `0xC0D6F978EF6166C8` | UPDATE_NAVMESH_BLOCKING_OBJECT | int p0, Vector3 vec1, Vector3 vec2, float p7, int p8 | void | pathfind |
| `0xD0DD7829E638A982` | _ADD_NAVMESH_BLOCKING_VOLUME | Volume volume, int flags | BOOL | pathfind |
| `0xA4747B395C86E46E` | _GET_SPAWN_DATA_FOR_ROAD_NODE | int nodeId, Vector3 coords, Vector3* outCoords, float* heading | void | pathfind |
| `0x26DEA6ED83CCB00B` | _NAVMESH_ACTIVATE_SWAP | const char* name | int | pathfind |
| `0x00888BD299E44E1E` | _NAVMESH_CLEAR_REQUESTED_PATH | int path | BOOL | pathfind |
| `0xFC4479F9AD84683D` | _NAVMESH_DEACTIVATE_SWAP | const char* name | int | pathfind |
| `0xEA91A0BBA53F6BB3` | _NAVMESH_IS_SWAP_ACTIVE | const char* name | BOOL | pathfind |
| `0xF8FC2DD02B8F8DA1` | _NAVMESH_REQUESTED_PATH_NUM_WAYPOINTS | int path | int | pathfind |
| `0x11DD6E37C5F07D09` | _NAVMESH_REQUESTED_PATH_QUERY_STATUS | int path | Hash | pathfind |
| `0xBEF1499677FF8891` | _NAVMESH_REQUESTED_PATH_WAYPOINTS_FOUND | int path | BOOL | pathfind |
| `0x549D840509E30121` | _NAVMESH_REQUESTED_PATH_WAYPOINTS_TERRAIN | int path | int | pathfind |
| `0x51A93756BCF07CE6` | _NAVMESH_REQUESTED_PATH_WAYPOINT_BY_INDEX | int path, int waypointIndex | Vector3 | pathfind |
| `0x3846911DD3783C1E` | _REMOVE_NAVMESH_BLOCKING_VOLUME | Volume volume | void | pathfind |
| `0x547C02B702A44CA5` | _SIMULATED_ROUTE_CREATE | Vector3 vec0, Vector3 vec1 | int | pathfind |
| `0x04D9119AB6F82F1B` | _SIMULATED_ROUTE_DELETE | int p0 | void | pathfind |
| `0x7280A1F49A57E694` | _SIMULATED_ROUTE_EXISTS | int p0 | BOOL | pathfind |
| `0xD6A6DBC9C781CF9A` | ADD_RELATIONSHIP_GROUP | int name, Hash* groupHash | BOOL | ped |
| `0x29C0E72B968EA831` | APPLY_DAMAGE_TO_PED | Ped ped, int damageAmount, int p2, Entity entity3, BOOL p3, Hash weaponType | void | ped |
| `0x4D5D9DF525455468` | APPLY_PED_BLOOD_DAMAGE_BY_ZONE | Ped ped, float p1, float p2, float p3, float p4 | void | ped |
| `0x7734F6C0B9206E78` | APPLY_PED_DAMAGE_PACK | Ped ped, Hash damagePackHash, float damage, float mult | void | ped |
| `0x9EF2F8DE152BD21C` | CAN_PED_IN_COMBAT_SEE_TARGET | Ped ped, Ped target | BOOL | ped |
| `0x7D27C5CF626B8C34` | CAN_PED_SEE_PED_CACHED | Ped ped, Ped targetPed | Hash | ped |
| `0x0AB768C90340657C` | CHANGE_PLAYER_PED | i player, ent ped, b, b, b | b | ped |
| `0xE114E7D08D9DA933` | CLEAR_FACIAL_IDLE_ANIM_OVERRIDE | Ped ped | void | ped |
| `0x5A5BA7E8701DD98A` | CLEAR_PED_BLOOD_DAMAGE | Ped ped | void | ped |
| `0xABF7260BA91C4873` | CLEAR_PED_BLOOD_DAMAGE_BY_ZONE | Ped ped, int p1 | void | ped |
| `0x1033B5D5ADC38651` | CLEAR_PED_DAMAGE_DECAL_BY_ZONE | Ped ped, int p1, int p2 | void | ped |
| `0x597BAD5A9A7A26AA` | CLEAR_PED_ENV_DIRT | Ped ped | void | ped |
| `0xE9500D321E10C3ED` | CLEAR_PED_TASKS | Ped ped, BOOL p1, BOOL p2 | - | ped |
| `0x8A0947B3918CD635` | CLEAR_PED_TASKS_IMMEDIATELY | ent ped | - | ped |
| `0x255BC181638DF889` | CLEAR_PED_WETNESS | Ped ped | void | ped |
| `0xEBD9415696ACCF5C` | CLEAR_PED_WETNESS | ent ped | - | ped |
| `0x302FF5B42792EFE0` | CLEAR_RAGDOLL_BLOCKING_FLAGS | Ped ped, Hash blockingFlag | void | ped |
| `0xF6BF758C39719D5A` | CLONE_PED | ent ped, b, b, b | ent | ped |
| `0x72FB8748ABF848D7` | COUNT_PEDS_IN_COMBAT_WITH_TARGET | Ped ped, Hash flag | int | ped |
| `0xF54FF834CC94C2DF` | COUNT_PEDS_IN_COMBAT_WITH_TARGET_WITHIN_RADIUS | Ped ped, Vector3 coords, float radius, int flag | int | ped |
| `0xF011E5C26FC8F141` | CREATE_GROUP | int unused | Entity | ped |
| `0xC3A8018F37C83A00` | CREATE_PED | h model, vec pos, f heading | ent | ped |
| `0x066C9A3A33F10EBF` | DELETE_PED | Any* ped | - | ped |
| `0x7E308D8712FF28D0` | DETACH_CARRIABLE_ENTITY | Entity entity, BOOL p1, BOOL p2 | void | ped |
| `0xEF835089D65467A5` | DISABLE_ALL_CONTROL_ACTIONS | int control | void | ped |
| `0xD23837F020F51507` | DISABLE_PED_HEATSCALE_OVERRIDE | Ped ped | void | ped |
| `0x31DD415D8CC3782B` | DISABLE_PED_INJURED_ON_GROUND_BEHAVIOUR | Ped ped | void | ped |
| `0x060BF4418394F3DD` | DOES_GROUP_EXIST | Entity entity0 | BOOL | ped |
| `0x9E1770D5622A500A` | DOES_PARTICLE_FX_LOOPED_EXIST | int ptfxHandle | b | ped |
| `0x16949799D9A3FD3A` | DROP_AMBIENT_PROP | Ped ped | void | ped |
| `0x5C72F0C5D2FA312C` | EXPLODE_PED_HEAD | Ped ped, Hash weaponHash | void | ped |
| `0xC5BC713F4A53174D` | FIND_ALL_ATTACHED_CARRIABLE_ENTITIES | Ped ped, ItemSet itemset | void | ped |
| `0x0592F83B12C38952` | FORCE_INSTANT_LEG_IK_SETUP | Ped ped | void | ped |
| `0xEDB7D5E5DDF7BC7F` | FORCE_PED_AI_AND_ANIMATION_UPDATE | Ped ped, BOOL p1, BOOL p2 | void | ped |
| `0xB0A8F2350D769A2F` | FORCE_PED_MOTION_STATE | Ped ped, Hash motionStateHash, BOOL shouldReset, int updateState, BOOL forceAIPreCameraUpdate | BOOL | ped |
| `0xF4B8DDDEE91BD17F` | FORCE_PED_TO_OPEN_PARACHUTE | Ped ped | void | ped |
| `0x58807E9B3CC54789` | GET_CLOSEST_PED | Vector3 coords, float radius, BOOL p4, BOOL p5, Any* outPed, BOOL p7, BOOL p8, BOOL p9, BOOL pedType | BOOL | ped |
| `0xFAF7F6F5AD20075E` | GET_COMBAT_FLOAT | Ped ped, int p1 | float | ped |
| `0x465FE2ABC5781BB4` | GET_CURRENT_PED_WEAPON | Ped ped, Hash* weaponHash, int i2, BOOL doDeadCheck | b | ped |
| `0x6BFF5F4A3299015D` | GET_CURRENT_TARGET_FOR_PED | Ped ped | Entity | ped |
| `0x6BA55EF6A2A154F5` | GET_FOLLOW_PED_CAM_VIEW_MODE | - | i | ped |
| `0xA35F65BA7219601C` | GET_GROUP_SIZE | Entity entity0, Any* p1, int* sizeInMembers | void | ped |
| `0x1991F7DB3CDE4539` | GET_IS_PED_RESPONDING_TO_NEGATIVE_INTERACTION | Ped ped, Ped player | BOOL | ped |
| `0x14C1554868ED714E` | GET_IS_PED_RESPONDING_TO_POSITIVE_INTERACTION | Ped ped, Ped player | BOOL | ped |
| `0x6042CBD2AB795862` | GET_JACK_TARGET | Ped ped | Ped | ped |
| `0xED6802C6E75C1611` | GET_MELEE_TARGET_FOR_PED | Ped ped | Ped | ped |
| `0x93E1FB3064ED723C` | GET_PEDS_JACKER | Ped ped | Ped | ped |
| `0x1343F329C80B52A9` | GET_PED_ACCURACY | Ped ped | int | ped |
| `0x2A016C13A3319724` | GET_PED_AS_GROUP_LEADER | Entity entity0 | Ped | ped |
| `0x30DC1268AEBAAB7C` | GET_PED_AS_GROUP_MEMBER | Entity entity0, int memberNumber | Ped | ped |
| `0x6D246732B6ED201B` | GET_PED_BLACKBOARD_SCRIPT_BOOL | Ped ped, int variableName | BOOL | ped |
| `0xBACEE1485D602FF2` | GET_PED_BLACKBOARD_SCRIPT_FLOAT | Ped ped, int variableName | float | ped |
| `0x67070F9848E46E4C` | GET_PED_BLACKBOARD_SCRIPT_INT | Ped ped, int variableName | int | ped |
| `0xBF1794B1E83F8039` | GET_PED_BONE_COORDS | Ped ped, int boneId, Vector3 offset | Vector3 | ped |
| `0x3893EDB145357016` | GET_PED_BONE_INDEX | Entity entity, int boneName | i | ped |
| `0x41A551CEC0BD72F7` | GET_PED_BONE_INDEX | Ped ped, int boneId | int | ped |
| `0x4D2D23A6E9001BD5` | GET_PED_CAUSE_OF_DEATH | Ped ped | Hash | ped |
| `0x03514C0A2156DBED` | GET_PED_COMBAT_MOVEMENT | Ped ped | int | ped |
| `0x2471D05F0626080D` | GET_PED_COMBAT_RANGE | Ped ped | int | ped |
| `0x376D4AEC811ACEE7` | GET_PED_CONFIG_FLAG | Ped ped, int flagId | b | ped |
| `0x294D59B6750719B8` | GET_PED_CROUCH_MOVEMENT | Entity entity0, Ped ped | int | ped |
| `0x2D3AC8F409FE9A1E` | GET_PED_CURRENT_MOVE_BLEND_RATIO | Ped ped, Vector3* speedX, Vector3* speedY | BOOL | ped |
| `0x9226B32EC3F94787` | GET_PED_DEFENSIVE_AREA_POSITION | Ped ped, BOOL p1 | Vector3 | ped |
| `0x68E5597FDCEE0EA2` | GET_PED_GRAPPLE_STATE | Ped ped | int | ped |
| `0x4A74FBEAC42030DA` | GET_PED_IS_BEING_GRAPPLED | Ped ped | BOOL | ped |
| `0x1106790C0F3A8B35` | GET_PED_IS_DOING_COMBAT_ROLL | Ped ped | BOOL | ped |
| `0xEE449C98F1661C40` | GET_PED_IS_GRAPPLING | Ped ped | BOOL | ped |
| `0x42615B6328A69F09` | GET_PED_LAST_DAMAGE_BONE | Ped ped, int* outBone | BOOL | ped |
| `0x49EC11AA34BD501D` | GET_PED_MAX_HEALTH | Ped ped | f | ped |
| `0x45784518C096EBA4` | GET_PED_MONEY | Ped ped | Hash | ped |
| `0x8173B594DC070A03` | GET_PED_NEARBY_PEDS | Ped ped, Any* sizeAndPeds, int ignore | void | ped |
| `0x05DEF27D30079634` | GET_PED_NEARBY_VEHICLES | Ped ped, Any* sizeAndVehs | void | ped |
| `0x833686498630267D` | GET_PED_PARACHUTE_STATE | Ped ped | int | ped |
| `0xE84E1C71BD022F0F` | GET_PED_RELATIONSHIP_GROUP_DEFAULT_HASH | Ped ped | Hash | ped |
| `0x9D26A0FB82422FB7` | GET_PED_RELATIONSHIP_GROUP_HASH | Ped ped | h | ped |
| `0x147B8D736C3749B2` | GET_PED_SOURCE_OF_DEATH | Ped ped | Entity | ped |
| `0x3EBFABE9D5A7677E` | GET_PED_SWEAT | ent ped | f | ped |
| `0xCEE51675E1677E84` | GET_PED_TIME_OF_DEATH | Ped ped | Hash | ped |
| `0x6FC6758E4241EB7C` | GET_PED_TO_PLAYER_WEAPON_DAMAGE_MODIFIER | Ped ped | float | ped |
| `0xF51D11EB6C918352` | GET_PED_TO_PLAYER_WEAPON_DAMAGE_MODIFIER_F51D | Ped ped | float | ped |
| `0x2DFE46C8D8A0DAA1` | GET_PLAYER_PED | int i0 | ent | ped |
| `0xF1508EDE145A52C5` | GET_RELATIONSHIP_BETWEEN_PEDS | Ped ped1, Ped ped2 | Hash | ped |
| `0x29BE432D90B37A53` | GET_SEAT_PED_IS_TRYING_TO_ENTER | Ped ped | int | ped |
| `0x27C85A0306D96E51` | GET_VEHICLE_PED_IS_ENTERING | Ped ped, BOOL b1 | Vehicle | ped |
| `0x5E332FCB7AB4364E` | HAS_MOTION_TYPE_ASSET_LOADED | Hash nameHash, Ped ped | BOOL | ped |
| `0x770BD74372134FD0` | HAS_PED_GOT_WEAPON | Ped ped, Hash weaponHash, int p2, BOOL onlyCheckPlayerInventory | b | ped |
| `0xF06B837EB8A6338C` | INSTANTLY_FILL_PED_POPULATION | h | void | ped |
| `0x4DAD90609788D24D` | IS_ANY_HOSTILE_PED_NEAR_POINT | Ped ped, Vector3 coords, float radius | BOOL | ped |
| `0x97604F3347D5F23A` | IS_CONVERSATION_PED_DEAD | Ped ped | BOOL | ped |
| `0xD225B15A307E896E` | IS_ENTITY_A_PED | Entity entity | b | ped |
| `0x01333AB0F11C0F28` | IS_INSTANTLY_FILL_PED_POPULATION_FINISHED | h | BOOL | ped |
| `0x292E82253C0F6216` | IS_MODEL_A_PED | Hash model | b | ped |
| `0x95CCFF1AC6674ED8` | IS_PED_AIMING_FROM_COVER | Ped ped | int | ped |
| `0x73934974EDACB3CB` | IS_PED_A_PLAYER | Ped ped | BOOL | ped |
| `0x20E676EC65B6801D` | IS_PED_BEING_JACKED | Ped ped | BOOL | ped |
| `0x2163A20D79C4DC10` | IS_PED_BEING_STEALTH_KILLED | Ped ped | BOOL | ped |
| `0x4BEC7117B045331C` | IS_PED_BEING_STUNNED | Ped ped, int p1 | BOOL | ped |
| `0x77EB5C9408E69D2F` | IS_PED_CARRYING_SOMETHING | Ped ped, Hash hash1 | BOOL | ped |
| `0xB74019DCAC1734B0` | IS_PED_CLIMBING | Ped ped | BOOL | ped |
| `0x7736AFC7CCE82124` | IS_PED_DEAD_OR_DYING | Ped ped, BOOL checkMeleeDeathFlags | BOOL | ped |
| `0xBABEDDB8459C2601` | IS_PED_DEFENSIVE_AREA_ACTIVE | Ped ped, BOOL p1 | BOOL | ped |
| `0x901064EEAAD847DB` | IS_PED_DIVING | Ped ped | BOOL | ped |
| `0xE4070D404D3F7933` | IS_PED_DOING_DRIVEBY | Ped ped | BOOL | ped |
| `0x4A3A181499F79EF6` | IS_PED_DUCKING | Ped ped | BOOL | ped |
| `0x06D92CB2E2B94BE8` | IS_PED_ENTERING_ANY_TRANSPORT | Ped ped | BOOL | ped |
| `0x91EFA767BEB9BE3D` | IS_PED_EVASIVE_DIVING | Ped ped, Any* evadingEntity | BOOL | ped |
| `0xF5ABA55C28E9B624` | IS_PED_FACING_PED | Ped ped, Ped otherPed, float angle | BOOL | ped |
| `0x0E3B205C046D5EFD` | IS_PED_FALLING | Ped ped | BOOL | ped |
| `0x79213F09C1A6D2FB` | IS_PED_FALLING_OVER | Ped ped | BOOL | ped |
| `0xA912A57F27C6BAF8` | IS_PED_FATALLY_INJURED | Ped ped | BOOL | ped |
| `0xC7E07B7D44331FF4` | IS_PED_FLEEING | Ped ped | BOOL | ped |
| `0xA8DDB87144F9D4D4` | IS_PED_GETTING_INTO_A_VEHICLE | Ped ped | BOOL | ped |
| `0xC81A652A609A243A` | IS_PED_GOING_INTO_COVER | Ped ped | int | ped |
| `0xF3E3D5CA78749769` | IS_PED_GROUP_LEADER | Ped ped, Entity entity1 | BOOL | ped |
| `0xCB98EE6E644FE1C7` | IS_PED_GROUP_MEMBER | Ped ped, Entity entity1, BOOL p2 | BOOL | ped |
| `0x8346923F030C85BA` | IS_PED_HEADING_TOWARDS_POSITION | Ped ped, Vector3 coords, float p4 | BOOL | ped |
| `0x9E8C9020C250ADBF` | IS_PED_HELMET_VISOR_UP | Ped ped | BOOL | ped |
| `0x566D8862467FF9E2` | IS_PED_HUMAN | Ped ped | BOOL | ped |
| `0xADB747C08A7C562C` | IS_PED_INVESTIGATING | Ped ped | BOOL | ped |
| `0xE2DA35F466854298` | IS_PED_IN_ANY_VEHICLE | Ped ped, BOOL b1, BOOL b2, BOOL atGetIn | BOOL | ped |
| `0x9959D871B7A60E03` | IS_PED_IN_COMBAT | Ped ped, Ped target | BOOL | ped |
| `0x2B53008BA76E353A` | IS_PED_IN_GROUP | Ped ped, BOOL b1 | BOOL | ped |
| `0xE152AEA6B1DF64D3` | IS_PED_IN_MELEE_COMBAT | Ped ped | BOOL | ped |
| `0xF0E3EDFF82317425` | IS_PED_IN_PARACHUTE_FREE_FALL | Ped ped | BOOL | ped |
| `0xD86446245C11B5F8` | IS_PED_IN_VEHICLE | Ped ped, Vehicle vehicle, BOOL b2, BOOL b3, BOOL atGetIn | BOOL | ped |
| `0xE2049E25B51B006E` | IS_PED_JACKING | Ped ped | BOOL | ped |
| `0xFF5F4068312543A6` | IS_PED_JUMPING | Ped ped | b | ped |
| `0xDFBB49C9BCC22001` | IS_PED_JUMPING_OUT_OF_VEHICLE | Ped ped | BOOL | ped |
| `0x8B7745B99260A055` | IS_PED_MALE | Ped ped | BOOL | ped |
| `0xCA75A408362AA4E5` | IS_PED_MODEL | Ped ped, Hash modelHash | BOOL | ped |
| `0x94C74948338D2A83` | IS_PED_ON_ANY_BIKE | Ped ped | BOOL | ped |
| `0x4C80A64DFE011982` | IS_PED_ON_FOOT | Ped ped | BOOL | ped |
| `0xA650C44D13A0991B` | IS_PED_ON_SPECIFIC_VEHICLE | Ped ped, Vehicle vehicle | BOOL | ped |
| `0x8671A054988DD514` | IS_PED_ON_VEHICLE | Ped ped, BOOL p1 | BOOL | ped |
| `0x0667F0282335E6E2` | IS_PED_PERFORMING_MELEE_ACTION | Ped ped, int p1, Hash p2 | BOOL | ped |
| `0xA7E3A4AAB81B1688` | IS_PED_RAGDOLL | Ped ped | b | ped |
| `0x273014C35F437051` | IS_PED_READY_TO_RENDER | Ped ped | BOOL | ped |
| `0x739BA6AEDB4EFF39` | IS_PED_RELOADING | Ped ped | BOOL | ped |
| `0x8A378F979DA488B2` | IS_PED_RESPONDING_TO_EVENT | Ped ped, Hash eventType | BOOL | ped |
| `0xBCC0D32988ADA440` | IS_PED_RESPONDING_TO_THREAT | Ped ped | BOOL | ped |
| `0x72CA8A3B6BECD283` | IS_PED_RUNNING_MELEE_TASK | Ped ped | BOOL | ped |
| `0x7D0DA88AD501AD08` | IS_PED_RUNNING_MOBILE_PHONE_TASK | Ped ped, BOOL b1 | BOOL | ped |
| `0x32F80E5ECB9E97D7` | IS_PED_SHOOTING | Ped ped | b | ped |
| `0x124601077D955A79` | IS_PED_SITTING_IN_ANY_VEHICLE | Ped ped | BOOL | ped |
| `0x86DCF03D57F755E2` | IS_PED_SITTING_IN_VEHICLE | Ped ped, Vehicle vehicle | BOOL | ped |
| `0xD3F03E97A81BA832` | IS_PED_SPRINTING | Ped ped | b | ped |
| `0x0B475DEBACF6BB09` | IS_PED_STOPPED | Ped ped | BOOL | ped |
| `0xED6A4B3D621CD89C` | IS_PED_SWIMMING | Ped ped | BOOL | ped |
| `0xAC66D0CB3FDB7965` | IS_PED_SWIMMING_UNDER_WATER | Ped ped | BOOL | ped |
| `0x201A0973BB2D72A2` | IS_PED_TRYING_TO_ENTER_A_LOCKED_VEHICLE | Ped ped | BOOL | ped |
| `0x2F7A08BAFF18CB97` | IS_PED_USING_ACTION_MODE | Ped ped | BOOL | ped |
| `0x7F07AEBCA854B5CF` | IS_PED_USING_ANY_SCENARIO | Ped ped, BOOL b1 | BOOL | ped |
| `0xA837DD93CB2953EE` | IS_PED_USING_SCENARIO_HASH | Ped ped, Hash scenarioHash | BOOL | ped |
| `0x4994306163ABFBE4` | IS_PED_USING_THIS_SCENARIO | Ped ped, Entity entity1 | BOOL | ped |
| `0x0A8CF4A1EE838F2E` | IS_PED_VAULTING | Ped ped | BOOL | ped |
| `0xC99EA0B790287E95` | KNOCK_OFF_PED_PROP | Ped ped, BOOL p1, BOOL p2, BOOL p3, BOOL p4 | void | ped |
| `0x83D657BEBA443458` | KNOCK_PED_OFF_VEHICLE | Ped ped | void | ped |
| `0x6471F11FF69D8A77` | PLAYER_PED_ID | - | ent | ped |
| `0x5363FF121E19A357` | PLAY_FACIAL_ANIM | Ped ped, int animName, int animDict | void | ped |
| `0x407CAB016DDD0CFF` | REGISTER_HATED_TARGETS_AROUND_PED | Ped ped, float radius, BOOL b2 | void | ped |
| `0x5C7123A3278C9102` | REGISTER_HATED_TARGETS_IN_AREA | Ped ped, Vector3 coords, float radius, BOOL b3 | void | ped |
| `0x05CB045DD0DA2651` | REGISTER_TARGET | Ped ped, Ped targetPed, BOOL p2 | void | ped |
| `0x89508FAC714D096F` | REMOVE_GROUP | Entity entity0 | void | ped |
| `0xEF8BAF568B2B1FD7` | REMOVE_PED_DEFENSIVE_AREA | Ped ped, BOOL toggle | void | ped |
| `0x04EB943D128BFF80` | REMOVE_PED_FROM_GROUP | Ped ped | - | ped |
| `0x3AE77C56ACC848DE` | REMOVE_PED_FROM_MOUNT | Ped ped, BOOL p1, BOOL p2 | void | ped |
| `0x54C6C25D4945DBBB` | REMOVE_RELATIONSHIP_GROUP | Hash groupHash | void | ped |
| `0x391D6299CE2E948B` | REMOVE_SCENARIO_BLOCKING_AREA | int p0, BOOL p1 | void | ped |
| `0xE6FAEF125DAE0161` | RESET_AI_WEAPON_DAMAGE_MODIFIER | Ped ped0 | void | ped |
| `0x9572274444721730` | RESET_PED_LAST_VEHICLE | Ped ped | void | ped |
| `0x74639FCA8E43717C` | RESURRECT_PED | Ped ped | - | ped |
| `0x773266317275327C` | REVIVE_INJURED_PED | Ped ped | void | ped |
| `0x22BE8DAB99B9F212` | SET_AI_MELEE_WEAPON_DAMAGE_MODIFIER | float modifier | void | ped |
| `0x102CF7460E47B459` | SET_AI_WEAPON_DAMAGE_MODIFIER | Ped ped0 | void | ped |
| `0x9268240B607556B2` | SET_BLOCKING_OF_NON_TEMPORARY_EVENTS | Ped ped, BOOL toggle | - | ped |
| `0xBB7A09AC66EE0B5D` | SET_BLOCKING_OF_NON_TEMPORARY_EVENTS_FOR_AMBIENT_PEDS_THIS_FRAME | BOOL p0 | void | ped |
| `0xBE1267E300BE4B4E` | SET_COMBAT_FLOAT | Ped ped, int combatType, float p2 | void | ped |
| `0x8794E410D8CADCC5` | SET_CORPSE_RAGDOLL_FRICTION | Ped ped, float p1 | void | ped |
| `0xFDB2AC92EFD1974D` | SET_CREATE_RANDOM_COPS | BOOL toggle | void | ped |
| `0xAB6883F352096D4D` | SET_CURRENT_PED_WEAPON | Ped ped, Hash weaponHash, BOOL equipNow, int attachPoint, BOOL p4, BOOL p5, int i6 | - | ped |
| `0xFBD03A3C4E6A0057` | SET_DRIVER_ABILITY | Ped driver, float ability | void | ped |
| `0x35EFB1C358CE09F7` | SET_DRIVER_AGGRESSIVENESS | Ped driver, float aggressiveness | void | ped |
| `0xF15B4D68212A50A5` | SET_DRIVER_RACING_MODIFIER | Ped driver, float modifier | void | ped |
| `0xA3A703D13AD1F07A` | SET_ENABLE_BOUND_ANKLES | Ped ped, BOOL toggle | void | ped |
| `0x2A9ABD0520E5074A` | SET_ENABLE_HANDCUFFS | Ped ped, BOOL p1, BOOL p2 | void | ped |
| `0x59A52021D56E49E8` | SET_ENABLE_PED_ENVEFF_SCALE | Ped ped, BOOL toggle | void | ped |
| `0x8132D53686975CF3` | SET_FORCE_FOOTSTEP_UPDATE | Ped ped, int toggle | void | ped |
| `0x508173E131D0A03C` | SET_GROUP_FORMATION | Entity entity0, int formationType | void | ped |
| `0xB3D736E9E262BAFF` | SET_GROUP_FORMATION_SPACING | Entity entity0, float x, float y, float z | void | ped |
| `0x73011B1BBEFD387A` | SET_GROUP_SEPARATION_RANGE | Entity entity0, float separationRange | void | ped |
| `0x903113263CD8863E` | SET_IK_TARGET | Ped ped, int ikIndex, Entity entityLookAt, int boneLookAt, Vector3 offset, int p7, int blendInDuration, int blendOutDuration | void | ped |
| `0xFE4B3F689A960CE5` | SET_LOOTING_FLAG | Ped ped, int lootFlag, BOOL enabled | void | ped |
| `0x9E39EF33DC678603` | SET_PARTICLE_FX_LOOPED_COLOUR | int ptfxHandle, float r, float g, float b, BOOL p4 | - | ped |
| `0xE2B62149851047A3` | SET_PED_ACCURACY | Ped ped, int accuracy | - | ped |
| `0xAB9A0431D587E69F` | SET_PED_AS_GROUP_LEADER | Ped ped, Entity entity1, BOOL p2 | void | ped |
| `0x9A24CE4A60CB7F01` | SET_PED_AS_GROUP_MEMBER | Ped ped, Entity entity1 | - | ped |
| `0xF7BC525D02CEA2CF` | SET_PED_BOUNDS_ORIENTATION | Ped ped, float p2 | void | ped |
| `0xEC4B37BE93C4B292` | SET_PED_CAN_ARM_IK | Ped ped, BOOL toggle | void | ped |
| `0xE4B883B7859ACA96` | SET_PED_CAN_BE_KNOCKED_OFF_VEHICLE | Ped ped, int state | void | ped |
| `0x067870A89C73FC4F` | SET_PED_CAN_BE_TARGETED_WHEN_INJURED | Ped ped, BOOL toggle | void | ped |
| `0xD3AACF233EE3E7F6` | SET_PED_CAN_HEAD_IK | Ped ped, BOOL toggle | void | ped |
| `0x66DA58F19C8C2ECB` | SET_PED_CAN_PLAY_AMBIENT_ANIMS | Ped ped, BOOL toggle | void | ped |
| `0xEADAB8BFF14FA7A2` | SET_PED_CAN_PLAY_AMBIENT_BASE_ANIMS | Ped ped, BOOL toggle | void | ped |
| `0xCDFA7FDB450DF3AB` | SET_PED_CAN_PLAY_GESTURE_ANIMS | Ped ped, BOOL p1, int p2 | void | ped |
| `0xA95AB1D54ED7C88F` | SET_PED_CAN_RAGDOLL | Ped ped, BOOL toggle | - | ped |
| `0x16F545DA2066C11A` | SET_PED_CAN_RAGDOLL_FROM_PLAYER_IMPACT | Ped ped, BOOL toggle | void | ped |
| `0x4C0DB9B8D1D0BDBF` | SET_PED_CAN_TELEPORT_TO_GROUP_LEADER | Ped pedHandle, Entity entity1, BOOL toggle | void | ped |
| `0xF9BCB98713B97913` | SET_PED_CAN_USE_AUTO_CONVERSATION_LOOKAT | Ped ped, BOOL toggle | void | ped |
| `0x137CC21DC9B20A99` | SET_PED_CAPSULE | Ped ped, float value, BOOL b2 | void | ped |
| `0xC94D0257389DD3F2` | SET_PED_COMBAT_ABILITY | Ped ped, int abilityLevel | void | ped |
| `0xF86A1FE660886B8C` | SET_PED_COMBAT_ATTRIBUTES | Ped ped, int attributeId, BOOL enabled | - | ped |
| `0x65042FA8B2635EFF` | SET_PED_COMBAT_MOVEMENT | Ped ped, int combatMovement | void | ped |
| `0x4DC1B684C39F98B8` | SET_PED_COMBAT_RANGE | Ped ped, int combatRange | void | ped |
| `0x40BE3B9CE6EC01B3` | SET_PED_CONFIG_FLAG | Ped ped, int flagId, BOOL value | - | ped |
| `0xC5B50052BEC39389` | SET_PED_DEFENSIVE_AREA_DIRECTION | Ped ped, Vector3 vec1, BOOL p4 | void | ped |
| `0x7EBB327E03C24663` | SET_PED_DEFENSIVE_AREA_VOLUME | Ped ped, Volume volume, BOOL p2, BOOL p3, BOOL p4 | void | ped |
| `0x20E10293D13ADD21` | SET_PED_DENSITY_MULTIPLIER_THIS_FRAME | float multiplier | void | ped |
| `0xD557018F55A58131` | SET_PED_DESIRED_HEADING | Ped ped, float heading | void | ped |
| `0x904A2993EA9F3327` | SET_PED_EMISSIVE_SCALE | Ped ped, float intensity | void | ped |
| `0x5ED52756653A880A` | SET_PED_FIRING_PATTERN | Ped ped, Hash patternHash | void | ped |
| `0x837128368F5D2EEC` | SET_PED_FLEE_ATTRIBUTES | Ped ped, int attributeFlags, BOOL enable | void | ped |
| `0x495269F5600BB849` | SET_PED_GRAVITY | Ped ped, BOOL toggle | void | ped |
| `0x139430C3F4224726` | SET_PED_GROUP_MEMBER_PASSENGER_INDEX | Ped ped, int index | void | ped |
| `0xB97496400434A90C` | SET_PED_INFINITE_AMMO | ent ped, b | - | ped |
| `0x494358BE0455E1F9` | SET_PED_INFINITE_AMMO_CLIP | Ped ped, BOOL toggle | - | ped |
| `0x61E3F9C208A4F29D` | SET_PED_INTO_VEHICLE | Ped ped, Vehicle vehicle, int seatIndex | void | ped |
| `0xA4FB052CBF9330AA` | SET_PED_IS_DRUNK | Ped ped, BOOL enabled, float drunknessLevel | - | ped |
| `0x2291AF73CC59F274` | SET_PED_IS_IGNORED_BY_AUTO_OPEN_DOORS | Ped ped, BOOL p1 | void | ped |
| `0xF043FD1068E2C789` | SET_PED_KEEP_TASK | Ped ped, BOOL toggle | - | ped |
| `0xF3E72068519FFBED` | SET_PED_LASSO_HOGTIE_FLAG | Ped ped, int flagId, BOOL value | void | ped |
| `0x900601423C690A47` | SET_PED_LEG_IK_MODE | Ped ped, int mode | void | ped |
| `0xB0CBE62C0A09C873` | SET_PED_MAX_HEALTH | Ped ped, int value | void | ped |
| `0xBD882D146BFE0D2D` | SET_PED_MAX_MOVE_BLEND_RATIO | Ped ped, float value | void | ped |
| `0xF99DEEC2BC37AE96` | SET_PED_MAX_TIME_IN_WATER | Ped ped, float value | void | ped |
| `0xD7261ADD945BD73A` | SET_PED_MAX_TIME_UNDERWATER | Ped ped, float value | - | ped |
| `0x797B3E4A563769F1` | SET_PED_MONEY | Ped ped, int amount | void | ped |
| `0x5AF5C62EF7A407F0` | SET_PED_MOVE_RATE_OVERRIDE | Ped ped, float value | void | ped |
| `0x58A512C26B26B40E` | SET_PED_PLAYS_HEAD_ON_HORN_ANIM_WHEN_DIES_IN_VEHICLE | Ped ped, BOOL toggle | void | ped |
| `0xAE786617524C0DF9` | SET_PED_RELATIONSHIP_GROUP_DEFAULT_HASH | Ped ped, Hash hash | void | ped |
| `0x7D62226D37F58B53` | SET_PED_RELATIONSHIP_GROUP_HASH | Ped ped, Hash hash | - | ped |
| `0x66F8AD239EB25FDD` | SET_PED_SHOOT_RATE | Ped ped, int shootRate | void | ped |
| `0x81C4E1157FDF6D4F` | SET_PED_SHOULD_PLAY_COMBAT_SCENARIO_EXIT | Ped ped, Vector3 coords, int lookIntensity | BOOL | ped |
| `0x1F7B846F1396CA14` | SET_PED_SHOULD_PLAY_DIRECTED_NORMAL_SCENARIO_EXIT | Ped ped, Vector3 coords | BOOL | ped |
| `0xFE2D22B89D0252A1` | SET_PED_SHOULD_PLAY_EMOTIONAL_SCENARIO_EXIT | Ped ped, Vector3 coords, int lookIntensity | BOOL | ped |
| `0x13CCE58F11127050` | SET_PED_SHOULD_PLAY_FLEE_SCENARIO_EXIT | Ped ped, Vector3 coords, int lookIntensity | BOOL | ped |
| `0xADDBC5CF0E3FC5AC` | SET_PED_SHOULD_PLAY_IMMEDIATE_SCENARIO_EXIT | Ped ped | void | ped |
| `0xB0D524675C56D663` | SET_PED_SHOULD_PLAY_NORMAL_SCENARIO_EXIT | Ped ped | void | ped |
| `0x6D68EE83B9C7FCBD` | SET_PED_SHOULD_PLAY_QUICK_SCENARIO_EXIT | Ped ped, Vector3 coords, int lookIntensity | BOOL | ped |
| `0x8C68B7FB62CEAE5C` | SET_PED_SPHERE_DEFENSIVE_AREA | Ped ped, Vector3 coords, float radius, BOOL p5, BOOL p6, BOOL p7 | void | ped |
| `0xA69C82E0D84FBFA0` | SET_PED_SWEAT | Ped ped, float sweat | - | ped |
| `0x67DC25B5F8FC46F8` | SET_PED_TARGET_LOSS_RESPONSE | Ped ped, int responseType | void | ped |
| `0xEE484EF528851B79` | SET_PED_TO_PLAYER_WEAPON_DAMAGE_MODIFIER | Ped ped, float damageModifier | void | ped |
| `0xAA6EFD3E734DAAC3` | SET_PED_UPPER_BODY_DAMAGE_ONLY | Ped ped, BOOL toggle | void | ped |
| `0x1F04AC9828A5330A` | SET_PED_USING_ACTION_MODE | Ped ped, BOOL p1, int p2 | void | ped |
| `0xF84ACFE64AB7A1B6` | SET_PED_WETNESS_ENABLED_THIS_FRAME | Ped ped | void | ped |
| `0x2DA8E55FBB349BB8` | SET_PED_WETNESS_HEIGHT | Ped ped, float height | void | ped |
| `0xC8DA141170B917D8` | SET_POP_CONTROL_SPHERE_THIS_FRAME | Vector3 coords, float min, float max | void | ped |
| `0x988D727BD996A138` | SET_RAGDOLL_BLOCKING_FLAGS | Ped ped, int blockingFlag | void | ped |
| `0xC8A5C85240DA1476` | SET_RELATIONSHIP_BETWEEN_GROUPS | int relationship, Hash group1, Hash group2 | void | ped |
| `0x72B764C3DFEE0542` | SET_RELATIONSHIP_GROUP_AFFECTS_WANTED_LEVEL | Hash group, BOOL p1 | void | ped |
| `0x5E3FC76785AA9EBC` | SET_SCENARIO_PED_DENSITY_MULTIPLIER_THIS_FRAME | float multiplier | void | ped |
| `0xD9020AF1FD9C13AF` | SET_SCRIPTED_ANIM_SEAT_OFFSET | Ped ped, float p1 | void | ped |
| `0x73BB503D59CA3EE4` | SPAWNPOINTS_GET_NUM_SEARCH_RESULTS | h | int | ped |
| `0x380A916FD7F381C5` | SPAWNPOINTS_GET_SEARCH_RESULT | int randomInt, Vector3* x, Vector3* y, Vector3* z | void | ped |
| `0x69FFE0A1C398AF96` | SPAWNPOINTS_IS_SEARCH_ACTIVE | h | BOOL | ped |
| `0xCD5AC2445A790414` | SPAWNPOINTS_IS_SEARCH_COMPLETE | h | BOOL | ped |
| `0x57F5E86D0BBA2172` | SPAWNPOINTS_IS_SEARCH_FAILED | h | BOOL | ped |
| `0x6F52AD9BD206FC73` | SPAWNPOINTS_START_SEARCH | Vector3 coords, float width, float p4, int spawnpointsFlag, float p6, int duration, float f6, float p8 | void | ped |
| `0x4F8D9BFB6F7973B3` | START_PARTICLE_FX_LOOPED_ON_ENTITY_BONE | h fx, ent, i bone, vec offset, vec rot, f scale, b, b, b, i | i | ped |
| `0xAEF262DAD70A4BA1` | START_PARTICLE_FX_NON_LOOPED_AT_COORD | h fx, vec pos, vec rot, f scale, b, b, b, i | i | ped |
| `0x57CE79C1E5D77DA6` | START_PARTICLE_FX_NON_LOOPED_ON_ENTITY_BONE | h fx, ent, i bone, vec offset, vec rot, f scale, b, b, b, i | i | ped |
| `0x863676D6BA6A670A` | STOP_PARTICLE_FX_LOOPED | int ptfxHandle, BOOL p1 | - | ped |
| `0xF8453B7B0E991B7B` | TASK_COMBAT_PED | Ped ped, Ped targetPed, Hash hash2, int i3, int combatFlags, int threatResponseFlags | - | ped |
| `0x38D4FA96D7A2C93A` | TIME_SINCE_PED_LAST_SHOT | Ped ped | float | ped |
| `0x84FAC91ED5FE7B56` | VI_CREATE_PED_ASYNC | Any any0, Vector3 vec1, float f2, BOOL b3, BOOL b4, BOOL b5, Any any6, Any any7, int i8, BOOL b9, Entity entity10, int i11 | Any | ped |
| `0x8A0D044446E8FB87` | VI_GET_PED_VITAL | Ped ped, int index | float | ped |
| `0x2E7315027B8AAD03` | VI_IS_PED_USABLE | Ped ped, int allowFlags | BOOL | ped |
| `0x588E4FFF067FF55E` | WAS_PED_KILLED_BY_STEALTH | Ped ped | BOOL | ped |
| `0xC638CB8380F71D9F` | WAS_PED_KILLED_BY_TAKEDOWN | Ped ped | BOOL | ped |
| `0x153112DE9E89808C` | WAS_PED_KNOCKED_OUT | Ped ped | BOOL | ped |
| `0x1F007AA6EE4B663E` | WAS_PED_SKELETON_UPDATED | Ped ped | BOOL | ped |
| `0x84CC840F164E97AD` | _ADD_PED_STAY_OUT_VOLUME | Ped ped, Volume volume | int | ped |
| `0x1A24ECD6B3C636A5` | _ADD_SCENARIO_BLOCKING_VOLUME | Volume volume, BOOL p1, int flag | int | ped |
| `0x015459341C6A1F83` | _APPEARANCE_REQUEST_ADD_ITEM | h request, h item | - | ped |
| `0x702229C7017811F7` | _APPEARANCE_REQUEST_REPLACE_ITEM | h request, h item | - | ped |
| `0x33E80177B03DA5B6` | _APPLY_APPEARANCE_REQUEST_TO_PED | ent ped, h request, i | - | ped |
| `0xCB938A84ADA7AA53` | _APPLY_APPEARANCE_REQUEST_TO_PED_2 | ent ped, h request, i, ptr, i | i | ped |
| `0xC4A66B60B1AB2291` | _APPLY_APPEARANCE_REQUEST_TO_PED_3 | ent, i | i | ped |
| `0x01905CE10F8F2159` | _APPLY_APPEARANCE_REQUEST_TO_PED_4 | ent, i | i | ped |
| `0x6C11AB8DA1BDF00D` | _ARE_ALL_AMBIENT_PED_RESERVATIONS_READY | h | BOOL | ped |
| `0x7587D23F83FF303B` | _ATTACH_VOLUME_TO_ENTITY | Volume volume, Entity entity, Vector3 offset, Vector3 rot, int p8, BOOL p9 | void | ped |
| `0x5C4FE9FEF1561534` | _CAN_PED_HEAR_TARGET_PED | Ped source, Ped listener | BOOL | ped |
| `0x3F1794613C2B48AB` | _CHANGE_PED_STAMINA | Ped ped, float amount | BOOL | ped |
| `0xD7CD496F877EA03A` | _CLEAR_PED_COMBAT_STYLE | Ped ped, int p1 | void | ped |
| `0x32834DC6E05ECD34` | _CLEAR_PED_COMBAT_STYLE_MOD | Ped ped, Hash combatStyleModHash | void | ped |
| `0x2705DD77A70824A4` | _CLEAR_PED_DESIRED_LOCO_MOTION_TYPE | Ped ped | void | ped |
| `0x16CFD25ABCDDB94E` | _CLEAR_PED_INFINITE_AMMO_FOR_WEAPON | ent ped, h weapon | - | ped |
| `0x8028290CFD9E5C58` | _CLONE_PED_2 | ent, i, i, ?, i, ptr, i | - | ped |
| `0xF9862919B940D57E` | _COMPUTE_PED_MOVE_BLEND_RATIO_FOR_MAX_SPEED | Ped ped, float maxMoveBlendRatio | float | ped |
| `0xF3C87E2F9F2FF6B1` | _CREATE_APPEARANCE_REQUEST | ptr out | - | ped |
| `0xCF902F3C2A90438D` | _CREATE_PED_BY_ID | h, ?, ?, f, i, i, i, ptr, i, ptr, ptr, i | i | ped |
| `0x0565F19B487129C6` | _CREATE_PED_BY_ID_2 | h, ?, ?, f, i, i, i, ptr, i, ptr, ptr, i | i | ped |
| `0xE41AC3D7E6368A47` | _DETACH_VOLUME_FROM_ENTITY | Volume volume, Entity entity | void | ped |
| `0xA7167B7E74C34F7E` | _FAKE_SET_PED_LOCO_INJURED | Ped ped, BOOL enabled, float f2 | void | ped |
| `0x7CB2C44217AD78A0` | _FINALIZE_APPEARANCE_REQUEST | h request | - | ped |
| `0xA2BACC75E3178AAF` | _FORCE_PED_DEATH | Ped ped, Ped pedKiller, Hash weapon | void | ped |
| `0xA68945DD236D8C26` | _GET_ACCURACY_AGAINST_LOCAL_PLAYER_MODIFIER | Ped ped | float | ped |
| `0x0FCD5772D974C514` | _GET_BLOCKING_OF_NON_TEMPORARY_EVENTS | Ped ped | BOOL | ped |
| `0x3720BA1186BBC2A9` | _GET_CARRIER_AS_HUMAN | Entity entity | Ped | ped |
| `0x21FFB32BF647C197` | _GET_CARRIER_AS_PED | Entity entity | Ped | ped |
| `0xB0D3D66927F932D5` | _GET_FIRST_ENTITY_PED_IS_CARRYING | Ped ped | Entity | ped |
| `0xFF836F94EC5E4F9E` | _GET_GROUP_FORMATION | Entity entity0 | int | ped |
| `0xEDFEB46DCCEAAF4D` | _GET_IS_PED_IN_DISPUTE_WITH_PED | Ped ped, Ped pedInDisputeWith | BOOL | ped |
| `0x356EA71DCEC88712` | _GET_NUM_FREE_SLOTS_IN_PED_POOL | h | Hash | ped |
| `0x9E355B979D21B90F` | _GET_NUM_RESERVED_AMBIENT_PEDS_DESIRED | h | Hash | ped |
| `0x887E6440A3E97AAD` | _GET_NUM_RESERVED_AMBIENT_PEDS_READY | h | Hash | ped |
| `0x9B2B5774602469A3` | _GET_PED_ARMOUR_SLOT | Ped ped, int index | f | ped |
| `0x67D296BAB670D188` | _GET_PED_BLACKBOARD_BOOL | Ped ped, int variableName | BOOL | ped |
| `0xEE704BA1A91A72B2` | _GET_PED_BLACKBOARD_FLOAT | Ped ped, int variableName | float | ped |
| `0x4406F5C340A186E4` | _GET_PED_BLACKBOARD_HASH | Ped ped, int variableName | Hash | ped |
| `0xBBA013AE1394A641` | _GET_PED_BRAWLING_STYLE | Ped ped | Hash | ped |
| `0x91D61B1C33D4DFA6` | _GET_PED_COMBAT_ATTRIBUTE | Ped ped, int attributeIndex | BOOL | ped |
| `0x0174F4B57710012A` | _GET_PED_DAMAGE_CLEANLINESS | Ped ped | int | ped |
| `0xF87CC96410D19078` | _GET_PED_DEFENSIVE_VOLUME | Ped ped, BOOL p1 | Volume | ped |
| `0xB965429790489BBD` | _GET_PED_DRUNKNESS | Ped ped | float | ped |
| `0xCB46515410D66217` | _GET_PED_FOCUS_FRACTION | Ped ped, int abilityType | f | ped |
| `0x9DD62CE82F48514A` | _GET_PED_GRAPPLER | Ped ped | Ped | ped |
| `0xF0290C1C8AC4EA52` | _GET_PED_GRAPPLE_STYLE | Ped ped | Hash | ped |
| `0xBB4954CB6B81BC0A` | _GET_PED_HAS_INTERACTED_WITH_PLAYER | Ped targetPed, int i1, int flag, int durationMs | BOOL | ped |
| `0x90E268493C66A2C6` | _GET_PED_HAS_SIMPLE_PLAYER_MEMORY_CHANGED | Ped ped, int memoryType, int ms | BOOL | ped |
| `0x8DEE048BE2B6E330` | _GET_PED_HEIGHT | Ped ped | float | ped |
| `0x4507736D2852C381` | _GET_PED_INTERACTION_PERSONALITY | Ped ped | Hash | ped |
| `0x625203BDE08EB185` | _GET_PED_LAST_DROPPED_HAT | Ped ped | Object | ped |
| `0x7B4746AD264EF619` | _GET_PED_LIFE_STATE | ent ped | i | ped |
| `0x25E96F6F9C85BA19` | _GET_PED_MAX_TIME_UNDERWATER | ent | f | ped |
| `0x743FFF14B2F2D1C2` | _GET_PED_REGISTER_PROP | Ped ped, int propName, BOOL detachProp | Entity | ped |
| `0x9D606DF3D4562840` | _GET_PED_SEEING_RANGE | Ped ped | float | ped |
| `0x76C5574A88A5E358` | _GET_PED_STAMINA | Ped ped | float | ped |
| `0x3F29BC097139E9E0` | _GET_RELATIONSHIP_LEVEL | i | i | ped |
| `0x90E741FD01D39097` | _GET_RELATIONSHIP_POINTS | - | i | ped |
| `0xDDD5FF1AB18934A8` | _GET_SEAT_PED_IS_IN | Ped ped | i | ped |
| `0xA65F76A47DA0922A` | _GET_STAMINA_DEPLETION_MULTIPLIER | Ped ped | float | ped |
| `0x09CB540F1897814D` | _GET_STAMINA_RECHARGE_MULTIPLIER | Ped ped | float | ped |
| `0xD60941296D371535` | _GET_TOTAL_PED_DAMAGE_FROM_AI | Ped ped | float | ped |
| `0x7A514E53A338357C` | _GET_WARDROBE_ENTRY | h | i | ped |
| `0xB6A912351184D06A` | _GET_WARDROBE_ENTRY_2 | h | i | ped |
| `0x338DA2FB7665FB50` | _GIVE_ITEM_TO_PED | Ped ped, Hash hash1, Hash weaponCollection | - | ped |
| `0xCAC8B3FE410DB19E` | _GIVE_ITEM_TO_PED_2 | ent, i, i, ptr, i | i | ped |
| `0xFCB8DFE9665755DB` | _HAS_APPEARANCE_REQUEST_LOADED | h request, i | b | ped |
| `0x9EC01035D60317DA` | _HAS_PED_BEEN_SHOVED_RECENTLY | Ped ped, int ms | BOOL | ped |
| `0xD96A260621C6FB4D` | _HAS_PED_EMOTIONAL_PRESET_LOADED | Ped ped, int name | BOOL | ped |
| `0x94781DCF48244D67` | _HAS_PED_SHOT_RECENTLY | Ped ped, float seconds | BOOL | ped |
| `0xE63EAC6E775AA9B4` | _IS_ANIMAL_SKINNED | Ped ped | BOOL | ped |
| `0xFBD63755D7BFF6D3` | _IS_LOCAL_PLAYER_STORY_PED | - | i | ped |
| `0x4972AD4AA69BCBDB` | _IS_PED_CLIMBING_LADDER | Ped ped | BOOL | ped |
| `0x0A8FE2EB4F79373F` | _IS_PED_COWERING | Ped ped | int | ped |
| `0x10E774DDAF0EDB19` | _IS_PED_DRUNK | Ped ped | BOOL | ped |
| `0x47C1D415A88864AA` | _IS_PED_INTIMIDATED | Ped ped | BOOL | ped |
| `0xE6F8F3C623772F98` | _IS_PED_IN_NAVIGABLE_WATER | Ped ped | BOOL | ped |
| `0xAF04EE80F87F8954` | _IS_PED_IN_POINT | Ped ped, Vector3 coords, float radius, BOOL p5 | BOOL | ped |
| `0x185F1F0E6E889F30` | _IS_PED_LEADING_ANY_GROUP | Ped ped, BOOL b1 | BOOL | ped |
| `0x518ED3FC144DF729` | _IS_PED_USING_ACTION_MODE_2 | Ped ped | BOOL | ped |
| `0x17786714AEFDCF83` | _IS_PED_VISIBILITY_TRACKED | Ped ped | BOOL | ped |
| `0x144626C96E5A0634` | _IS_SCENARIO_BLOCKING_AREA_VALID | int p0 | BOOL | ped |
| `0x7CA254F9DFD62ED1` | _IS_TYPED_ID_LOCAL | ptr id | b | ped |
| `0xB50C7619AE6B8700` | _MERGE_PED_LOOK_INTO_APPEARANCE_REQUEST | ent ped, h request | - | ped |
| `0x87B5595CE1FE8BFB` | _PED_APPLY_SPEECH_RELATIONSHIP | Ped ped, Hash p1 | BOOL | ped |
| `0xD45080B26CA3091B` | _PED_CLEAR_LOCO_MOTION | Ped ped | void | ped |
| `0xB74A8687554FAF25` | _PED_EMOTIONAL_PRESET_LOCO_MOTION | Ped ped, int presetName, Ped targetPed, int duration, int flag | void | ped |
| `0x21F60CB9D4B31E8F` | _PED_REMOVE_SPEECH_RELATIONSHIP | Ped ped, Hash p1 | void | ped |
| `0xCBD9917D3B6B3895` | _PED_SET_SIMPLE_PLAYER_MEMORY | Ped ped, int memoryType | void | ped |
| `0xCA87839BF9056B37` | _PED_WAS_KILLED_BY_HEADSHOT | Ped ped | BOOL | ped |
| `0x8D7FC24751107432` | _RELEASE_APPEARANCE_REQUEST | h request | - | ped |
| `0xBB6F93202184D4BE` | _REMOVE_MOTION_TYPE_ASSET | Hash nameHash, Ped ped | void | ped |
| `0xACC865CD59098413` | _REMOVE_PED_BLACKBOARD_BOOL | Ped ped, int variableName | void | ped |
| `0xE47FDF45BEEE761A` | _REMOVE_PED_BLACKBOARD_FLOAT | Ped ped, int variableName | void | ped |
| `0xBDEA986FF1E8C879` | _REMOVE_PED_BLACKBOARD_HASH | Ped ped, int variableName | void | ped |
| `0x587EC1987E48ABD7` | _REMOVE_PED_BLACKBOARD_INT | Ped ped, int variableName | void | ped |
| `0xFE57DAA503C454E7` | _REMOVE_PED_EMOTIONAL_PRESET | Ped ped, int name | void | ped |
| `0xAF4381759A6B481F` | _REMOVE_PED_FROM_GROUP_2 | ent | - | ped |
| `0x2D24BE0AF354BFB3` | _REMOVE_PED_STAY_OUT_VOLUME | Ped ped, Volume volume | BOOL | ped |
| `0xC2735C01B8F8163D` | _REMOVE_TARGET | Ped ped, Ped targetPed | void | ped |
| `0x656E61FC0815DAF4` | _REQUEST_MOTION_TYPE_ASSET | Hash nameHash, Ped ped | void | ped |
| `0x9FB536C1F4096ED3` | _REQUEST_OUTFIT_APPEARANCE | h outfit, h variant, ptr out | - | ped |
| `0x52E66EA0A3C3AA15` | _REQUEST_PED_EMOTIONAL_PRESET | Ped ped, int name | void | ped |
| `0x2570FD4B126A7D4C` | _RESERVE_AMBIENT_PEDS | int numPeds | void | ped |
| `0xE01E29BB0FF71F45` | _RESERVE_AMBIENT_PEDS_TOTAL | int numPeds | void | ped |
| `0x38FC39F2C9AEC500` | _RESET_PED_STAMINA | Ped ped | void | ped |
| `0xE899752C3DD99559` | _SET_ACCURACY_AGAINST_LOCAL_PLAYER_MODIFIER | Ped ped, float modifier | void | ped |
| `0x1DF591DA54F2AAC0` | _SET_AMBIENT_PED_DENSITY_MULTIPLIER_THIS_FRAME | float multiplier | void | ped |
| `0x02B214F5F961220E` | _SET_CURRENT_DEFENSE_AGAINST_PLAYERS_MODIFIER | Ped horse, float modifier | void | ped |
| `0xDFBB931DB8709466` | _SET_FORMATION_AUTO_ASSIGN_POSITION | Entity entity0, BOOL toggle | void | ped |
| `0x57C5EAAF21E4E6F8` | _SET_HEALTH_RECHARGE_MULTIPLIER | Ped ped, float f1 | void | ped |
| `0x18E46995002AB260` | _SET_PED_ACTIVATE_WOUND_EFFECT | Ped ped, int p1, int boneId, Vector3 vec3, Vector3 vec4, float p9 | void | ped |
| `0x378F4D204D7A52F1` | _SET_PED_ACTIVE_PLAYER_TYPE | Ped ped, Hash playerType | void | ped |
| `0xC3357AF4A6E5DEC9` | _SET_PED_ARMOUR_SLOT | Ped ped, float value, int index | - | ped |
| `0x3E81CFC1C0233E07` | _SET_PED_ATTRIBUTE_FRACTION | ent ped, i attribute, f | - | ped |
| `0xE734F08A346BFE06` | _SET_PED_BLACKBOARD_BOOL | Ped ped, int variableName, BOOL value, int removeTimer | void | ped |
| `0xB0141D42BC83F724` | _SET_PED_BLACKBOARD_FLOAT | Ped ped, int variableName, float value, int removeTimer | void | ped |
| `0x30E9A1F2589D3629` | _SET_PED_BLACKBOARD_HASH | Ped ped, int variableName, int value, int removeTimer | void | ped |
| `0xB3C09450A0ACFEF3` | _SET_PED_BLACKBOARD_INT | Ped ped, int variableName, int value, int removeTimer | void | ped |
| `0xD7732A927457C33B` | _SET_PED_BRAWLING_STYLE | Ped ped, Hash brawlingStyle | void | ped |
| `0x20881BB60296BC49` | _SET_PED_CAN_BE_LASSOED | Ped ped, BOOL toggle | void | ped |
| `0xBE1B8DA3428AAFFE` | _SET_PED_COMBAT_ATTRIBUTE_HASH | Ped ped, Hash p1 | void | ped |
| `0x8F444F566DC75C26` | _SET_PED_COMBAT_BEHAVIOUR | Ped ped, Hash behaviour | void | ped |
| `0x8BC575A37533FAF9` | _SET_PED_COMBAT_STYLE | Ped ped, Hash combatStyleHash, int p2, float duration | void | ped |
| `0x5917EB1574E171CA` | _SET_PED_COMBAT_STYLE_MOD | Ped ped, Hash combatStyleModHash, float duration | void | ped |
| `0xFE57F85A8AD78DFE` | _SET_PED_DAMAGE_CLEANLINESS | Ped ped, int damageCleanliness | void | ped |
| `0x9BF4C613E7ABDE83` | _SET_PED_DEFENSIVE_SPHERE_ATTACHED_TO_ENTITY | Ped ped, Entity entity, Vector3 coords, float radius, BOOL p6, BOOL p7 | void | ped |
| `0x13334B63760A1852` | _SET_PED_DESIRED_LOCO_MOTION_TYPE | Ped ped, int locoMotionType | void | ped |
| `0x9985AF28452D5CEE` | _SET_PED_DESIRES_GROUP | Ped ped, BOOL toggle | void | ped |
| `0x74C5D2DAF356C98E` | _SET_PED_FOCUS_FRACTION | ent ped, i slot, f | - | ped |
| `0xDC4745A9D456E737` | _SET_PED_HEADSHOT_DAMAGE_MULTIPLIER | Ped ped, float multiplier | void | ped |
| `0xFC4BC5C80947D031` | _SET_PED_HEALTH_CONFIG | Ped ped, Hash configHash | void | ped |
| `0x307E45B8298490C4` | _SET_PED_INCAPACITATION_FLAGS | Ped ped, int flags, BOOL b2 | void | ped |
| `0x0C193C41D7E53FD3` | _SET_PED_INFINITE_AMMO_FOR_WEAPON | ent ped, h weapon, b | - | ped |
| `0xF8EFA055DB37D109` | _SET_PED_INTERACTION_PERSONALITY | Ped ped, Hash personality | void | ped |
| `0xC8E38BF83B750BDF` | _SET_PED_MELEE_ACTION | Ped ped, Hash actionHash | - | ped |
| `0x52D2DBC84749BCF1` | _SET_PED_PERSONALITY | Ped ped, Hash personality | void | ped |
| `0x703C39E53E856B33` | _SET_PED_RAGDOLL_BONE_SCALE | Ped ped, int boneId, Vector3 scale | void | ped |
| `0xDBD39D942FA529E0` | _SET_PED_VOICE_VOLUME | Ped ped, float volume | void | ped |
| `0x8F175D3406300A44` | _SET_PED_WETNESS_AMOUNT | Ped ped, float amount | void | ped |
| `0xEAC984ABE6E8C3C0` | _SET_PLAYER_GREET_DISABLED_FOR_PED | Ped ped, int i1, int duration | void | ped |
| `0xE511D254B392363D` | _SET_RELATIONSHIP_POINTS | i points, i | - | ped |
| `0xB73A05ABFF4ED420` | _SET_RELATIONSHIP_POINTS_CAP | i | - | ped |
| `0x2A5FB5EBF1CD7145` | _SET_RELATIONSHIP_POINTS_FLOOR | i | - | ped |
| `0x0AA5AD4EC65D03A5` | _SET_REMOVE_PED_NETWORKED | Ped ped, int p1 | void | ped |
| `0x45F42D03FD7184C4` | _SET_STAGED_PED_FLAG | Ped ped | void | ped |
| `0x7A276DB410A5C2DD` | _SET_STAMINA_DEPLETION_MULTIPLIER | Ped ped, float f1 | void | ped |
| `0xC5754B5BCBA36066` | _SET_STAMINA_RECHARGE_MULTIPLIER | Ped ped, float f1 | void | ped |
| `0x46EC379F8C4906F8` | _SET_TOTAL_PED_DAMAGE_FROM_AI | Ped ped, float totalDamage | void | ped |
| `0xEAAB194FB3A80D82` | _SHOOT_TRIGGER_AT_COORDS | Ped ped, Vector3 coords, BOOL p4, float p5, int p6, float p7 | Entity | ped |
| `0xD4EBCC4AF61C873A` | _TOGGLE_PLAYER_PED_FLINCH | Ped ped, Vector3 coords, float scale | void | ped |
| `0x859AE38E82B18F59` | _UNRESERVE_AMBIENT_PEDS | int numPeds | void | ped |
| `0x726EE0B6994E3488` | _UPDATE_PED_WOUND_EFFECT | Ped ped, float value | void | ped |
| `0x44C88ED01F49E127` | _WARP_PED_OUT_OF_VEHICLE | Ped ped | void | ped |
| `0xE14D40F7F7B2B95D` | VI_GET_PERSCHAR_CHARACTER_HASH | Entity persChar | int | perschar |
| `0xCFF4391AEED220A9` | VI_GET_PERSISTENT_CHARACTER | Hash characterHash | Entity | perschar |
| `0x9A7C26AEB0891C98` | _CREATE_PERSISTENT_CHARACTER | Hash hash | Entity | perschar |
| `0xB2A0083F03883A4B` | _DELETE_PERSCHAR | Entity persChar | void | perschar |
| `0x093C2D7884DFB077` | _FORCE_DESPAWN_PERSCHAR | Entity persChar | void | perschar |
| `0x88668B8DF3523C56` | _FORCE_SPAWN_PERSCHAR | Entity persChar | Entity | perschar |
| `0xC2AFEF69CD5E1C47` | _GET_PERSCHAR_INDEX_FROM_PED_INDEX | Ped ped | Entity | perschar |
| `0x39FE8C2E5FF208F9` | _GET_PERSCHAR_MODEL_NAME | Hash persCharHash | Hash | perschar |
| `0x8213FCAC2369AA2B` | _GET_PERSCHAR_OUTFIT | Hash persCharHash | Hash | perschar |
| `0x9351E011CE38F58E` | _GET_PERSCHAR_PED_INDEX | Entity persChar | Ped | perschar |
| `0x59F8BD2814674C73` | _IS_PERSISTENT_CHARACTER_DEAD | Entity persChar | BOOL | perschar |
| `0x6ECCAA0C7FF20C03` | _IS_PERSISTENT_CHARACTER_VALID | Entity persChar | BOOL | perschar |
| `0x6D32BF9374BBD8C5` | _RESET_PERSCHAR_SCHEDULE | Hash persCharHash | void | perschar |
| `0x8023FCE99CE32D28` | _RETASK_PERSISTENT_CHARACTER | Entity persChar | void | perschar |
| `0x687EADEAB6573D32` | _REVIVE_PERSCHAR | Entity persChar | BOOL | perschar |
| `0x12E2F421D207632D` | _SET_PERSCHAR_OUTFIT | Hash persCharHash, Hash outfit | void | perschar |
| `0x513A2986E7829A0C` | _SET_PERSCHAR_SCHEDULE | Hash persCharHash, int schedule | void | perschar |
| `0x0F1DF8CF8EFCEE52` | ACTIVATE_PHYSICS | Entity entity | void | physics |
| `0x091CF70CD19B72E9` | BREAK_ENTITY_GLASS | Entity entity, Vector3 vec1, float p1, Vector3 vec3, float p8, int p9, BOOL p10 | void | physics |
| `0x585CC9ED7DEB5B4A` | GET_CGOFFSET | Entity entity | Vector3 | physics |
| `0x9DF182A4A313E57B` | SET_DISABLE_BREAKING | Object object, BOOL toggle | void | physics |
| `0xDE3E9304FE45C512` | SET_DISABLE_FRAG_DAMAGE | Object object, BOOL toggle | void | physics |
| `0x6D738559B1B46693` | CLEAR_PLAYER_WANTED_LEVEL | Ped player | void | player |
| `0xC6083B9EAAA46238` | CLEAR_PLAYER_WANTED_LEVEL | ent player, i, i | - | player |
| `0x2A060376D68F6D60` | DISABLE_PLAYER_FIRING | Any player, BOOL toggle | void | player |
| `0xC4007492FEC69C85` | GET_DISCOVERABLE_NAME_HASH_AND_TYPE_FOR_ENTITY | Entity entity, Hash* type | Hash | player |
| `0x1D4867B52FB3052E` | GET_MAX_WANTED_LEVEL | - | i | player |
| `0xF4F4E615D069188D` | GET_PLAYERS_LAST_VEHICLE | h | Vehicle | player |
| `0x4B18598A0E9D1ECC` | GET_PLAYER_GROUP | Ped ped | ent | player |
| `0x3CD0DB1EC11E0857` | GET_PLAYER_INTERACTION_TARGET_ENTITY | int i0, Any* outEntity, BOOL p2, BOOL p3 | BOOL | player |
| `0x6637598F5199C222` | GET_PLAYER_TARGET_ENTITY | int i0, Any* entity | BOOL | player |
| `0xF6740262543ACD06` | GET_PLAYER_WANTED_LEVEL | Ped player | i | player |
| `0xC10B2518DEDEC47C` | GIVE_PLAYER_RAGDOLL_CONTROL | Ped player, BOOL toggle | void | player |
| `0x9C3A7C8B37E7C516` | IS_PLAYER_BEING_ARRESTED | Ped player, BOOL atArresting | BOOL | player |
| `0xC7F3EAEFAB7558ED` | IS_PLAYER_BEING_ARRESTED_C7F3 | h | BOOL | player |
| `0x98670C68D163C034` | IS_PLAYER_DEAD | int i0 | BOOL | player |
| `0xB41E31626C906982` | IS_PLAYER_FREE_AIMING | int i0 | BOOL | player |
| `0x978EC2DA73983EE3` | IS_PLAYER_FREE_AIMING_AT_ENTITY | int i0, Entity entity | BOOL | player |
| `0xBD224F14ACBC17C1` | IS_PLAYER_ONLINE | h | BOOL | player |
| `0x93551A734004CA67` | IS_PLAYER_PLAYING | int i0 | BOOL | player |
| `0xF06CA07CB9FA3991` | IS_PLAYER_TARGETTING_ANYTHING | int i0 | BOOL | player |
| `0xE9977585D8076023` | IS_PLAYER_TARGETTING_ENTITY | int i0, Entity entity, BOOL p2 | BOOL | player |
| `0x787C014AF7A11514` | IS_PLAYER_TELEPORT_ACTIVE | h | BOOL | player |
| `0xDBCDB3C91E3F52B3` | IS_PLAYER_WANTED_LEVEL_GREATER | Ped player, int wantedLevel | b | player |
| `0x82569A0F4E9DDC34` | IS_SPECIAL_ABILITY_ACTIVE | Ped player, int p1 | BOOL | player |
| `0xA062B76B21937A68` | IS_SPECIAL_ABILITY_ENABLED | Ped player, int p1 | BOOL | player |
| `0x26A8372BB81C7A4F` | PLAYER_ID | - | i | player |
| `0xF787567009FC7988` | REPORT_CRIME | int wantedLvlThresh | void | player |
| `0x05963394343308C0` | REPORT_POLICE_SPOTTED_PLAYER | Ped player, int i1 | void | player |
| `0x3CE0E8AFED6E86CE` | RESET_PLAYER_ARREST_STATE | Ped player | void | player |
| `0x4D8B7D649E5D1135` | RESET_PLAYER_INPUT_GAIT | int i0 | void | player |
| `0x7174F351F9D2EB0E` | RESET_WANTED_LEVEL_DIFFICULTY | Ped player | - | player |
| `0x76405DE098A97F2F` | RESTORE_PLAYER_STAMINA | Ped ped, float stamina | - | player |
| `0x17B625E9A259AFF0` | SET_AIR_DRAG_MULTIPLIER_FOR_PLAYERS_VEHICLE | int i0, float multiplier | void | player |
| `0x8192C08DE98AD255` | SET_ALL_NEUTRAL_RANDOM_PEDS_FLEE_THIS_FRAME | Ped player | void | player |
| `0xD0E214F52A3E6759` | SET_ALL_RANDOM_PEDS_FLEE_THIS_FRAME | Ped player | void | player |
| `0xE34DDDDEB5DCE9F9` | SET_DISABLE_AMBIENT_MELEE_MOVE | Ped player, BOOL toggle | void | player |
| `0x76DA47ADCB9CF589` | SET_EVERYONE_IGNORE_PLAYER | Ped player, BOOL toggle | - | player |
| `0x11DC91E6D75B42D3` | SET_MAX_WANTED_LEVEL | int maxWantedLevel | - | player |
| `0x514D02F02A033E99` | SET_PLAYER_FORCED_AIM | int i0, BOOL toggle, Ped ped, int p3, BOOL b4, BOOL p4 | void | player |
| `0x14308F2177663DBB` | SET_PLAYER_HEALTH_RECHARGE_MULTIPLIER | int i0, float regenRate | void | player |
| `0x895CEAF912BFC7FF` | SET_PLAYER_MODEL | int i0, Hash modelHash, BOOL p2 | void | player |
| `0x7E33202D1FBB8210` | SET_PLAYER_SIMULATE_AIMING | int i0, BOOL toggle | void | player |
| `0xBFE18CFD29956BE0` | SET_PLAYER_TARGETING_MODE | int targetMode, BOOL b1 | void | player |
| `0x88C97E5E37D82C5F` | SET_PLAYER_WANTED_LEVEL | Ped player, int level | - | player |
| `0x0E31A388B1913533` | SET_PLAYER_WANTED_LEVEL_NOW | ent player, b | - | player |
| `0x3CDC5451252F7504` | SET_POLICE_IGNORE_PLAYER | Ped player, BOOL toggle | - | player |
| `0x6A7ECA88BD1256CE` | SET_WANTED_LEVEL_DIFFICULTY | Ped player, float difficulty | - | player |
| `0xBDD3BCAA05F3F9C3` | SIMULATE_PLAYER_INPUT_GAIT | int i0, float speed, int duration, float heading, BOOL p4, BOOL p5 | void | player |
| `0xA12259A42077DD3A` | START_PLAYER_TELEPORT | int i0, Vector3 coords, float heading, BOOL b3, BOOL b4, BOOL p5, BOOL p6, BOOL p7, BOOL p8 | void | player |
| `0x2A828C7687AE881B` | SUPPRESS_CRIME_THIS_FRAME | Ped player, Hash crimeType, int p2, int p3, int p4 | void | player |
| `0x8D34043E3C6231B9` | UPDATE_PLAYER_TELEPORT | int i0, BOOL b1 | BOOL | player |
| `0x8C63A2329E25363C` | VI_CHARGE_SPECIAL_ABILITY | Ped ped, int abilityType, float amount, BOOL flagA, BOOL flagB | void | player |
| `0xFBAEC2554BC03245` | VI_FILL_PLAYER_SPECIAL_ABILITY_PART | Ped ped, int abilityType, int part | void | player |
| `0x5C6F8422C801AE63` | VI_RESET_PLAYER_SPECIAL_ABILITY | Ped ped, int abilityType | void | player |
| `0xBDA0EE0E3985B6EF` | _DISABLE_PLAYER_INTERACTIVE_FOCUS_PRESET | int i0, int name | void | player |
| `0xDC3E99DC717BEE65` | _GET_CONSTRUCTED_DISCOVERED_CHARACTER_NAME | Hash p0, int model, Hash hash2 | Hash | player |
| `0x84F88E65F88D0782` | _GET_HAS_PLAYER_DISCOVERED_CHARACTER_NAME_SP | int i0, int p1, Hash discoveryHash | BOOL | player |
| `0xDA47D31E9BE29968` | _GET_LOCAL_PLAYER | - | ent | player |
| `0x6BB683FC651CCE47` | _GET_PLAYER_CHARACTER_HASH | int playerIndex | h | player |
| `0x13EB5E998516C3BA` | _GET_PLAYER_FREE_AIM_CLOSEST_ENTITY | int i0, Any* entity | BOOL | player |
| `0x67F550CEA2069617` | _GET_PLAYER_WANTED_INFO | ent ped | i | player |
| `0x708270F8E4E5C4CA` | _GET_WANTED_LEVEL_THRESHOLD | int wantedLevel | i | player |
| `0xF8F71B7DE5AE4019` | _IS_PLAYER_FREE_FOCUSING | int i0 | BOOL | player |
| `0x4FA3C27CD75EC409` | _MODIFY_INFINITE_TRAIL_VISION | Ped player, int i1, BOOL toggle | void | player |
| `0x0F91BE31F8AE2B9E` | _MODIFY_PLAYER_UI_PROMPT | int i0, Hash promptType, int promptMode, BOOL disabled | void | player |
| `0x0658B9CA5C24C812` | _MODIFY_PLAYER_UI_PROMPT_FOR_PED | int i0, Ped ped, Hash promptType, int promptMode, BOOL enabled | void | player |
| `0x6C50D96D6EBF8E00` | _SET_AI_PLAYER_DEFENSE_MODIFIER_AGAINST_AI | int i0, float modifier | void | player |
| `0xC6E004E4798B2EC7` | _SET_DISABLE_PLAYER_WANTED_LEVEL | Ped player, BOOL disable | void | player |
| `0xEA51341D15921F32` | _SET_MAX_WANTED_LEVEL_2 | int maxWantedLevel | void | player |
| `0x8A9EF83DB9739893` | _SET_PLAYER_BYTE_FLAG | ent ped, b | - | player |
| `0x109F8E3B535BA223` | _SET_PLAYER_CAN_PICKUP_HAT | int i0, BOOL enable | void | player |
| `0xD7A5B49889717E51` | _SET_PLAYER_DEAD_EYE_AURA_BY_HASH | Ped player, int i1, Hash auraHash | void | player |
| `0x1AC032FA6C0B6635` | _SET_PLAYER_DEFENSE_TYPE_MODIFIER | int i0, int type, float defenseModifier | void | player |
| `0x3DB4761858FD0535` | _SET_PLAYER_FLAG_18 | ent ped, b | - | player |
| `0xCC94A82A03884C23` | _SET_PLAYER_FLAG_20 | ent ped, b | - | player |
| `0x7B8DBF7F6AEE79ED` | _SET_PLAYER_FLAG_22 | ent ped, b | - | player |
| `0x69669A8B7D0EE1ED` | _SET_PLAYER_FLAG_24 | ent ped, b | - | player |
| `0x3C5C1656AED113D2` | _SET_PLAYER_FLAG_26 | ent ped, b | - | player |
| `0xC1633965659D7DBA` | _SET_PLAYER_FLAG_27 | ent ped, b | - | player |
| `0x3F4D07D3293F5738` | _SET_PLAYER_FLAG_5 | ent ped, b | - | player |
| `0x920468BD6B92B932` | _SET_PLAYER_HAS_DISCOVERED_CHARACTER_NAME_SP | int i0, int p1, Hash discoveryHash, BOOL b3, BOOL b4 | void | player |
| `0x04319582B1596E77` | _SET_PLAYER_LOCAL_ACCURACY_FLOOR_MODIFIER | int i0, float accuracy | void | player |
| `0xB5A5A173743AAAFC` | _SET_PLAYER_MODEL_A | i player, h model | - | player |
| `0xB8BE88D853EF6F30` | _SET_PLAYER_MODEL_B | i player, h model | - | player |
| `0x4C0C8FDC23977D64` | _SET_SHOW_INFO_CARD | int i0, BOOL showingInfoCard | void | player |
| `0x5FA523DCFF45CCC2` | _SET_SPECIAL_ABILITY_TYPE | Ped player, int i1, int type | void | player |
| `0x7242767019B55A14` | _SET_STORY_CHARACTER | i character | - | player |
| `0xD4EA5753445EBFF9` | _SPECIAL_ABILITY_SET_ACTIVATE | Ped player, int i1 | void | player |
| `0x10FE878A519C8447` | _SPECIAL_ABILITY_SET_DISABLED | Ped player, int i1, BOOL disabled | void | player |
| `0x577DA37A39233D5C` | DISABLE_AMBIENT_ROAD_POPULATION | BOOL b0, BOOL unk | void | population |
| `0x1ADD715E436F420B` | ENABLE_AMBIENT_ROAD_POPULATION | h | void | population |
| `0x2F1B8A9B5E1CE8E1` | GET_NUM_MODELS_IN_POPULATION_SET | Hash popSetHash | Hash | population |
| `0xCC48EC61C1505E3A` | GET_PED_MODEL_NAME_IN_POPULATION_SET | Hash popSetHash, int index | Hash | population |
| `0x6B1BD1794A92BE59` | _ADD_AMBIENT_AVOIDANCE_RESTRICTION | Volume volume, Hash includeFlags, int excludeFlags, Hash p3, Hash p4, Hash p5, int p6, BOOL b7 | void | population |
| `0xF4D6BEFD8B3D4C23` | _REMOVE_AMBIENT_AVOIDANCE_RESTRICTION | Volume volume | void | population |
| `0x68EF9B06B8871B09` | _SET_DENSITY_MULTIPLIER_THIS_FRAME_0 | f | - | population |
| `0x99493085D9FE3483` | _SET_DENSITY_MULTIPLIER_THIS_FRAME_2 | f | - | population |
| `0x2FA6155207FE6D2E` | _SET_DENSITY_MULTIPLIER_THIS_FRAME_3 | f | - | population |
| `0x281F2AEA2300C516` | _SET_DENSITY_MULTIPLIER_THIS_FRAME_4 | f | - | population |
| `0xF9FD66AF8509B6C3` | _SET_DENSITY_MULTIPLIER_THIS_FRAME_5 | f | - | population |
| `0x4B7555797DC86C67` | _SET_DENSITY_MULTIPLIER_THIS_FRAME_6 | f | - | population |
| `0xBFE6D77B08B1ECB0` | _SET_PED_SHOULD_IGNORE_AVOIDANCE_VOLUMES | Ped ped, int p1 | void | population |
| `0x65D1A91527F0506E` | _ADD_PROP_SET_FOR_VEHICLE | Vehicle vehicle, Hash propset | void | propset |
| `0xAA26284BA753E8C5` | _DELETE_PROP_SET | Entity propSet, BOOL p1, BOOL p2 | void | propset |
| `0x9F01F96A8C7D8E49` | _GET_ENTITIES_FROM_PROP_SET | Entity propSet, ItemSet itemSet, Hash model, BOOL p3, BOOL p4 | int | propset |
| `0x9FD7FC1A31D53290` | _GET_VEHICLE_PROP_SET | Vehicle vehicle, int i1 | Entity | propset |
| `0xB29582692F6F5410` | _HAS_PROP_SET_LOADED_2 | Hash hash | BOOL | propset |
| `0xA70C535418D0A6E6` | _REQUEST_PROP_SET_2 | Hash hash | BOOL | propset |
| `0xA30F4C78C1697E9D` | DOES_SCRIPT_EXIST | int scriptName | BOOL | script |
| `0x609D7D7B5CB1768B` | DOES_SCRIPT_WITH_NAME_HASH_EXIST | Hash scriptHash | BOOL | script |
| `0xA3D9B69F43D36D80` | GET_HASH_OF_THIS_SCRIPT_NAME | h | Hash | script |
| `0x9410969FAAADA3CB` | GET_ID_OF_THIS_THREAD | h | int | script |
| `0x1CF8044161B109EA` | IS_THREAD_EXIT_REQUESTED | h | BOOL | script |
| `0x817C8283C31C04E9` | SCRIPT_THREAD_ITERATOR_GET_NEXT_THREAD_ID | h | int | script |
| `0x55FC706AA347CEA9` | SET_NO_LOADING_SCREEN | BOOL toggle | void | script |
| `0x9837C9E1AF8DC5EA` | SET_SCRIPT_WITH_NAME_HASH_AS_NO_LONGER_NEEDED | Hash scriptHash | void | script |
| `0xBF15E5AD7812AD51` | TERMINATE_THREAD | int threadId | void | script |
| `0xF77F6F37AB9B41BA` | VI_GET_AREA_COORDS | int area | Vector3 | script |
| `0x2C024B662D58A645` | VI_GET_SCRIPT_AREA_BY_NAME | int nameHash | int | script |
| `0x131BB29DFA1DB33C` | VI_GET_SCRIPT_ARRAY_BY_NAME | Hash nameHash | Any | script |
| `0xA74F3E653F07CF97` | VI_GET_SCRIPT_ARRAY_ELEMENT_BY_NAME | Hash nameHash, int index | int | script |
| `0xD7871DF8F0309F1A` | VI_GET_SCRIPT_ARRAY_LENGTH_BY_NAME | Hash nameHash | int | script |
| `0x35AC71F2B30D834B` | VI_GET_SCRIPT_ENTITY_BY_NAME | Hash nameHash | Entity | script |
| `0x56681708268EE031` | VI_GET_SCRIPT_INDEX_BY_NAME | Hash nameHash | int | script |
| `0x3A50DE2EA1CAA9DD` | VI_GET_SCRIPT_PERSCHAR_BY_NAME | Hash nameHash | Entity | script |
| `0x50B831D1E99F53A5` | VI_GET_SCRIPT_PROP_BY_NAME | Hash nameHash | Entity | script |
| `0xEB4FCC8E8A932C82` | VI_GET_SCRIPT_VEHICLE_BY_NAME | Hash nameHash | Entity | script |
| `0x0EC7D28323E8FF56` | VI_IS_POINT_IN_AREA | int area, Vector3 coords | BOOL | script |
| `0x9C8B8128C3FA0054` | VI_SET_SCRIPT_ENTITY_BY_NAME | Hash nameHash, Entity ped | BOOL | script |
| `0x81A8462CE17BB2C0` | VI_SET_SCRIPT_PROP_BY_NAME | Hash nameHash, Entity prop | BOOL | script |
| `0x926D3FF8C25A2A61` | VI_SET_SCRIPT_VEHICLE_BY_NAME | Hash nameHash, Entity vehicle | BOOL | script |
| `0xCA4D7C2F8DB34762` | _GET_HASH_OF_THREAD | int threadId | Hash | script |
| `0xA8529B93821B9BCE` | _REQUEST_THREAD_EXIT | int threadId | void | script |
| `0xAEF704E212175383` | GET_SHAPE_TEST_RESULT | int shapeTestHandle, BOOL* hit, Vector3* endCoords, Vector3* surfaceNormal, Any* entityHit, BOOL b5 | i | shapetest |
| `0x3BBFE2E701B99E9D` | START_SHAPE_TEST_BOX | Vector3 pos, Vector3 dimensions, Vector3 rot, int rotationOrder, int flags, Entity entityToIgnore, int options | ScrHandle | shapetest |
| `0x7075537FD7A862E4` | START_SHAPE_TEST_CAPSULE | Vector3 vec0, Vector3 vec1, float radius, int flags, Entity entity, int p9 | int | shapetest |
| `0x5CE1AA79C886F927` | START_SHAPE_TEST_LOS_PROBE | Vector3 vec0, Vector3 vec1, int flags, Entity entity, int p8 | i | shapetest |
| `0xC22B06F181160A27` | START_SHAPE_TEST_LOS_PROBE | Vector3 vec0, Vector3 vec1, int flags, Entity entity, int p8 | int | shapetest |
| `0xF608CDCF55A4837C` | START_SHAPE_TEST_SWEPT_SPHERE | Vector3 vec0, Vector3 vec1, float radius, int flags, Entity entity, int p9 | int | shapetest |
| `0x985DA88A988D57C3` | _GET_SHOP_OFFER_DATA | Hash key, int index, Any* outData, int i3, int i4 | b | shop |
| `0xD69755B93B2427DE` | _GET_SHOP_OFFER_DATA_2 | i offerSet, i index, ptr out, i, i, i | b | shop |
| `0x68691478FB253C6D` | CHAL_IS_GOAL_ACTIVE | Hash chalHash, Hash goalHash | BOOL | stats |
| `0x964F8E147088502A` | CHAL_MISSION_IS_GOAL_COMPLETE | Hash missionHash, Hash goalHash | BOOL | stats |
| `0x63953AB228519363` | STAT_GET_FLOAT | Any* statId, Vector3* value | b | stats |
| `0x37FD10C1898043D5` | STAT_GET_INT | Any* statId, int* p1 | b | stats |
| `0x518C0B70EE4A192D` | STAT_ID_GET_BOOL | Any* statId, BOOL* value | BOOL | stats |
| `0x870F945DF6893C47` | STAT_ID_GET_DATE | Any* statId, Any* date, int i2 | BOOL | stats |
| `0xE368BC003B701E68` | STAT_ID_IS_VALID | Any* statId | BOOL | stats |
| `0xCD98285EC4AEF8CA` | STAT_ID_SET_BOOL | BOOL value, BOOL p2 | BOOL | stats |
| `0xA9D50FC8EDC2D109` | STAT_IS_PLAYER_VEHICLE_ABOVE_OCEAN | h | BOOL | stats |
| `0xEF3A1097B7E42095` | STAT_SET_FLOAT | Any* statId, float value | b | stats |
| `0x6A19A1115B220A20` | STAT_SET_INT | Any* statId, int value | b | stats |
| `0x5C29F6C6B5B81C71` | _STAT_ID_INCREMENT_FLOAT | Any* statId, float value | void | stats |
| `0xFB320DA195FE7B16` | _STAT_ID_INCREMENT_INT | Any* statId, int value | void | stats |
| `0xF280EAF2AC80BB34` | DOES_ANIM_DICT_EXIST | int animDict | b | streaming |
| `0x5E5F5D677AF55278` | GET_NUMBER_OF_STREAMING_REQUESTS | h | Hash | streaming |
| `0xFF64BF35D8009017` | HAS_ANIM_DICT_LOADED | int animDict | b | streaming |
| `0xAA54B6477A470FBA` | HAS_ANIM_SET_LOADED | int animSet | BOOL | streaming |
| `0x25E33C4DE0DC2949` | HAS_CLIP_SET_LOADED | int clipSet | BOOL | streaming |
| `0xAF22F749C8DEC91C` | HAS_COLLISION_FOR_MODEL_LOADED | Hash model, Ped ped1 | BOOL | streaming |
| `0x622A2E49ED7C4747` | HAS_MODEL_LOADED | Hash model | b | streaming |
| `0x0F62045B14D3B3B1` | IPL_GROUP_SWAP_IS_ACTIVE | h | BOOL | streaming |
| `0xEF42C48328864646` | IS_IPL_ACTIVE_HASH | Any* ref0 | BOOL | streaming |
| `0x3888A0D530BA20AF` | IS_LOAD_SCENE_ACTIVE | h | BOOL | streaming |
| `0xA3F8F868F6F608E4` | IS_LOAD_SCENE_LOADED | h | BOOL | streaming |
| `0x8E930071290C4928` | IS_MODEL_IN_CDIMAGE | Hash model | BOOL | streaming |
| `0xF848F103C6D37271` | IS_MODEL_VALID | Hash model | b | streaming |
| `0xAD6886E212DF34E0` | IS_PLAYER_SWITCH_IN_PROGRESS | - | BOOL | streaming |
| `0x1C49648FC78528B6` | NEW_LOAD_SCENE_START | Vector3 pos, Vector3 offset, float radius, int p7 | BOOL | streaming |
| `0x40D0E830AEC0755A` | NEW_LOAD_SCENE_START_SPHERE | Vector3 coords, float radius, int p4 | BOOL | streaming |
| `0xAC5CC2B9B89CEBAF` | REMOVE_ANIM_DICT | int animDict | - | streaming |
| `0x8FBDCB9F60CB7219` | REMOVE_ANIM_SET | int animSet | void | streaming |
| `0x1183290F7E805E4E` | REMOVE_CLIP_SET | int clipSet | void | streaming |
| `0x4BFEB469A5C1A308` | REMOVE_IPL | const char* iplName | void | streaming |
| `0x61E37E5D0DF7997D` | REMOVE_NAMED_PTFX_ASSET | Hash fxNameHash | void | streaming |
| `0xAF2E76B07C5728E9` | REQUEST_ADDITIONAL_COLLISION_AT_COORD | Vector3 coords | void | streaming |
| `0xCDE06B4B579D5D52` | REQUEST_ANIM_DICT | int animDict | - | streaming |
| `0x857DFED91089EE4A` | REQUEST_CLIP_SET | int clipSet | void | streaming |
| `0x9D5FCC36F5C8DF0E` | REQUEST_COLLISION_AT_COORD | Vector3 coords | void | streaming |
| `0x8C866061FC2240D2` | REQUEST_COLLISION_FOR_MODEL | Hash model | void | streaming |
| `0x85651925A68983A5` | REQUEST_IPL_HASH | Hash iplHash | void | streaming |
| `0x9DB903CF05D701C5` | REQUEST_MODEL | Hash model, BOOL p1 | - | streaming |
| `0x70B42CF66AA5122A` | SET_FOCUS_ENTITY | Entity entity | void | streaming |
| `0x05CA34B247746FA5` | SET_HD_AREA | Vector3 coords, float radius | void | streaming |
| `0xD742B065B5269106` | SET_MODEL_AS_NO_LONGER_NEEDED | Hash model | - | streaming |
| `0xC13AA2AD9E8B21B2` | SET_PLAYER_SWITCH_OUTRO | Vector3 cameraCoord, Vector3 camRotation, float camFov, float camFarClip, int rotationOrder | void | streaming |
| `0x6123E19EF13A5583` | _HAS_MODEL_LOADED_2 | h | i | streaming |
| `0xD1BF6B5B6BD836B2` | _HAS_SCENARIO_TYPE_LOADED | Hash scenarioType, BOOL p1 | BOOL | streaming |
| `0xF3059961D8B11E46` | _IS_MODEL_AN_OBJECT | Hash model | BOOL | streaming |
| `0x53852E42645E00E9` | _IS_THIS_MODEL_OF_CLASS_0 | h | i | streaming |
| `0x535078529427C5E3` | _IS_THIS_MODEL_OF_CLASS_1 | h | i | streaming |
| `0xEAFCEB0E8164EABF` | _IS_THIS_MODEL_OF_CLASS_2 | h | i | streaming |
| `0x6241EB3F464A92E9` | _IS_THIS_MODEL_OF_CLASS_5 | h | i | streaming |
| `0xDEDA33888CCE42E0` | _IS_THIS_MODEL_OF_CLASS_7_8 | h | i | streaming |
| `0xD7CA5AE9D45F5198` | _IS_THIS_MODEL_OF_CLASS_8 | h | i | streaming |
| `0x35A5067AB1222616` | _REMOVE_SCENARIO_ASSET | Hash scenarioType | BOOL | streaming |
| `0x8D3BF9249A7145EE` | _REQUEST_MODEL_ASYNC | h model, h, i | b | streaming |
| `0xDF53BC95D788C9F5` | _REQUEST_MODEL_BY_KEY | h key | - | streaming |
| `0xFA3EA7E79BDE845D` | _SET_MODEL_AS_NO_LONGER_NEEDED_2 | h | - | streaming |
| `0x0D120D5EBD49A211` | SET_THIS_THREAD_PRIORITY | int priority | void | system |
| `0x5ACCC56D14E3983C` | START_NEW_SCRIPT_WITH_NAME_HASH | Hash scriptHash, Any* ref1, int stackSize, Any any3 | Hash | system |
| `0x7DB69A82C6DC136A` | ADD_FLEE_TARGET_PED | Ped ped, Ped targetPed, float p2 | void | task |
| `0x48E9D1E42AFFD287` | ASSISTED_MOVEMENT_SET_ROUTE_PROPERTIES | int route, int props | void | task |
| `0x09D93418D2E643B2` | CAN_START_ITEM_INTERACTION | Ped ped, Any* ref1 | BOOL | task |
| `0xD462AAF772414BFB` | CLEAR_HELP | i | - | task |
| `0x06DF28F8E8931309` | CLEAR_PED_SECONDARY_TASK | Ped ped | void | task |
| `0x834CDF67555CB075` | CLEAR_PED_TASKS_IMMEDIATELY | Ped ped, BOOL p1, BOOL resetCrouch | void | task |
| `0x63B77273C7BEBDD1` | CLEAR_SEQUENCE_TASK | int* taskSequenceId | void | task |
| `0x619C9F34C618D436` | CLOSE_SEQUENCE_TASK | int taskSequenceId | void | task |
| `0xBE24A75E6B48BA31` | CREATE_SCENARIO_POINT_HASH | Entity entity0, Hash scenarioHash, Vector3 coords, float heading, Any p5, float p6, BOOL p7 | Entity | task |
| `0x658BF9B286B54EC8` | CREATE_SCENARIO_POINT_HASH_ATTACHED_TO_ENTITY | Entity entity0, Entity entity, Hash scenarioHash, Vector3 coords, float heading, Any p6, float p7, BOOL p8 | Entity | task |
| `0x69182E8B867EFC85` | CUFF_PED | Ped ped | void | task |
| `0x69186B2E7BEB8A53` | DOES_SCENARIO_POINT_EXIST | Entity entity0 | BOOL | task |
| `0xAAE34B2F8AF34C8E` | DOES_SCRIPTED_COVER_POINT_EXIST_AT_COORDS | Ped p0, Vehicle p1, BOOL p2, BOOL p3 | BOOL | task |
| `0x068F2E6F0ACC2970` | FIND_SCENARIO_OF_TYPE_HASH | Vector3 vec0, Hash scenarioType, float distance, BOOL p5, BOOL p6 | Entity | task |
| `0x1A12B354ACB51459` | GET_ACTIVE_VEHICLE_MISSION_TYPE | Vehicle vehicle | Hash | task |
| `0xBC363069F33018D4` | GET_IS_CARRIABLE_ENTITY | Entity entity | BOOL | task |
| `0x3855BEAA4F89FCCE` | GET_IS_TASK_ACTIVE | Ped ped, int taskType | BOOL | task |
| `0x5FF9C3A234B17417` | GET_IS_WAYPOINT_RECORDING_LOADED | int name | BOOL | task |
| `0x442FF77C7FBBDA3B` | GET_ITEM_INTERACTION_ITEM_ID | Ped ped, BOOL b1 | Hash | task |
| `0x390A1492955C235D` | GET_ITEM_INTERACTION_STATE | Ped ped | Hash | task |
| `0x238B29D2390A3F43` | GET_NAVMESH_ROUTE_DISTANCE_REMAINING | Ped ped, Vector3* distanceRemaining, BOOL* isPathReady | Hash | task |
| `0xC7D5F0579CD17CE0` | GET_NAVMESH_ROUTE_RESULT | Ped ped | Hash | task |
| `0x357AEC127AE82B59` | GET_PED_DESIRED_MOVE_BLEND_RATIO | Ped ped | float | task |
| `0xAFFE1F6BD8DF5558` | GET_PED_WAYPOINT_PROGRESS | Ped ped | int | task |
| `0x1421E34ACBA13C48` | GET_SCENARIO_POINTS_IN_AREA | Vector3 pos, float radius, Any* scenariosInRadius | int | task |
| `0x03D5C17AA6B5EFD7` | GET_SCRIPTED_COVER_POINT_COORDS | ScrHandle coverpoint | Vector3 | task |
| `0x79CD772A880E4147` | GET_SCRIPT_TASK_STATUS | Ped ped, Hash taskHash, BOOL p2 | int | task |
| `0x01E1CACCFF56FEF3` | GET_SEQUENCE_PROGRESS | Ped ped | int | task |
| `0x03991EA667DB3007` | GET_VEHICLE_WAYPOINT_PROGRESS | Vehicle vehicle | int | task |
| `0x7461A442BE949D53` | GET_VEHICLE_WAYPOINT_TARGET_POINT | Vehicle vehicle | int | task |
| `0x789C1B685A4896FA` | GET_WAYPOINT_DISTANCE_ALONG_ROUTE | int name, int point | float | task |
| `0xFE6656C62B279C93` | IS_MOVE_BLEND_RATIO_RUNNING | float moveBlendRatio | BOOL | task |
| `0x0567EB1DDB5D528B` | IS_MOVE_BLEND_RATIO_SPRINTING | float moveBlendRatio | BOOL | task |
| `0x7D37D33C55ECA06B` | IS_PED_ACTIVE_IN_SCENARIO | Ped ped, BOOL scenario | BOOL | task |
| `0xBA0129776F5F60C5` | IS_PED_BEING_ARRESTED | Ped ped | int | task |
| `0x436EF97A8B1AA64C` | IS_PED_CUFFED | Ped ped | BOOL | task |
| `0xFF376882F3C34D19` | IS_PED_EXITING_SCENARIO | Ped ped, BOOL p1 | BOOL | task |
| `0x0D0FF113D58B1E2A` | IS_PED_GETTING_UP | Ped ped | BOOL | task |
| `0xD91829BF21492ADE` | IS_PED_IN_WRITHE | Ped ped | BOOL | task |
| `0xE890D75D3AD79003` | IS_PED_RUNNING | Ped ped | BOOL | task |
| `0x0742F4121381B7F0` | IS_PED_RUNNING_TASK_ITEM_INTERACTION | Ped ped, BOOL b1 | BOOL | task |
| `0x1070FE7F53D6DAC1` | IS_PED_STILL | Ped ped | BOOL | task |
| `0xD21B81F61BA480DD` | IS_PED_STRAFING | Ped ped | BOOL | task |
| `0xD464F8E521B3E7B4` | IS_PED_WALKING | Ped ped | BOOL | task |
| `0xC23A649B1FC4C0D2` | IS_WAYPOINT_PLAYBACK_GOING_ON_FOR_PED | Ped ped, int waypointRecording | BOOL | task |
| `0x15D679730AECB6BC` | IS_WAYPOINT_PLAYBACK_GOING_ON_FOR_VEHICLE | Entity p0, int p1 | BOOL | task |
| `0xD6F67CB29840312D` | MAKE_OBJECT_NOT_CARRIABLE | Object object | void | task |
| `0xD9461ED4177AB5BC` | OPEN_SEQUENCE_TASK | int* taskSequenceId | void | task |
| `0x37863328D6A1C331` | PED_HAS_USE_SCENARIO_TASK | Ped ped | BOOL | task |
| `0xC276E8EA51D7836D` | REMOVE_COVER_POINT | ScrHandle coverpoint | void | task |
| `0x5E3DA23700E474B5` | REMOVE_WAYPOINT_RECORDING | int name | void | task |
| `0x4D84A86D611049D1` | REQUEST_WAYPOINT_RECORDING | int name | void | task |
| `0x82CE26F7A3647B42` | SET_DRIVE_TASK_CRUISE_SPEED | Ped driver, float cruiseSpeed | void | task |
| `0x827750982531E41C` | SET_DRIVE_TASK_DRIVING_STYLE | Ped ped, Hash drivingStyle | void | task |
| `0x460F48B9BFB5A556` | SET_DRIVE_TASK_MAX_CRUISE_SPEED | Ped ped, float maxCruiseSpeed | void | task |
| `0xD392D44633276DE6` | SET_MOUNTED_WEAPON_TARGET | Ped shootingPed, Ped targetPed, Vehicle targetVehicle, Vector3 coords | void | task |
| `0xF8608BD96BB7A1E7` | SET_NEXT_DESIRED_MOVE_STATE | Vehicle vehicle0, float nextMoveState | void | task |
| `0x8E96ED3AE167D537` | SET_PED_DESIRED_MOVE_BLEND_RATIO | Ped ped, float newMoveBlendRatio | void | task |
| `0x5BE1B518A738F30C` | SET_SEQUENCE_TO_REPEAT | int taskSequenceId, int repeatMode | void | task |
| `0xC9F2CE183399A553` | SET_TASK_VEHICLE_CHASE_BEHAVIOR_FLAG | Ped ped, int flag, BOOL set | void | task |
| `0x5341B1229C649BD0` | SET_TASK_VEHICLE_CHASE_IDEAL_PURSUIT_DISTANCE | Ped ped, float distance | void | task |
| `0x2DC73A2E11F7366D` | STOP_ANIM_PLAYBACK | Entity entity, int priority, BOOL secondary | void | task |
| `0x2BF15FF56800C95E` | STOP_ANIM_TASK | Entity entity, int animDictionary, int animationName, float blendDelta | - | task |
| `0x6780E0C26C46C5C8` | TASK_ACHIEVE_HEADING | Ped ped, float heading, int timeout | - | task |
| `0xD0373A9A68626CC8` | TASK_ANIMAL_ALERTED | Ped ped, Ped p1, int p2 | void | task |
| `0xA301E31ADE02065D` | TASK_ANIMAL_UNALERTED | Ped ped, int p1, int p2, BOOL p3, BOOL p4 | void | task |
| `0xE87A8D4E0C465875` | TASK_ARREST_PED | Ped ped, Ped target | void | task |
| `0xC94D0C0D7C403E07` | TASK_BARK | Ped ped, Ped barkAtTarget, BOOL b2 | void | task |
| `0xED8319C0EA379FEC` | TASK_BOAT_MISSION | Ped pedDriver, Vehicle vehicle, Vehicle targetVehicle, Ped targetPed, Vector3 coords, int mission, float maxSpeed, Hash drivingStyle, float targetReached, int boatFlags | void | task |
| `0x0CA3380A0F4B08A6` | TASK_CARRIABLE | Entity entity, Hash carryConfig, Ped carrier, Hash carriableSlot, int flags | void | task |
| `0xCE2E6E826A593B95` | TASK_CLEAR_DEFENSIVE_AREA | Ped ped | void | task |
| `0x4E646976F07FB0E2` | TASK_CLEAR_LOOK_AT | Ped ped | void | task |
| `0xBCAEED0E7626033D` | TASK_CLIMB | Ped ped, BOOL usePlayerLaunchForce | void | task |
| `0xD7A5C7EB49367806` | TASK_CLIMB_LADDER | Ped ped, float p1, BOOL b2, BOOL p2, float f4, BOOL p3, Vector3 vec6 | void | task |
| `0x30660C9711C55BEB` | TASK_COMBAT_ANIMAL_CHARGE_PED | Ped ped, Ped targetPed, Any p5, BOOL p6 | void | task |
| `0x8499F169069F0C2A` | TASK_COMBAT_ANIMAL_WARN | Ped ped, Ped p1, int p2 | void | task |
| `0x5D642A687E7D4A9E` | TASK_COMBAT_HATED_TARGETS | Ped ped, Vector3 vec1, float f2, int i3, int i4, int i5, int i6, float radius | void | task |
| `0x20A33A96C5D5DF8E` | TASK_CONFRONT | Ped targetPed, int p2 | BOOL | task |
| `0x716F71EAC14E0161` | TASK_COWER | Ped ped, int duration, Ped pedToCowerFrom, int p3 | void | task |
| `0xD88C5E8ED0750F17` | TASK_DRIVE_BY | Ped driverPed, Ped targetPed, Vehicle targetVehicle, Vector3 target, float distanceToShoot, int pedAccuracy, BOOL pushUnderneathDrivingTaskIfDriving, Hash firingPattern | void | task |
| `0x679453DC5EB4A040` | TASK_DUCK | Ped ped, int p1 | void | task |
| `0xF9BD99BB3DCD64FD` | TASK_ENTER_ANIM_SCENE | Ped ped, AnimScene animScene | Any | task |
| `0xE43164F7A0DD6D91` | TASK_EVASIVE_ANIM | Ped ped1, Ped ped2, int p2 | void | task |
| `0x4B46DD8D806C96E5` | TASK_EVERYONE_LEAVE_VEHICLE | Vehicle vehicle, BOOL b1 | void | task |
| `0x40B49B1BA7BD7DB7` | TASK_FLEE_COORD | Ped ped, Vector3 coords, int duration, int p8 | void | task |
| `0x82DA150AC6F1F496` | TASK_FLEE_COORD_VIA | Entity p7, Vector3 vec1, Vector3 vec2, int p10, Any p11 | void | task |
| `0x9202831602BAE8A5` | TASK_FLEE_PED | Ped ped, Ped fleeFromTarget, int p5, int p6 | void | task |
| `0xEF1B30E2A7FD1F06` | TASK_FLEE_PED_VIA | Entity p5, Entity p6, Vector3 vec2, int p8, Any p9 | void | task |
| `0x404713338D66876C` | TASK_FLYING_CIRCLE | Ped ped, float p3, Vector3 vec2, float p5, float p6 | void | task |
| `0xA5C3D6831795AC84` | TASK_FLY_AWAY | Ped ped, Ped fleeFromTarget | void | task |
| `0x6258DFBD29303D2A` | TASK_FLY_TO_COORD | Ped ped, float travelMbr, Vector3 coords, BOOL p5, BOOL p6 | void | task |
| `0xB1BB46ECEA2C5862` | TASK_FOLLOW_NAV_MESH_TO_COORD | Ped ped, float targetHeading | void | task |
| `0xB18F2271E4EB8ABE` | TASK_FOLLOW_PAVEMENT_TO_COORD | Ped ped, Any any1, Any any2, Any any3, Any* args | void | task |
| `0x11DECFABEA00D8D0` | TASK_FOLLOW_POINT_ROUTE | Entity entity0, Ped ped, Any p1, Any p2, Any* ref4, Any p3, Any p4, Any p5 | void | task |
| `0x3E6435ADF303EC14` | TASK_FOLLOW_WAYPOINT_RECORDING_ADVANCED | Ped ped, Any any1, Any any2, Any any3, Any any4, Any* ref5, Any any6, Any any7, Any any8, Any* ref9, Any any10, Any any11, Any p1 | void | task |
| `0x0010E854B0FA91E5` | TASK_FORCE_MOTION_STATE | Ped ped, Hash state, BOOL forceRestart | void | task |
| `0x021421D81C64B00B` | TASK_GOTO_ENTITY_OFFSET | Ped ped, Entity entity, int time, float seekRadius, float seekAngleDeg, float moveBlendRatio, int gotoEntityOffsetFlags | void | task |
| `0xB0E190742894A84B` | TASK_GO_STRAIGHT_TO_COORD | Ped ped, float x, float y, float z, float moveBlendSpeedY, Any* ref5, int timeBeforeTeleport, Any* ref7, float finalHeading, float targetRadius, int p8 | void | task |
| `0x1FBF2ED19E1C9F48` | TASK_GO_STRAIGHT_TO_COORD_RELATIVE_TO_ENTITY | Ped ped, Entity entity, Vector3 coords, float moveBlendRatio, int i4, int time | void | task |
| `0xE14CCE035AAAB87F` | TASK_GO_TO_COORD_AND_AIM_AT_HATED_ENTITIES_NEAR_COORD | Ped pedHandle, Vector3 goToLocation, Vector3 focusLocation, float distanceToStopAt, float noRoadsDistance, int navFlags, int taskFlags, Hash firingPattern | void | task |
| `0x8705C177A43BB734` | TASK_GO_TO_COORD_ANY_MEANS | Ped ped, Vector3 coords, float speed, Entity entity, BOOL p6, Hash walkingStyle, float p8 | void | task |
| `0x3024E436E22BA061` | TASK_GO_TO_COORD_ANY_MEANS_EXTRA_PARAMS | Ped ped, Vector3 coords, float moveBlendRatio, Vehicle vehicle, BOOL useLongRangeVehiclePathing, Hash drivingFlags, float maxRangeToShootTargets, float extraVehToTargetDistToPreferVehicle, float driveStraightLineDistance, int extraFlags, float warpTimerMS | void | task |
| `0xACE584FD471329E0` | TASK_GO_TO_COORD_ANY_MEANS_EXTRA_PARAMS_WITH_CRUISE_SPEED | Ped ped, Vector3 coords, float moveBlendRatio, Vehicle vehicle, BOOL useLongRangeVehiclePathing, Hash drivingFlags, float maxRangeToShootTargets, float extraVehToTargetDistToPreferVehicle, float driveStraightLineDistance, int extraFlags, float cruiseSpeed, float targetArriveDist, const char* str12 | void | task |
| `0xC7A4753FEECEA54C` | TASK_GO_TO_COORD_WHILE_AIMING_AT_COORD | Ped ped, Vector3 coords, Vector3 aimAt, float targetRadius, float slowDistance, int navFlags, int instantBlendToAim, Hash firingPattern, Entity entity8 | void | task |
| `0x48C6231AFB8FE7CD` | TASK_GO_TO_ENTITY_WHILE_AIMING_AT_COORD | Ped ped, Entity entity, Vector3 aim, float targetRadius, float slowDistance, int useNavMesh, int instantBlendToAim, Hash firingPattern | void | task |
| `0x310515848865D005` | TASK_GRAPPLE | int p6 | int | task |
| `0x420677642D5DF811` | TASK_GUARD_ASSIGNED_DEFENSIVE_AREA | Ped ped, Vector3 coords, float heading, float maxPatrolProximity, int timer | void | task |
| `0x8D1C034BB5A75B85` | TASK_GUARD_CURRENT_POSITION | Ped ped, float maxPatrolProximity, float defensiveAreaRadius, BOOL setDefensiveArea | void | task |
| `0x865806EF0D154CE6` | TASK_HANDS_UP | Ped ped, int duration, Ped facingPed, int timeToFacePed, int flags | void | task |
| `0xC72F525F537C4E24` | TASK_HELI_CHASE | Ped pilot, Entity entityToFollow, Vector3 coords | void | task |
| `0x785D414B252FD61E` | TASK_HELI_MISSION | Ped pilot, Vehicle aircraft, Vehicle targetVehicle, Ped targetPed, Vector3 destination, int missionFlag, float maxSpeed, float radius, float targetHeading, int minHeight, float slowDownDistance, int behaviorFlags, Vector3 vec12, Vector3 vec13 | void | task |
| `0xF2D80404A37AEBAB` | TASK_INVESTIGATE | Ped ped, Vector3 vec1, Any p4, int p5 | void | task |
| `0xFB1F984EF51BF79E` | TASK_JUMP | Ped ped, BOOL unused | void | task |
| `0xF5B6A5D706FBD80F` | TASK_KNOCKED_OUT | Ped ped, int i1, BOOL permanently | void | task |
| `0x5B6F41FD2C24319E` | TASK_LEAVE_VEHICLE | Ped ped, Vehicle vehicle, int flags, Ped unkPed, Any any4, int i5 | void | task |
| `0x4C72E4F5B7D3662F` | TASK_MELEE | Any p6 | int | task |
| `0x5B775F9D69A86E56` | TASK_OPEN_VEHICLE_DOOR | Ped ped, Vehicle vehicle, int timeOut, int seat, float speed | void | task |
| `0x68117E542D0E3AC3` | TASK_PARACHUTE | Ped ped, BOOL giveParachuteItem, BOOL instant | void | task |
| `0x4F356FBD18C5D992` | TASK_PAUSE | Ped ped, int ms | void | task |
| `0x26F275C4A545C679` | TASK_PERFORM_SEQUENCE | Ped ped, int taskSequenceId | void | task |
| `0x8CFDCB0F76DDE4E9` | TASK_PERFORM_SEQUENCE_FROM_PROGRESS | Ped ped, int taskIndex, int progress1, int progress2 | void | task |
| `0x42763C27BC6E8FF3` | TASK_PERSISTENT_CHARACTER | Ped ped | void | task |
| `0xAB17C477DC8FC32E` | TASK_PLANE_MISSION | Ped pilot, Vehicle aircraft, Vehicle targetVehicle, Ped targetPed, Vector3 destination, int missionFlag, float targetHeading, float maxZ, float minZ, int precise, Vector3 vec10, Vector3 vec11 | void | task |
| `0xBF6EE7295731A94A` | TASK_PLANE_TAXI | Ped pilot, Vehicle aircraft, Vector3 vec2, Vector3 coords, float targetReached | void | task |
| `0x77F8B2C300962D33` | TASK_PLANT_BOMB | Ped ped, Vector3 coords, int i2 | void | task |
| `0xB818030E885E113A` | TASK_PLAY_ANIM | Entity entity, Any* args | - | task |
| `0xA3F46D34A1C2DB17` | TASK_POLICE | Ped ped, BOOL p1 | BOOL | task |
| `0x941E0131BE8DC6C1` | TASK_PUT_PED_DIRECTLY_INTO_COVER | Ped ped, Vector3 coords, int timeout, BOOL p5, float p6, BOOL p7, BOOL p8, ScrHandle coverpoint, BOOL p10, BOOL p11, BOOL p12 | void | task |
| `0x776285A45FA0C0DF` | TASK_PUT_PED_DIRECTLY_INTO_GRAPPLE | int p6 | void | task |
| `0x789001C6E3932EB5` | TASK_PUT_PED_DIRECTLY_INTO_MELEE | int aiCombatFlags | void | task |
| `0xED06E9B6F696C4FC` | TASK_RAPPEL_FROM_HELI | Ped ped, float minHeightAboveGround | void | task |
| `0x6DF1E48F3B3CD3CE` | TASK_REACT | Ped ped, Entity reactingTo, Vector3 coords, Hash reactionNameHash, float p6, float p7, int p8 | void | task |
| `0xA94632D29D2D6E90` | TASK_RELOAD_WEAPON | Ped ped, BOOL drawWeapon | void | task |
| `0x9773DF5B7280D59C` | TASK_SEEK_CLEAR_LOS_TO_ENTITY | Ped ped, Entity entity, float p2, float p3, float p4 | void | task |
| `0x677CE2966F2DEA9E` | TASK_SET_BLOCKING_OF_NON_TEMPORARY_EVENTS | Ped ped, BOOL toggle | void | task |
| `0x74AD565B6CC3F9AE` | TASK_SET_SPHERE_DEFENSIVE_AREA | Ped ped, Vector3 coords, float radius | void | task |
| `0x27C7F9A4BADBE634` | TASK_SHOCKING_EVENT_REACT | Ped ped, int p1, BOOL p2 | void | task |
| `0xD675188DF7556A17` | TASK_SHOOT_WITH_WEAPON | Ped ped, Any* args | void | task |
| `0x4259BC148557FDF6` | TASK_SHUFFLE_TO_NEXT_VEHICLE_SEAT | Ped ped, Vehicle vehicle, int useAlternateShuffle | void | task |
| `0x1AC94F5F9FE8C930` | TASK_SKY_DIVE | Ped ped, BOOL instant | void | task |
| `0x126CE6A66E641EC1` | TASK_STAND_STILL | Ped ped, int time | void | task |
| `0xCB50C32EB2E09E03` | TASK_START_SCENARIO_AT_POSITION | Ped ped, Hash scenarioHash, Vector3 coords, float heading, int duration, BOOL sittingScenario, BOOL teleport, int p9, float p10, BOOL p11 | void | task |
| `0xEDD6EAB0ADB4ABC9` | TASK_START_SCENARIO_IN_PLACE | Ped ped, Hash scenarioHash, int duration, BOOL playEnterAnim, Hash conditionalHash, float heading, BOOL p6 | - | task |
| `0x58D8DD25D3D753CF` | TASK_SWAP_FISHING_BAIT | Ped ped, int bait, Any* ref2 | void | task |
| `0xF53C7A8EE2256CF5` | TASK_TURN_PED_TO_FACE_COORD | Ped ped, Vector3 coords, int duration | void | task |
| `0xEEACAC53A52DC2BF` | TASK_TURN_PED_TO_FACE_ENTITY | Ped ped, Entity targetEntity, int duration, float p3, float p4, float p5 | void | task |
| `0x2422C90D7BE86BE6` | TASK_TURN_TO_FACE_CLOSEST_PED | Ped ped, float p1, float p2, int p3 | void | task |
| `0x818FD74C6025E4C2` | TASK_USE_NEAREST_SCENARIO_CHAIN_TO_COORD | Entity entity0, Ped ped, float distance, int p5, BOOL p6, BOOL p7, BOOL p8 | void | task |
| `0x9991D4F1CDD40215` | TASK_USE_NEAREST_SCENARIO_TO_COORD | Ped ped, Vector3 coords, float distance, int duration, BOOL p6, BOOL p7, BOOL p8, BOOL p9 | void | task |
| `0xC094893CA71D1F0D` | TASK_USE_NEAREST_SCENARIO_TO_COORD_WARP | Ped ped, Vector3 coords, float distance, int duration, BOOL p6, BOOL p7, BOOL p8, BOOL p9 | void | task |
| `0xB4957DE3332519CD` | TASK_USE_SCENARIO_POINT | Ped ped, Entity entity1, int conditionalAnim, int p3, BOOL p4, BOOL p5, Hash p6, BOOL p7, float p8, BOOL b9, BOOL p9 | void | task |
| `0x07BB43F0BB83E161` | TASK_VEHICLE_AIM_AT_COORD | Ped ped, Vector3 coords | void | task |
| `0xD4F74F681BE77AA6` | TASK_VEHICLE_AIM_AT_PED | Ped ped, Ped target | void | task |
| `0xFC9C4CACC3F7571C` | TASK_VEHICLE_CHASE | Ped driver, Entity targetEnt, int i2 | void | task |
| `0x69A0F5D6F7600D04` | TASK_VEHICLE_DRIVE_STRAIGHT_TO_POINT | Ped driver, Vehicle vehicle, Vector3 coords, float p5, float p6, Hash flag, BOOL b6 | void | task |
| `0x9A6288581D5D55D0` | TASK_VEHICLE_DRIVE_TO_COORD | Ped ped, Vehicle vehicle, Vector3 coords, float speed, int drivingStyle, Hash vehicleModel, int drivingMode, float stopRange, float straightLineDist | void | task |
| `0xEBCABA7C80DBE5F2` | TASK_VEHICLE_DRIVE_TO_DESTINATION | Ped driver, Vehicle vehicle, Vector3 coords, float speed, Hash drivingFlags, int p7, float stoppingRange1, float stoppingRange2, BOOL b8, BOOL p10 | void | task |
| `0x62CC82FFB7FEBD6A` | TASK_VEHICLE_DRIVE_WANDER | Ped ped, Vehicle vehicle, float speed, Hash drivingStyle, BOOL b4 | void | task |
| `0xA0CFDBFFF0591B48` | TASK_VEHICLE_ESCORT | Ped ped, Vehicle vehicle, Vehicle targetVehicle, int drivingStyle, float minDistance, Hash minHeightAboveTerrain, float noRoadsDistance | void | task |
| `0xF9D91C4903ABA560` | TASK_VEHICLE_FOLLOW | Ped driver, Vehicle vehicle, Entity targetEntity, float speed, Hash drivingStyle, int minDistance, BOOL b6 | void | task |
| `0x10C943219A6BD81F` | TASK_VEHICLE_MISSION | Ped driver, Vehicle vehicle, Vehicle vehicleTarget, int missionType, float cruiseSpeed, Hash drivingStyle, float targetReached, float straightLineDistance, BOOL DriveAgainstTraffic | void | task |
| `0x88CE073C0F50DF55` | TASK_VEHICLE_MISSION_COORS_TARGET | Ped ped, Vehicle vehicle, Vector3 coords, int mission, float cruiseSpeed, Hash drivingStyle, float targetReached, float straightLineDistance, BOOL DriveAgainstTraffic | void | task |
| `0x0EA29A856BABAD72` | TASK_VEHICLE_MISSION_PED_TARGET | Ped ped, Vehicle vehicle, Ped pedTarget, int missionType, float maxSpeed, Hash drivingStyle, float minDistance, float straightLineDistance, BOOL DriveAgainstTraffic | void | task |
| `0x9715C8B1F0C1CB16` | TASK_VEHICLE_PARK | Ped ped, Vehicle vehicle, Vector3 coords, float heading, int mode, float radius, BOOL keepEngineOn | void | task |
| `0x2C636492AE6F8691` | TASK_VEHICLE_SHOOT_AT_COORD | Ped ped, Vector3 coords, float fireTolerance | void | task |
| `0x778DEB27EF54EF84` | TASK_VEHICLE_SHOOT_AT_PED | Ped ped, Ped target, float fireTolerance | void | task |
| `0x4CC61ED63BD62311` | TASK_VEHICLE_TEMP_ACTION | Ped driver, Vehicle vehicle, int action, int time | void | task |
| `0xE197A706FB530538` | TASK_WALK_AWAY | Ped ped, Entity entity | void | task |
| `0xF78CE8CD753892EB` | TASK_WANDER_AND_CONVERSE_WITH_PED | Ped ped, Ped p1, BOOL p2, BOOL p3 | void | task |
| `0x5C5F0CEA1FABCB93` | TASK_WANDER_IN_AREA | Ped ped, Vector3 coords, float radius, float p5, float p6, BOOL p7 | void | task |
| `0x884D7BDB6025E978` | TASK_WANDER_IN_VOLUME | Ped ped, Volume volume, float p2, float p3, BOOL p4 | void | task |
| `0xD8B095E444631F88` | TASK_WANDER_STANDARD | Ped ped, float heading, int flags | void | task |
| `0x74380FC4AD815C24` | TASK_WANDER_SWIM | Ped ped, float p1 | void | task |
| `0x707803B098BF90D3` | UNCUFF_PED | Ped ped | void | task |
| `0x876C37CB56703502` | UPDATE_TASK_HANDS_UP_DURATION | Ped ped, int duration | void | task |
| `0x2018D503E01EC7B9` | UPDATE_TASK_SWEEP_AIM_POSITION | Ped ped, Vector3 coords | void | task |
| `0x94EF6A4AA5CAC471` | USE_WAYPOINT_RECORDING_AS_ASSISTED_MOVEMENT_ROUTE | int waypointRecording, BOOL p1, float p2, float p3, BOOL b4, BOOL b5, BOOL p4 | void | task |
| `0xE74F4F76B292CF54` | VEHICLE_WAYPOINT_PLAYBACK_GET_IS_PAUSED | Vehicle vehicle | BOOL | task |
| `0x1F5BCE28EDE0FA6C` | VEHICLE_WAYPOINT_PLAYBACK_OVERRIDE_SPEED | Vehicle vehicle, float speed | void | task |
| `0x8C99943A75B1953C` | VEHICLE_WAYPOINT_PLAYBACK_PAUSE | Vehicle vehicle | void | task |
| `0x87C62B6D23FB0355` | VEHICLE_WAYPOINT_PLAYBACK_RESUME | Vehicle vehicle | void | task |
| `0x2D7B769CA314DA58` | VEHICLE_WAYPOINT_PLAYBACK_USE_DEFAULT_SPEED | Vehicle vehicle | void | task |
| `0xF2C2773992B8F9D5` | WAYPOINT_PLAYBACK_GET_IS_AIMING | Ped ped | BOOL | task |
| `0x2BC0FE348FEC8A58` | WAYPOINT_PLAYBACK_GET_IS_PAUSED | Ped ped | BOOL | task |
| `0x0587717A8282D4B8` | WAYPOINT_PLAYBACK_OVERRIDE_SPEED | Ped ped, float speed, BOOL p2, float p3, BOOL p4 | void | task |
| `0x55F9012AF0CBDAB9` | WAYPOINT_PLAYBACK_PAUSE | Ped ped, BOOL p1, BOOL p2, BOOL p3 | void | task |
| `0xB3AB82D2DBB08F37` | WAYPOINT_PLAYBACK_RESUME | Ped ped, BOOL p1, int p2, int p3 | void | task |
| `0x83C662D6DF1CCF6C` | WAYPOINT_PLAYBACK_START_AIMING_AT_PED | Ped ped, Ped target, BOOL p2, float f3 | void | task |
| `0x3362498EFA85DA30` | WAYPOINT_PLAYBACK_START_SHOOTING_AT_COORD | Ped ped, Vector3 coords, BOOL p4, Hash firingPattern, float f4 | void | task |
| `0xE3EE692DB50BA708` | WAYPOINT_PLAYBACK_START_SHOOTING_AT_ENTITY | Ped p0, Entity p1, BOOL p2, Hash p3, float p4 | void | task |
| `0xF07C6F2318F45846` | WAYPOINT_PLAYBACK_START_SHOOTING_AT_PED | Ped ped, Ped ped2, BOOL p2, Hash hash3, float f4 | void | task |
| `0x14471D15B8105FBF` | WAYPOINT_PLAYBACK_STOP_AIMING_OR_SHOOTING | Ped ped | void | task |
| `0x4ED2F7FF9A6627CB` | WAYPOINT_PLAYBACK_USE_DEFAULT_SPEED | Ped ped | void | task |
| `0xF7E0789049D65D67` | WAYPOINT_RECORDING_GET_CLOSEST_WAYPOINT | int name, Vector3 coords, int* point, int i3, int i4 | BOOL | task |
| `0xA36F4C9ED04768BF` | WAYPOINT_RECORDING_GET_COORD | int name, int point, Vector3* coord | BOOL | task |
| `0xFE5F8DCBACBCACD3` | WAYPOINT_RECORDING_GET_NUM_POINTS | int name, int* points | BOOL | task |
| `0x43CC5356FFA9DD51` | WAYPOINT_RECORDING_GET_SPEED_AT_POINT | int name, int point | float | task |
| `0x312C8DA5170E5A4B` | _ADD_FLEE_TARGET_COORDS | Ped ped, Vector3 coords, float p4 | void | task |
| `0x7283AAD6EBE439B3` | _CLEAR_VEHICLE_TASKS | Vehicle vehicle | void | task |
| `0xF5A0B2E8145DF7E1` | _CLEAR_VEHICLE_TASKS_SECONDARY | Vehicle vehicle | void | task |
| `0xB0A5FD7C7E6B7201` | _DELETE_SCENARIO_POINT | Any* ref0 | void | task |
| `0xC965D763891674AD` | _DOES_SCENARIO_GROUP_EXIST_HASH | Hash scenarioGroup | BOOL | task |
| `0x705AD601A6AD205C` | _GET_HOLD_TO_REEL_SETTING_ENABLED | h | int | task |
| `0x58EB2497FA5FEFF1` | _GET_ITEM_INTERACTION_ENTITY_FROM_PED | Ped ped, Hash item | Entity | task |
| `0xAC964F1DA459A66A` | _GET_PED_USING_SCENARIO_POINT | Any any0, int scenario | Ped | task |
| `0xDE9F8FD657BAD22C` | _GET_SCENARIO_POINT_COORDS | Entity entity0, BOOL p1 | Vector3 | task |
| `0x1682C3978B98E9A1` | _GET_SCENARIO_POINT_ENTITY | Entity entity0 | Entity | task |
| `0xB4557A3C46C158E7` | _GET_SCENARIO_POINT_HEADING | Entity entity0, BOOL p1 | float | task |
| `0x90ADCA6520866CCA` | _GET_SCENARIO_POINT_PED_IS_USING | Ped ped, BOOL p1 | Entity | task |
| `0x5197855056DBAF4A` | _GET_SCENARIO_POINT_TYPE | Any any0, int scenario | Hash | task |
| `0xAA78625DD2FA8E44` | _GET_SCENARIO_POINT_TYPE_PED_IS_USING | Ped ped | int | task |
| `0xDA0746BD58EF23A2` | _GET_SCRIPT_TASK_ACTION_TIME | Ped ped, Hash task | float | task |
| `0xE26C9985A159AA0F` | _GET_TASK_COMBAT_READY_TO_SHOOT | Ped ped | BOOL | task |
| `0x7B5833A6470AD5C0` | _HAS_REQUESTED_CARRIABLE_CONFIG_LOADED | Hash carriableConfig, Entity entity1 | BOOL | task |
| `0x2AD242DA563387A9` | _IS_PED_ARRESTING_ANY_PED | Ped ped | BOOL | task |
| `0x1C090F3BAF70AFAC` | _IS_PED_LOOKING_AT_COORD | Ped ped, Vector3 coords, float radius | BOOL | task |
| `0xA9FF9AF6F33C92BE` | _IS_SCENARIO_POINT_ACTIVE | Entity entity0 | BOOL | task |
| `0xD047F9AF7A963C72` | _IS_SCENARIO_POINT_FLAG_SET | Any any0, int scenario, int flag | BOOL | task |
| `0x7648196AFD1444C6` | _PED_IS_IN_SCENARIO_BASE | Ped ped | BOOL | task |
| `0xB91E61D3008BA4FC` | _REQUEST_CARRIABLE_CONFIG | Hash carriableConfig, Entity entity1 | void | task |
| `0x9C1989D664F3805F` | _SET_FISHING_BAIT | Ped ped, int withoutBuoy, BOOL instantly | BOOL | task |
| `0xCAC66A344CAC8F2A` | _SET_ITEM_INTERACTION_STATE | Ped ped, Hash itemInteractionState, float p2 | void | task |
| `0x9154773266DA1224` | _SET_SCENARIO_GROUP_ENABLED_HASH | Hash scenarioGroup, BOOL toggle | void | task |
| `0xFB06C111111B7D6C` | _SET_SCENARIO_POINT_ACTIVE | Entity entity0, BOOL active | void | task |
| `0x3DEEA2CBA50E6493` | _SET_SCENARIO_POINT_FLAG | Entity entity0, int flag, BOOL value | void | task |
| `0x7C8340831AC2E852` | _TASK_BOARD_VEHICLE | Ped ped, Vehicle vehicle, int p2, int p3, float f4, int boardingFlags | void | task |
| `0x4A5BE6D558397AB4` | _TASK_DISEMBARK_VEHICLE | Entity p0, Vehicle vehicle, int p2, int p3, float p4, int p5 | void | task |
| `0xCE08AD99DBE913D0` | _TASK_FORCE_FIRE_AT_ENTITY_WHILE_AIMING | Ped ped, Entity targetEntity, int durationMs, int p3, BOOL p4 | void | task |
| `0x89453293E0364CC6` | _TASK_GUARD_DEFENSIVE_AREA | Ped ped, Volume volume, Entity entity2, float heading, float patrolProximity, int duration | void | task |
| `0xE88E5D776CC533E5` | _TASK_INTIMIDATED_2 | Ped victim, Ped attacker, int p2, BOOL p3, BOOL p4, BOOL everyFrame, BOOL p6, BOOL p7 | BOOL | task |
| `0xEC828DAB6EF7CEFC` | _TASK_JUMP_2 | Ped ped, Vector3 coords, Entity entity | void | task |
| `0x1E908484004ADF5C` | _TASK_KNOCKED_OUT_SET_DURATION | Ped ped, int i1 | void | task |
| `0x3CE6C12574E0209C` | _TASK_KNOCKED_OUT_SET_TUNING | Ped ped, float tuning | void | task |
| `0x6291CF62B03F5079` | _TASK_PERFORM_SEQUENCE_2 | Entity p0, int p1, float p2, float p3 | void | task |
| `0x460656842075A7AA` | _TASK_PUT_PED_DIRECTLY_INTO_COVER_FROM_COORDS | Entity entity0, Entity entity1, Ped ped, Vector3 coords, Vector3 from, int timeout, BOOL p10, Any p11, BOOL p12, BOOL p13, int p14, BOOL p15, BOOL p16, BOOL p17 | void | task |
| `0x73B08EDD443F0130` | _TASK_RESET_AFTER_REVIVE | ent ped, i, i, i, i | - | task |
| `0xD3102DEA56E81C60` | _TASK_START_SCENARIO_IN_PLACE_2 | Ped ped, Entity p1, const char* p2, int p3, BOOL p4, float p5, BOOL p6 | void | task |
| `0x143AE814E2EDA7EB` | _TASK_VEHICLE_ADD_NEXT_DESTINATION | Vehicle vehicle, Vector3 coords | void | task |
| `0x04EFA25D0FEF70FE` | _TASK_VEHICLE_DRIVE_TO_COORD_2 | Ped ped, Vector3 vec1, float p4, int p5, int p6, float p7, float p8 | void | task |
| `0x2C331D45C6EF8C46` | _TASK_VEHICLE_DRIVE_TO_DESTINATION_2 | Vehicle vehicle, Vector3 coords, float speed, Hash p5, int p6, float p7, float p8 | void | task |
| `0xE17418369ADB5767` | _TASK_VEHICLE_DRIVE_TO_POINT_2 | Vehicle vehicle, Vector3 coords, float p4, float p5, Hash p6 | void | task |
| `0x883D2D2F45FE9C4D` | DOES_STREAMED_TXD_EXIST | Hash txdHash | BOOL | txd |
| `0xEAF6001B418DA6E2` | HAS_STREAMED_TXD_LOADED | Hash txdHash | BOOL | txd |
| `0x4B9BA7B224E42F80` | REQUEST_STREAMED_TXD | Hash txdHash, BOOL p1 | void | txd |
| `0x089D534D7DCD0C82` | SET_STREAMED_TXD_AS_NO_LONGER_NEEDED | Hash txdHash | void | txd |
| `0xDCF3A5ED52848F08` | _CLOSE_ALL_UIAPPS | h | BOOL | uiapps |
| `0x9C0D08DD9812A586` | EVENTS_UI_IS_PENDING | Hash hash | BOOL | uievents |
| `0x0D8086C86FDC8EFC` | EVENTS_UI_PEEK_MESSAGE | Hash hash, Any* eventData | BOOL | uievents |
| `0x0B7137C67175DC96` | EVENTS_UI_POP_MESSAGE | Hash hash | void | uievents |
| `0x2138E9FF1666FAAD` | _UILOG_PRINT_CACHED_OBJECTIVE | int i0 | void | uilog |
| `0x49FBF18A3B499F38` | UNLOCK_IS_UNLOCKED | Hash unlockHash, int i1 | BOOL | unlock |
| `0x8A50F6947A775EB4` | UNLOCK_IS_VISIBLE | Hash unlockHash, int i1 | BOOL | unlock |
| `0xF99FAF219940E681` | _UNLOCK_IS_LOOTABLE | int i0, Hash unlockHash | BOOL | unlock |
| `0x855B62159BBE9945` | _UNLOCK_IS_NEW | int i0, Hash unlockHash | BOOL | unlock |
| `0xA5E49BD65F5BDBAF` | ARE_ANY_VEHICLE_SEATS_FREE | Vehicle vehicle, BOOL b1 | BOOL | vehicle |
| `0x5D6E3ED8190FB1A0` | ARE_PLANE_CONTROL_PANELS_INTACT | Vehicle vehicle, BOOL p1 | BOOL | vehicle |
| `0x4563A26F481C4259` | ARE_WINGS_OF_PLANE_INTACT | Vehicle plane | BOOL | vehicle |
| `0x3834F382E4AF4596` | ATTACH_CONTAINER_TO_HANDLER_FRAME_WHEN_LINED_UP | Vehicle vehicle, Entity entity | void | vehicle |
| `0x7423906E9A963923` | ATTACH_VEHICLE_TO_TRAILER | Vehicle vehicle, Vehicle trailer, float radius | void | vehicle |
| `0x61CD95DFD9F4170F` | BRING_VEHICLE_TO_HALT | Vehicle vehicle, float distance, int duration, BOOL b3, BOOL p3 | void | vehicle |
| `0xE964952958DEF7B3` | CREATE_VEHICLE | Any any0, Any any1, Any any2, Any any3, Any* ref4, Any any5, Any any6, Any any7, Any* ref8, Any any9, Any any10, Any any11, Any any12, int i13 | i | vehicle |
| `0xF8174A8FF2C9CF04` | DELETE_MISSION_TRAIN | Any* train | void | vehicle |
| `0x73B58F071DF56F62` | DELETE_VEHICLE | Any* vehicle | void | vehicle |
| `0x13A896288A231261` | EXPLODE_VEHICLE | Vehicle vehicle, BOOL isAudible, BOOL isInvisible, Entity entity3 | void | vehicle |
| `0xC9BAE7E4AD0BA2FC` | GET_CLOSEST_VEHICLE | Vector3 coords, float radius, Hash modelHash, int flags | Vehicle | vehicle |
| `0x18E48FD30685E9FA` | GET_DISPLAY_NAME_FROM_VEHICLE_MODEL | h model | h | vehicle |
| `0x9C8175D8D69C4A3E` | GET_DRIVER_OF_VEHICLE | Vehicle vehicle | Ped | vehicle |
| `0x6F01E9E1DD20E629` | GET_ENTITY_ATTACHED_TO_CARGOBOB | Vehicle p0 | Entity | vehicle |
| `0xC0A55E5736330E13` | GET_ENTITY_ATTACHED_TO_TOW_TRUCK | Vehicle towTruck | Entity | vehicle |
| `0xD33613CFE552CF8A` | GET_IS_VEHICLE_ENGINE_RUNNING | ent veh | b | vehicle |
| `0xE0A329F24C24000F` | GET_LANDING_GEAR_STATE | Vehicle vehicle | int | vehicle |
| `0xED2A9000E44053EB` | GET_NUMBER_OF_VEHICLE_COLOURS | Vehicle vehicle | int | vehicle |
| `0x187C68171888220C` | GET_NUMBER_OF_VEHICLE_DOORS | Vehicle vehicle | int | vehicle |
| `0x011502588BA7C4E6` | GET_PED_IN_VEHICLE_SEAT | Vehicle vehicle, int seatIndex | ent | vehicle |
| `0x8F49AC9944BF22DD` | GET_PED_IN_VEHICLE_SEAT | Vehicle vehicle, int seatIndex | Ped | vehicle |
| `0x4696A1E656B0C1F5` | GET_PLAYERS_LAST_VEHICLE | - | ent | vehicle |
| `0xB3246CD32F04F6C5` | GET_TRAIN_CARRIAGE | Vehicle train, int trailerNumber | Vehicle | vehicle |
| `0xD4D958DC886674C1` | GET_VEHICLE_ACCELERATION | Vehicle vehicle, int i1 | float | vehicle |
| `0xA6C187F86AE53D5F` | GET_VEHICLE_ATTACHED_TO_CARGOBOB | Vehicle cargobob | Vehicle | vehicle |
| `0x81CC3E91BDEEC47A` | GET_VEHICLE_BODY_HEALTH | Vehicle vehicle | float | vehicle |
| `0x9CD285459F2C40F9` | GET_VEHICLE_COLOURS | Vehicle vehicle, int* colorPrimary, int* colorSecondary | void | vehicle |
| `0x64F3F1110638A77E` | GET_VEHICLE_DIRT_LEVEL | ent veh | f | vehicle |
| `0xBE533EC3A71E2B6E` | GET_VEHICLE_DOORS_LOCKED_FOR_PLAYER | Vehicle vehicle, Ped player | BOOL | vehicle |
| `0xB0DB962C379802EB` | GET_VEHICLE_DOOR_LOCK_STATUS | Vehicle vehicle | int | vehicle |
| `0xBC4DDF7E6F240053` | GET_VEHICLE_ENGINE_HEALTH | Vehicle vehicle | f | vehicle |
| `0x6EAD60F401AD0CBB` | GET_VEHICLE_ESTIMATED_MAX_SPEED | Vehicle vehicle | float | vehicle |
| `0xE972168150B97EF6` | GET_VEHICLE_INDIVIDUAL_DOOR_LOCK_STATUS | Vehicle vehicle, int doorId | int | vehicle |
| `0x34EC359184E16AE4` | GET_VEHICLE_IS_DUMMY | Any p0 | BOOL | vehicle |
| `0xB9DE77E58B70307F` | GET_VEHICLE_LAYOUT_HASH | Vehicle vehicle | Hash | vehicle |
| `0xEA19D1F9563AA0E3` | GET_VEHICLE_MAX_NUMBER_OF_PASSENGERS | Vehicle vehicle | i | vehicle |
| `0x00C5E83C65A878C9` | GET_VEHICLE_MODEL_NUMBER_OF_SEATS | Hash modelHash | int | vehicle |
| `0x8832864DA60C0E9A` | GET_VEHICLE_NUMBER_OF_PASSENGERS | Vehicle vehicle | int | vehicle |
| `0x0C94A506AA60A6C2` | GET_VEHICLE_NUM_OF_BROKEN_OFF_PARTS | Vehicle vehicle | int | vehicle |
| `0xE5D157829F6B52FE` | GET_VEHICLE_PED_IS_IN | Ped ped, BOOL b1 | ent | vehicle |
| `0x1BAF6545A8D34CFD` | GET_VEHICLE_PED_IS_USING | Ped ped | ent | vehicle |
| `0x92AF6741E1A564CA` | GET_VEHICLE_PETROL_TANK_HEALTH | Vehicle vehicle | float | vehicle |
| `0x326D86CE4371B078` | GET_VEHICLE_PLATE_TYPE | Vehicle vehicle | Hash | vehicle |
| `0x613CF8BE307985DC` | GET_VEHICLE_TRAILER_VEHICLE | Vehicle vehicle, Any* trailer | BOOL | vehicle |
| `0x04A118052839F2CC` | GET_VEHICLE_TYRES_CAN_BURST | Vehicle vehicle | BOOL | vehicle |
| `0xA1E703CED8FE2FE2` | HAS_INSTANT_FILL_VEHICLE_POPULATION_FINISHED | h | BOOL | vehicle |
| `0xB436EC3746CA0CEA` | HAS_VEHICLE_ASSET_LOADED | int vehicleAsset | BOOL | vehicle |
| `0xCFD94ED0E00FF24B` | INSTANTLY_FILL_VEHICLE_POPULATION | h | void | vehicle |
| `0x1248DF544D54C642` | IS_ENTITY_ATTACHED_TO_HANDLER_FRAME | Vehicle vehicle, Entity entity | BOOL | vehicle |
| `0xA03313B33C26950B` | IS_ENTITY_A_VEHICLE | Entity entity | b | vehicle |
| `0x0B5C14A87F22334D` | IS_ENTRY_POINT_FOR_SEAT_CLEAR | Ped ped, Vehicle vehicle, int seatIndex, BOOL side, BOOL onEnter | BOOL | vehicle |
| `0x573F05454566636A` | IS_HELI_PART_BROKEN | Vehicle vehicle, BOOL p1, BOOL p2, BOOL p3 | BOOL | vehicle |
| `0xD21824F5CAB09D98` | IS_MODEL_A_VEHICLE | Hash model | b | vehicle |
| `0x24A8C3D71998EF09` | IS_PED_IN_ANY_VEHICLE | ent ped, i type | b | vehicle |
| `0xA48BC4EA86630383` | IS_THIS_MODEL_A_BOAT | Hash model | BOOL | vehicle |
| `0x3E120E8B03F73707` | IS_THIS_MODEL_A_TRAIN | Hash model | BOOL | vehicle |
| `0xBADBA0A62170658B` | IS_VEHICLE_ALARM_ACTIVATED | Vehicle vehicle | BOOL | vehicle |
| `0x4393C2F18484220C` | IS_VEHICLE_A_CONVERTIBLE | Vehicle vehicle, BOOL p1 | BOOL | vehicle |
| `0xC3856EF8851E6EEB` | IS_VEHICLE_DOOR_FULLY_OPEN | Vehicle vehicle, int doorId | BOOL | vehicle |
| `0xF09D8C864792D64E` | IS_VEHICLE_DRIVEABLE | Vehicle vehicle, BOOL p1, BOOL p2 | BOOL | vehicle |
| `0xDAE82BAE3137EEBD` | IS_VEHICLE_EXTRA_TURNED_ON | Vehicle vehicle, int extraId | BOOL | vehicle |
| `0x03F9F3B7C0AFD657` | IS_VEHICLE_IN_BURNOUT | Vehicle vehicle | BOOL | vehicle |
| `0x385DDBAAFFBA5AB1` | IS_VEHICLE_MODEL | Vehicle vehicle, Hash model | BOOL | vehicle |
| `0xD69AB11FF2A2EE6A` | IS_VEHICLE_ON_ALL_WHEELS | Vehicle vehicle | BOOL | vehicle |
| `0xB24186B0315E971B` | IS_VEHICLE_SEAT_FREE | ent veh, i seat | b | vehicle |
| `0xC32047AEEAF9E21B` | IS_VEHICLE_SIREN_AUDIO_ON | Vehicle vehicle | BOOL | vehicle |
| `0x2BD8340A7E0612F6` | IS_VEHICLE_SIREN_ON | Vehicle vehicle | BOOL | vehicle |
| `0x72A056E47F0055EC` | IS_VEHICLE_SPRAYABLE | Vehicle vehicle | BOOL | vehicle |
| `0x14E9193CDDCCA2CF` | IS_VEHICLE_STOLEN | Vehicle vehicle | BOOL | vehicle |
| `0x8CECADBE873CCEE5` | IS_VEHICLE_STOPPED | Vehicle vehicle | BOOL | vehicle |
| `0xA6F8F9EADD35F464` | IS_VEHICLE_STOPPED_AT_TRAFFIC_LIGHTS | Vehicle vehicle | BOOL | vehicle |
| `0x7A7FC329F4A12926` | IS_VEHICLE_STUCK_ON_ROOF | Vehicle vehicle | BOOL | vehicle |
| `0x6C6AFC3AE54568AC` | IS_VEHICLE_STUCK_TIMER_UP | Vehicle vehicle, int p1, int ms | BOOL | vehicle |
| `0x0522993D57192214` | IS_VEHICLE_TYRE_BURST | Vehicle vehicle, int wheelID, BOOL completely | BOOL | vehicle |
| `0x8153E3B13D5ED0D2` | IS_VEHICLE_WEAPON_DISABLED | Vehicle vehicle | BOOL | vehicle |
| `0xC1FA4ED3F186EF59` | IS_VEHICLE_WINDOW_INTACT | Vehicle vehicle, int windowIndex | BOOL | vehicle |
| `0x3F617F44825B0699` | IS_VEHICLE_WRECKED | Vehicle vehicle | BOOL | vehicle |
| `0x5B0D1BD10525D76C` | LOWER_FORKLIFT_FORKS | Vehicle forklift | void | vehicle |
| `0x8B353295CA526C73` | MODIFY_VEHICLE_TOP_SPEED | Vehicle vehicle, float value | - | vehicle |
| `0xA4C70A527775B198` | REMOVE_VEHICLE_ASSET | int vehicleAsset | void | vehicle |
| `0xBCFFB9AACDAD9EAE` | REMOVE_VEHICLE_COMBAT_AVOIDANCE_AREA | int p0 | void | vehicle |
| `0xEA0D220E8BA0EA5D` | REMOVE_VEHICLE_WINDOW | Vehicle vehicle, int windowIndex | void | vehicle |
| `0xB9F054C57E5EA7EE` | REQUEST_VEHICLE_ASSET | Hash vehicleHash, int vehicleAsset | void | vehicle |
| `0x742DDCA87B47E108` | REQUEST_VEHICLE_HIGH_DETAIL_MODEL | Vehicle vehicle | void | vehicle |
| `0x70827749DCD674B9` | RESET_VEHICLE_STUCK_TIMER | Vehicle vehicle, int nullAttributes | void | vehicle |
| `0x2D591A002FDD2F1D` | RESET_VEHICLE_WHEELS | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0x295C2A6C00FD3840` | ROLL_DOWN_WINDOW | Vehicle vehicle, int windowIndex | void | vehicle |
| `0x96BAA334B9DDFC73` | ROLL_DOWN_WINDOWS | Vehicle vehicle | void | vehicle |
| `0xDA11EA31D6B94BA3` | ROLL_UP_WINDOW | Vehicle vehicle, int windowIndex | void | vehicle |
| `0x12821C6072CDCF5F` | SET_ALLOW_VEHICLE_EXPLODES_ON_CONTACT | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0x775FD3DBC2A69191` | SET_ALL_VEHICLE_GENERATORS_ACTIVE | h | void | vehicle |
| `0x62AF3F33444ECB04` | SET_ALL_VEHICLE_GENERATORS_ACTIVE_IN_AREA | Vector3 vec0, Vector3 vec1, BOOL toggle, BOOL p7 | void | vehicle |
| `0xFA3FF61B2CBDA50C` | SET_AMBIENT_VEHICLE_RANGE_MULTIPLIER_THIS_FRAME | float value | void | vehicle |
| `0xFA46D9A65154FBB0` | SET_BOAT_ANCHOR | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0xC680D1B468E61AB3` | SET_BOAT_DISABLE_AVOIDANCE | Vehicle vehicle, BOOL p1 | void | vehicle |
| `0x5CFCF7E3AD0088ED` | SET_BOAT_IGNORE_LAND_PROBES | Vehicle p0, BOOL p1 | void | vehicle |
| `0xAAF295601CD9EACD` | SET_BOAT_LOW_LOD_ANCHOR_DISTANCE | Vehicle vehicle, float value | void | vehicle |
| `0xFA65C858D7988E0C` | SET_BOAT_REMAINS_ANCHORED_WHILE_PLAYER_IS_DRIVER | Vehicle vehicle, BOOL p1, BOOL p2 | void | vehicle |
| `0x5FEE15E29D592CE8` | SET_BOAT_SINKS_WHEN_WRECKED | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0x12BF570B582320B2` | SET_CAN_ADJUST_GROUND_CLEARANCE | Vehicle vehicle, BOOL p1 | void | vehicle |
| `0x2646BDFDE8E92878` | SET_DISABLE_SUPERDUMMY | Vehicle vehicle, BOOL p1 | void | vehicle |
| `0xD4F946A12EB911A0` | SET_DISABLE_VEHICLE_ENGINE_FIRES | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0x5DFFE3EBA86A0418` | SET_DISABLE_VEHICLE_PETROL_TANK_DAMAGE | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0xE64FB50048F67954` | SET_DISABLE_VEHICLE_PETROL_TANK_FIRES | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0x36FC48F69C23E0DD` | SET_DONT_ALLOW_PLAYER_TO_ENTER_VEHICLE_IF_LOCKED_FOR_PLAYER | Vehicle vehicle, BOOL p1 | void | vehicle |
| `0xBDD07FB3F7E04629` | SET_DOOR_ALLOWED_TO_BE_BROKEN_OFF | Vehicle vehicle, int doorId, BOOL isBreakable | void | vehicle |
| `0x20D901CF8C0E1B09` | SET_ENABLE_VEHICLE_SLIPSTREAMING | BOOL toggle | void | vehicle |
| `0xEDCA3A43F7A24C2B` | SET_FORCE_HD_VEHICLE | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0xE1E235938071D4EC` | SET_FORCE_VEHICLE_ENGINE_DAMAGE_BY_BULLET | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0xB64B641744189B7C` | SET_MISSION_TRAIN_AS_NO_LONGER_NEEDED | Any* train, BOOL p1 | void | vehicle |
| `0xADCBB200795B4854` | SET_MISSION_TRAIN_COORDS | Vehicle train, Vector3 coords, float f2 | void | vehicle |
| `0xC729E2B501205689` | SET_PARKED_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME | float multiplier | void | vehicle |
| `0xEE3A097B6582F6EB` | SET_PED_INTO_VEHICLE | Ped ped, Vehicle vehicle, int seat | - | vehicle |
| `0xB1C924780BB2BB92` | SET_RANDOM_BOATS | BOOL toggle | void | vehicle |
| `0x817D5675EEA93911` | SET_RANDOM_TRAINS | BOOL toggle | void | vehicle |
| `0x6F1E15F3E06E2BBB` | SET_RANDOM_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME | float multiplier | void | vehicle |
| `0x097595D7B800F25D` | SET_SPECIAL_FLIGHT_MODE_RATIO | Vehicle vehicle, float ratio | void | vehicle |
| `0x169486C3FEFDE14D` | SET_TRAIN_CRUISE_SPEED | Vehicle train, float speed | void | vehicle |
| `0x0833504420459440` | SET_TRAIN_SPEED | Vehicle train, float speed | void | vehicle |
| `0x55E0FF6EBE7D3FC8` | SET_TRAIN_STOPS_FOR_STATIONS | Vehicle train, BOOL toggle | void | vehicle |
| `0x99464807E038E5FF` | SET_TRANSFORM_RATE_FOR_ANIMATION | Vehicle vehicle, float transformRate | void | vehicle |
| `0xCEE10C4718B0D4AD` | SET_VEHICLE_ACTIVE_DURING_PLAYBACK | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0x313396396BBC68B5` | SET_VEHICLE_ACT_AS_IF_HAS_SIREN_ON | Vehicle vehicle, BOOL p1 | void | vehicle |
| `0x17DF6BE4854EEE0A` | SET_VEHICLE_ACT_AS_IF_HIGH_SPEED_FOR_FRAG_SMASHING | Vehicle vehicle, BOOL p1 | void | vehicle |
| `0x0598EEF1F76C2504` | SET_VEHICLE_AI_CAN_USE_EXCLUSIVE_SEATS | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0x10F7701F2CDFDC59` | SET_VEHICLE_ALARM | Vehicle vehicle, int toggle | - | vehicle |
| `0xAF1B44ADE11A2AB3` | SET_VEHICLE_ALARM | Vehicle vehicle, BOOL state | void | vehicle |
| `0x957CF746EDBF17A6` | SET_VEHICLE_ALLOW_HOMING_MISSLE_LOCKON | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0x330984446DA4D737` | SET_VEHICLE_ALLOW_HOMING_MISSLE_LOCKON_SYNCED | Vehicle vehicle, BOOL p2 | void | vehicle |
| `0xE326BD21AFECAB6A` | SET_VEHICLE_AUTOMATICALLY_ATTACHES | Vehicle vehicle, BOOL p1, BOOL p2 | void | vehicle |
| `0x0D73985FAA33551B` | SET_VEHICLE_BODY_HEALTH | Vehicle vehicle, float value | void | vehicle |
| `0x59D3075D3CDA5945` | SET_VEHICLE_BURNOUT | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0x4BB523E9FADAB45F` | SET_VEHICLE_CAN_BE_TARGETTED | Vehicle vehicle, BOOL state | void | vehicle |
| `0x1BB2A2C634077DA9` | SET_VEHICLE_CAN_BE_USED_BY_FLEEING_PEDS | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0x17EEABE3B407ECE5` | SET_VEHICLE_CAN_BE_VISIBLY_DAMAGED | Vehicle vehicle, BOOL state | void | vehicle |
| `0x4B9B99EE3A1262A6` | SET_VEHICLE_CAN_BREAK | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0xAD41E5E73182066B` | SET_VEHICLE_CHEAT_POWER_INCREASE | Vehicle vehicle, float value | void | vehicle |
| `0x03D84ECC9F9C8B14` | SET_VEHICLE_DENSITY_MULTIPLIER_THIS_FRAME | float multiplier | void | vehicle |
| `0x116EA2F58A73CB9F` | SET_VEHICLE_DIRT_LEVEL | Vehicle vehicle, float dirtLevel | - | vehicle |
| `0xF8A2AA2669087595` | SET_VEHICLE_DOORS_LOCKED | Vehicle vehicle, int doorLockStatus | - | vehicle |
| `0x5E39287F699930DF` | SET_VEHICLE_DOOR_BROKEN | Vehicle vehicle, int doorId, BOOL deleteDoor | void | vehicle |
| `0x457EB1302A80EF14` | SET_VEHICLE_DOOR_CONTROL | Vehicle vehicle, int doorId, int speed, float angle | void | vehicle |
| `0x14CED5C3F9075DFD` | SET_VEHICLE_DOOR_LATCHED | Vehicle vehicle, int doorId, BOOL p2, BOOL p3, BOOL p4 | void | vehicle |
| `0x5B98DBEDAAF31C6D` | SET_VEHICLE_DOOR_OPEN | Vehicle vehicle, int doorId, BOOL loose, BOOL openInstantly | - | vehicle |
| `0xA4EE0DA55B00329B` | SET_VEHICLE_DOOR_SHUT | Vehicle vehicle, BOOL closeInstantly | - | vehicle |
| `0xE02F15F695C3DB46` | SET_VEHICLE_DOOR_SHUT | Vehicle vehicle, int doorId, BOOL closeInstantly | void | vehicle |
| `0x58E3D977B71B3EC8` | SET_VEHICLE_ENGINE_CAN_DEGRADE | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0x74B9AB107423A466` | SET_VEHICLE_ENGINE_HEALTH | Vehicle vehicle, float health | - | vehicle |
| `0x3465D18749B305EB` | SET_VEHICLE_ENGINE_ON | Vehicle vehicle, BOOL value, BOOL instantly, BOOL disableAutoStart | - | vehicle |
| `0xC46B9C49394640ED` | SET_VEHICLE_EXCLUSIVE_DRIVER | Vehicle vehicle, Ped ped, int index | void | vehicle |
| `0x989E1E5C5BFD6C63` | SET_VEHICLE_EXPLODES_ON_HIGH_EXPLOSION_DAMAGE | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0xADABD80B915ED8C2` | SET_VEHICLE_EXTRA | ent veh, i extra, b | - | vehicle |
| `0x562E51A9867EED7D` | SET_VEHICLE_FIXED | Vehicle vehicle | - | vehicle |
| `0x60ED09180606D50B` | SET_VEHICLE_FORWARD_SPEED | Vehicle vehicle, float speed, BOOL b2 | - | vehicle |
| `0x080B82B65DBB2DCF` | SET_VEHICLE_FRICTION_OVERRIDE | Vehicle vehicle, float friction | void | vehicle |
| `0x9408EC238C9C66B2` | SET_VEHICLE_FULLBEAM | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0x3B1668EF6E41AE51` | SET_VEHICLE_HANDBRAKE | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0x12C6863A44A5C057` | SET_VEHICLE_HAS_BEEN_OWNED_BY_PLAYER | Vehicle vehicle, BOOL owned | void | vehicle |
| `0xA8F21F3C1960BF50` | SET_VEHICLE_HAS_MUTED_SIRENS | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0x5BA55E03DADDAC37` | SET_VEHICLE_HAS_STRONG_AXLES | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0xFD75FA0D36FC7AA1` | SET_VEHICLE_HAS_UNBREAKABLE_LIGHTS | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0x1561A233A564614A` | SET_VEHICLE_INDICATOR_LIGHTS | Vehicle vehicle, BOOL turnSignal, BOOL toggle | void | vehicle |
| `0x6A33BF09560E28AE` | SET_VEHICLE_INDIVIDUAL_DOORS_LOCKED | Vehicle vehicle, int doorId, int doorLockStatus | void | vehicle |
| `0x02AFE25D3E7BD0BF` | SET_VEHICLE_INFLUENCES_WANTED_LEVEL | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0x0A0EB658A09199B2` | SET_VEHICLE_INTERIORLIGHT | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0x93A7DA1AAB7FF2C7` | SET_VEHICLE_IS_CONSIDERED_BY_PLAYER | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0x8B9E8081D61EC556` | SET_VEHICLE_IS_RACING | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0x200DA36593CD037E` | SET_VEHICLE_IS_STOLEN | Vehicle vehicle, BOOL isStolen | void | vehicle |
| `0x17C5DC7CEAB64580` | SET_VEHICLE_KEEP_ENGINE_ON_WHEN_ABANDONED | Vehicle vehicle, BOOL toggle | - | vehicle |
| `0x6AD351829D60F5F1` | SET_VEHICLE_LIGHTS | Vehicle vehicle, int state | - | vehicle |
| `0xD5CB7CBD91099B78` | SET_VEHICLE_LIGHT_MULTIPLIER | Vehicle vehicle, BOOL b1 | void | vehicle |
| `0x79114035708A6BE3` | SET_VEHICLE_LIMIT_SPEED_WHEN_PLAYER_INACTIVE | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0x615133F0A0A1D4E4` | SET_VEHICLE_LOD_MULTIPLIER | Vehicle vehicle, float multiplier | void | vehicle |
| `0xD264EE6C33562751` | SET_VEHICLE_MAX_SPEED | Vehicle vehicle, float speed | void | vehicle |
| `0x7991D342A806DA20` | SET_VEHICLE_MODEL_IS_SUPPRESSED | Hash model, BOOL suppressed | void | vehicle |
| `0x3A33F4F946FA55EE` | SET_VEHICLE_MOD_KIT | Vehicle vehicle, int modKit | void | vehicle |
| `0xA654094DF6368F51` | SET_VEHICLE_NOT_STEALABLE_AMBIENTLY | Vehicle vehicle, BOOL p1 | void | vehicle |
| `0xFE1F80AD8D9CCCDA` | SET_VEHICLE_ON_GROUND_PROPERLY | Vehicle vehicle, BOOL b1, int i2, BOOL p1 | b | vehicle |
| `0x6F3C6EA75E7D4D13` | SET_VEHICLE_OUT_OF_CONTROL | Vehicle vehicle, BOOL killDriver, BOOL explodeOnImpact, Entity entity3 | void | vehicle |
| `0x1C4136B3954D6E71` | SET_VEHICLE_PETROL_TANK_HEALTH | Vehicle vehicle, float health | void | vehicle |
| `0x6641A3E95C5A9BCF` | SET_VEHICLE_PRESET | ent veh, h preset | - | vehicle |
| `0x70E8DE0B9AD8EDB8` | SET_VEHICLE_PROVIDES_COVER | Vehicle vehicle, BOOL b1, BOOL toggle | void | vehicle |
| `0x99A4C19248641873` | SET_VEHICLE_SHOOT_AT_TARGET | Ped p1, Entity p2, Entity p3, BOOL p4, BOOL p5 | void | vehicle |
| `0x1F7F88DEDC5C5479` | SET_VEHICLE_STAYS_FROZEN_WHEN_CLEANED_UP | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0x1611B03C7B2551EE` | SET_VEHICLE_STEER_BIAS | Vehicle vehicle, float value | void | vehicle |
| `0xB7AF8A9837B1EC7B` | SET_VEHICLE_STOP_INSTANTLY_WHEN_PLAYER_INACTIVE | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0x36077FC254CEAAEA` | SET_VEHICLE_STRONG | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0xCAEF901A142F5B16` | SET_VEHICLE_TYRES_CAN_BURST | Vehicle vehicle, BOOL toggle | - | vehicle |
| `0x7EBEF0D1E7E88C8D` | SET_VEHICLE_TYRE_BURST | Vehicle vehicle, int index, BOOL onRim, float p3 | void | vehicle |
| `0xAE3C5DD8D5A27CA5` | SET_VEHICLE_TYRE_BURST | ent veh, h, f, i | - | vehicle |
| `0xE96DF8FD94B93678` | SET_VEHICLE_TYRE_FIXED | Vehicle vehicle, int tyreIndex | - | vehicle |
| `0x8EC5D56B9177B454` | SET_VEHICLE_UNDRIVEABLE | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0xFD8A04887C6EC83B` | SET_VEHICLE_WHEELS_CAN_BREAK | Vehicle vehicle, BOOL enabled | void | vehicle |
| `0x8654434E3B9D386C` | SET_VEHICLE_WHEELS_CAN_BREAK_OFF_WHEN_BLOW_UP | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0x8FB505306D7A104C` | SET_WHEELIE_ENABLED | Vehicle vehicle, BOOL enabled | void | vehicle |
| `0xAB0EAE71BC5183FC` | SKIP_TIME_IN_PLAYBACK_RECORDED_VEHICLE | Vehicle vehicle, float time | void | vehicle |
| `0x8CE5AE8F25EDCFF7` | START_VEHICLE_ALARM | ent veh | - | vehicle |
| `0x0225E7D183F9CCF4` | STOP_BRINGING_VEHICLE_TO_HALT | Vehicle vehicle | void | vehicle |
| `0x528B413D75A2E3E8` | STOP_PLAYBACK_RECORDED_VEHICLE | Vehicle vehicle | void | vehicle |
| `0x2D3301DFFC5A2B99` | SUPPRESS_NEONS_ON_VEHICLE | Vehicle vehicle, BOOL toggle | void | vehicle |
| `0xB92F63573DF1AF55` | TASK_ENTER_VEHICLE | Ped ped, Vehicle vehicle, int timeout, int seat, float speed, int flag | - | vehicle |
| `0xC090DDB8AFB2AB20` | TASK_LEAVE_ANY_VEHICLE | Ped ped, int delayTime, int flags | - | vehicle |
| `0xC3101D11E6A5114E` | TASK_VEHICLE_DRIVE_TO_COORD_LONGRANGE | Ped ped, Vehicle vehicle, Vector3 coords, float speed, Hash behaviorFlag, float stoppingRange | - | vehicle |
| `0x45C3A922203A309E` | TASK_WARP_PED_INTO_VEHICLE | ent veh, ent ped, i seat | i | vehicle |
| `0x868063AAEC38E430` | TRACK_VEHICLE_VISIBILITY | Vehicle vehicle | void | vehicle |
| `0xF8D9720AB9633C40` | _ADD_VEHICLE_RECIPE | ent veh, h recipe | - | vehicle |
| `0x588ADBCC60B33179` | _APPLY_VEHICLE_RECIPES | Vehicle vehicle, BOOL toggle | - | vehicle |
| `0x6619251BCEC81237` | _CLEAR_VEHICLE_EXTRA | ent veh, i extra | - | vehicle |
| `0xD726B338CE1546BF` | _CREATE_VEHICLE_2 | h | i | vehicle |
| `0xA357B0379CABDC2A` | _GET_NUM_CARS_FROM_TRAIN_CONFIG | Hash trainConfig | Hash | vehicle |
| `0x5E32AF5A98E5F836` | _GET_TRAIN_CAR | Vehicle train | Entity | vehicle |
| `0x3CED96829F482E23` | _GET_TRAIN_CARRIAGE_TRAILER_NUMBER | Vehicle train | int | vehicle |
| `0x60660F2A720A095E` | _GET_TRAIN_MODEL_FROM_TRAIN_CONFIG_BY_CAR_INDEX | Hash trainConfig, int trainCarIndex | Hash | vehicle |
| `0xB682036E53B403BE` | _GET_VEHICLE_BODY_DAMAGE | ent veh | f | vehicle |
| `0x44D7211106D733B8` | _GET_VEHICLE_ENGINE_HEALTH_2 | Vehicle vehicle | f | vehicle |
| `0xC69FD0AC27EBDCDC` | _GET_VEHICLE_ENGINE_RPM | Vehicle vehicle | f | vehicle |
| `0x869C1F4818C690F1` | _GET_VEHICLE_LIGHTS_MODE | ent veh | i | vehicle |
| `0x987CB4E695EEC1BF` | _GET_VEHICLE_LOOK_LABEL | ent veh | i | vehicle |
| `0x30781299D6C7DCAA` | _GET_VEHICLE_LOOK_PRESET | ent veh, b | i | vehicle |
| `0xDE8970004F3DF5DE` | _GET_VEHICLE_LOOK_SET_HASH | ent veh | h | vehicle |
| `0x2AF6DFA142C3B5D1` | _HAS_TRAIN_LOADED | Vehicle train | BOOL | vehicle |
| `0x89DD2F14CF2794D4` | _IS_BOAT_GROUNDED | Vehicle vehicle, float f1, float f2 | BOOL | vehicle |
| `0x2A3EF9B7C56C783A` | _IS_RECIPE_AVAILABLE_FOR_VEHICLE | ent veh, h recipe | b | vehicle |
| `0x065EEE33E7F82B83` | _IS_VEHICLE_BRAKE_ON | ent veh | b | vehicle |
| `0xFC25F193BFBAD843` | _IS_VEHICLE_BROUGHT_TO_HALT | Vehicle vehicle | BOOL | vehicle |
| `0xFD52CBFD168644A9` | _IS_VEHICLE_DOOR_BROKEN | Vehicle vehicle, int doorId | BOOL | vehicle |
| `0x2BDACD959D4223F0` | _IS_VEHICLE_HANDBRAKE_ON | ent veh | b | vehicle |
| `0x2A7DC0588CE58015` | _IS_VEHICLE_LOOK_IDLE | ent veh | b | vehicle |
| `0x49332DB0E89E355E` | _IS_VEHICLE_RECIPE_BIT_SET | ent veh, h recipe | b | vehicle |
| `0x355B131B1FAD3E4E` | _IS_VEHICLE_SEAT_FREE_2 | Vehicle vehicle, int seatIndex | b | vehicle |
| `0xBAF45734DD937C4E` | _REMOVE_VEHICLE_RECIPE | ent veh, h recipe | - | vehicle |
| `0x573F8825B35ADF1C` | _REMOVE_VEHICLE_RECIPE_CATEGORY | ent veh, b | - | vehicle |
| `0x45CA593B91381B6F` | _REQUEST_PED_VEHICLE_INTERACTION | ent, ent, i | - | vehicle |
| `0x0F2D2B4ABDB00346` | _SET_ALL_VEHICLE_GENERATORS_DISABLED_FOR_VOLUME | Volume volume, BOOL b1, BOOL toggle | void | vehicle |
| `0x962F0852091C2C77` | _SET_CARGO_COMPARTMENT_OPEN | Vehicle vehicle, BOOL b1, BOOL b2, int i3 | void | vehicle |
| `0x866F7F5FF81D1DE1` | _SET_TRAIN_DESTRUCTION_ENABLED | Vehicle train, BOOL enabled | void | vehicle |
| `0x88B978908781BCB8` | _SET_TRAIN_LEAVE_STATION | Vehicle train | void | vehicle |
| `0xBF127666B81CD656` | _SET_VEHICLE_COLOUR_INDICES | ent, i, i, i, i | - | vehicle |
| `0x5575CDEB38C8B5A0` | _SET_VEHICLE_DIRT_LEVEL_3 | ent, f | - | vehicle |
| `0x46E0930180CA6E6F` | _SET_VEHICLE_FIXED_2 | ent veh | - | vehicle |
| `0xE645C63385285F13` | _SET_VEHICLE_FIXED_3 | ent, ent, i | - | vehicle |
| `0x27AF2B2CB362AC7B` | _SET_VEHICLE_FUEL_LEVEL | ent veh, f fraction | - | vehicle |
| `0x251E01C350C5B397` | _SET_VEHICLE_LOOK_FLAG | ent veh, b | - | vehicle |
| `0x9B34CD75B2EA1B68` | _SET_VEHICLE_MUD_LEVEL | Vehicle vehicle, float mudLevel | void | vehicle |
| `0x5FC35E2C773B430B` | _SET_VEHICLE_OWNER | ent veh, ent ped | - | vehicle |
| `0x6B5AE56CDDA2D72A` | _SET_VEHICLE_PART_HEALTH | ent veh, f | - | vehicle |
| `0x29FD7AC33D19D987` | _SET_VEHICLE_ROAD_LINK_FORCED | Vehicle vehicle, Vector3 start, Vector3 end | void | vehicle |
| `0x9042E078A5544F60` | _SET_VEHICLE_WET_LEVEL | Vehicle vehicle, float wetLevel | void | vehicle |
| `0x3020D780C1CFFDD7` | _TASK_ENTER_VEHICLE_2 | ent ped, ent veh | - | vehicle |
| `0x9CA33D4D301EDD13` | _TRIGGER_TRAIN_WHISTLE | Vehicle train, int whistleSequence, BOOL p2, BOOL p3 | void | vehicle |
| `0x2ED60EF9A6090A3E` | CREATE_VOLUME_AGGREGATE | h | Volume | volume |
| `0xA3B9C5ACBC079810` | DELETE_VOLUME | Volume volume | void | volume |
| `0x124CCD5C6D5872F4` | DOES_VOLUME_EXIST | Volume volume | BOOL | volume |
| `0xC59D079908F0FFFE` | GET_VOLUME_COORDS | Volume volume | Vector3 | volume |
| `0xBA0A7DFD4CC59FBC` | GET_VOLUME_LOCK_REQUEST_STATUS | int volLockRequestId | int | volume |
| `0xEB76EEDDE798A436` | GET_VOLUME_ROTATION | Volume volume | Vector3 | volume |
| `0xBE922981C1D5DA4D` | GET_VOLUME_SCALE | Volume volume | Vector3 | volume |
| `0xEF3A3F140DA958AD` | IS_POINT_IN_VOLUME | Volume volume, Vector3 coords | BOOL | volume |
| `0x9EA3CC21ABE47A89` | SET_VOLUME_COORDS | Volume volume, Vector3 pos | BOOL | volume |
| `0xE4A90FBE5F830E4D` | SET_VOLUME_ROTATION | Volume volume, Vector3 rot | BOOL | volume |
| `0x3BF81DC25B916742` | SET_VOLUME_SCALE | Volume volume, Vector3 scale | BOOL | volume |
| `0x7D72588C91F2C3C0` | _ADD_BOUNDS_TO_AGGREGATE_VOLUME | Volume volume, Volume aggregate | void | volume |
| `0xEA99CA4EF14873D4` | _CREATE_ANTI_GRIEF_VOLUME | Hash volumeType, Vector3 coords, Vector3 rot, Vector3 scale, BOOL b4 | Volume | volume |
| `0x51891F834418971C` | _CREATE_SPEED_VOLUME | Any p6, Vector3 vec1, Vector3 vec2, Vector3 vec3, Any p10, Any p11, Any p12, BOOL p13, BOOL p14 | Volume | volume |
| `0xE5062379AFDFDD05` | _CREATE_VOLUME_BY_HASH | Hash volumeType, Vector3 coords, Vector3 rot, Vector3 scale | Volume | volume |
| `0x0D239F60A8C8E665` | _GET_VOLUME_BOUNDS | Volume volume, Vector3* min, Vector3* max | void | volume |
| `0x594E7932095759AD` | _IS_VOLUME_LOCK_REQUEST_VALID_2 | int volLockRequestId | BOOL | volume |
| `0x48F1C0CF13BC3D00` | _MODIFY_VOLUME_LOCK_LOCATION | int volLock, Vector3 coords | void | volume |
| `0x1BB6E1EE02013391` | _RELEASE_LOCK_VOLUME | int i0, int volLockRequestId | void | volume |
| `0xD77EC09603574DC0` | GET_WATER_HEIGHT | Vector3 coords, Vector3* height | b | water |
| `0x5D9D3FC0230C96F5` | GET_WATER_HEIGHT_NO_WAVES | Vector3 coords, Vector3* height | b | water |
| `0x72311B09CC69CACF` | SET_CALMED_WAVE_HEIGHT_SCALER | float height | void | water |
| `0xE1CEBD1DD4CBAE05` | TEST_VERTICAL_PROBE_AGAINST_ALL_WATER | Vector3 coords, int flags, Vector3* waterHeight | i | water |
| `0x39A0971BF78270B4` | CLEAR_PED_LAST_WEAPON_DAMAGE | Ped ped | void | weapon |
| `0xB83308C90AD426B4` | GET_BEST_PED_SHORTARM_GUID | Ped ped, Any* outGUID, BOOL p2, BOOL p3 | void | weapon |
| `0x7477751D7B7C1671` | GET_BEST_PED_WEAPON | Ped ped, BOOL p1, BOOL p2 | Hash | weapon |
| `0x32C7CD23EFE8A7D4` | GET_CURRENT_PED_VEHICLE_WEAPON | Ped ped, Hash* weaponHash | BOOL | weapon |
| `0x650F4A03C4C6F56C` | GET_CURRENT_PED_WEAPON_ENTITY_INDEX | Ped ped, int attachPoint | Entity | weapon |
| `0x85DF36CC23E9EDD3` | GET_MAX_AMMO | Ped ped, int* ammo, Hash weaponHash | BOOL | weapon |
| `0x15769D055C723003` | GET_MAX_AMMO_IN_CLIP | Ped ped, Hash weaponHash | int | weapon |
| `0xAA86B93EC62DDFCE` | GET_PED_AMMO_BY_TYPE | Ped ped, Hash ammoTypeHash | int | weapon |
| `0xCD94608B80152C74` | GET_PED_AMMO_TYPE_FROM_WEAPON | Ped ped, Hash weaponHash | Hash | weapon |
| `0xA71ADD9A96D61DDE` | GET_PED_WEAPON_GUID_AT_ATTACH_POINT | Ped ped, int attachPoint, int i2, BOOL b3 | BOOL | weapon |
| `0xAE6600DA1235EB35` | GET_WEAPONTYPE_GROUP | Hash weaponHash | Hash | weapon |
| `0x4BFA2EE339598764` | GET_WEAPON_OBJECT_FROM_PED | Ped ped | Object | weapon |
| `0xCBF8B37FBB89EB79` | GET_WEAPON_OBJECT_TINT_INDEX | Object weapon | int | weapon |
| `0xB82FF7B0B35A7223` | HAS_VEHICLE_GOT_PROJECTILE_ATTACHED | Ped driver, Vehicle vehicle, Hash weaponHash, int p3 | BOOL | weapon |
| `0x68F53F867A8BBED0` | HIDE_PED_WEAPON_FOR_SCRIPTED_CUTSCENE | Ped ped, int toggle | void | weapon |
| `0xF5C1568E3496F097` | IS_PED_ARMED | Ped ped, int typeFlags | BOOL | weapon |
| `0x2BD74AAD0D65E791` | IS_PED_CARRYING_WEAPON | Ped ped, Hash weaponHash | BOOL | weapon |
| `0x0D0D98B647F35D6B` | IS_PED_WEAPON_READY_TO_SHOOT | Ped ped | BOOL | weapon |
| `0x114246A28FA41D68` | IS_WEAPON_A_GUN | Hash weaponHash | BOOL | weapon |
| `0x2BDFBF256A6C7C23` | IS_WEAPON_MELEE_WEAPON | Hash weaponHash | BOOL | weapon |
| `0xCE1125492239B0A1` | IS_WEAPON_PISTOL | Hash weaponHash | BOOL | weapon |
| `0x4FF564622CF523FA` | IS_WEAPON_REPEATER | Hash weaponHash | BOOL | weapon |
| `0xA57DCD443DED0E2F` | IS_WEAPON_REVOLVER | Hash weaponHash | BOOL | weapon |
| `0x81403BDFF57DCE84` | IS_WEAPON_RIFLE | Hash weaponHash | BOOL | weapon |
| `0xB1316A2A38AC79E8` | IS_WEAPON_SHOTGUN | Hash weaponHash | BOOL | weapon |
| `0xA30CCB4C6C838EE9` | IS_WEAPON_VALID | Hash weaponHash | BOOL | weapon |
| `0x1AFD2C98310B39A2` | MAKE_PED_DROP_WEAPON | Ped ped, BOOL p1, int attachPoint, BOOL p3, BOOL p4 | Entity | weapon |
| `0x008104EC861E1AEE` | MAKE_PED_RELOAD | Ped ped | BOOL | weapon |
| `0x9827464987FCF387` | SET_ALLOW_ANY_WEAPON_DROP | Ped ped, BOOL toggle | void | weapon |
| `0x29A34B68232D56CB` | SET_AMMO_IN_CLIP | Ped ped, Hash weaponHash, int ammo | BOOL | weapon |
| `0x3D3C62558A3AA67C` | SET_CURRENT_PED_VEHICLE_WEAPON | Ped ped, Hash weaponHash | BOOL | weapon |
| `0xC2A86DC7ED046A01` | SET_CURRENT_PED_WEAPON_BY_GUID | Ped ped, Any* weaponUid, BOOL p2, int i3, BOOL p3, BOOL p4, int p5 | void | weapon |
| `0xA99134918CCB7BFD` | SET_MINIMAP_FOW_REVEAL_COORDINATE | Vector3 coords, Hash p3 | - | weapon |
| `0x6DD4FCE4589628AC` | SET_PED_CHANCE_OF_FIRING_BLANKS | Ped ped, float xBias, float yBias | void | weapon |
| `0x0212658FF8DA5B33` | SET_PED_CURRENT_WEAPON_VISIBLE | Ped ped, BOOL deselectWeapon, BOOL p3, BOOL p4 | void | weapon |
| `0xFF803F19DF75E777` | SET_PED_DROPS_INVENTORY_WEAPON | Ped ped, Hash weaponHash, Vector3 vec2, BOOL ammoCount | void | weapon |
| `0xE2E62E57B89518D3` | SET_PED_DROPS_WEAPONS_WHEN_DEAD | Ped ped, int i1, BOOL toggle | void | weapon |
| `0x369B62E9F091CA37` | VI_CREATE_WORLD_ITEM_ASYNC | Any any0, Any any1, Any any2, Any any3, Any any4, Any any5, Any any6, Any any7, Any any8, Any any9, Any any10, Any any11, Any any12, Any any13, Any any14, Any any15, Any any16, Any any17, Any any18, int i19 | Any | weapon |
| `0xF6B90B9A3B4F8493` | VI_GIVE_ITEM_TO_PED_ASYNC | Entity entity0, Any* ref1, Any any2, Any* ref3, Any any4, Any any5, Any any6, Any any7, int i8 | Any | weapon |
| `0x81F5674876E7FB8D` | _CREATE_PROJECTILE | i, vec, vec, i, f, vec | - | weapon |
| `0x857FC6ADF8EBF50C` | _CREATE_WEAPON_OBJECT_FROM_ITEM_2 | ent, ?, i, i | - | weapon |
| `0x8CB2BC12796D1755` | _GET_AMMO_IN_CLIP_2 | ent, ?, i | i | weapon |
| `0x767F0AE99870FF7A` | _GET_AMMO_IN_CLIP_BY_INVENTORY_UID | Ped ped, int* ammo, Any* inventoryUid | BOOL | weapon |
| `0xDE0AE69BB7DC0EC5` | _GET_AMMO_IN_PED_WEAPON_FROM_GUID | Ped ped, Any* itemGuid | int | weapon |
| `0x70CEED7D1368EFE5` | _GET_AMMO_RECOMMENDED_TYPE_FOR_WEAPON | Hash weaponHash | Hash | weapon |
| `0x6718391760986D62` | _GET_BEST_PED_WEAPON_IN_GROUP | Ped ped, Hash weaponGroup, BOOL p2, BOOL p3 | Hash | weapon |
| `0xEB3717478467AFF9` | _GET_BEST_PED_WEAPON_IN_INVENTORY | Ped ped, BOOL p1, Any* guidPrimary, BOOL b3 | void | weapon |
| `0xA9A929595062E985` | _GET_CURRENT_AMMO_TYPE_FROM_GUID | Ped ped, Any* weaponGuid | Hash | weapon |
| `0xCAA011EC8184E65B` | _GET_CURRENT_PED_WEAPON_AMMO_TYPE | Ped ped, Object weaponObject | Hash | weapon |
| `0x12D191DEF700EF66` | _GET_DEFAULT_UNARMED_WEAPON_HASH | Ped ped | Hash | weapon |
| `0x6C87037D8038A882` | _GET_MAX_AMMO_IN_CLIP_2 | ent, i | i | weapon |
| `0xA8FED2547BDA3A0F` | _GET_PED_CURRENT_HELD_WEAPON | Ped ped | Hash | weapon |
| `0x21C39C1303337791` | _HIDE_PED_WEAPONS | Ped ped, int p0, BOOL immediately | void | weapon |
| `0x272EFAD142263DCA` | _IS_PED_CURRENT_WEAPON_HOLSTERED | Ped ped | BOOL | weapon |
| `0x895EAD2037ACDCF1` | _IS_WEAPON_BINOCULARS | Hash weaponHash | BOOL | weapon |
| `0x57AB07049545284F` | _IS_WEAPON_KIT | Hash weaponHash | BOOL | weapon |
| `0x6B750F9DB61BFB7C` | _IS_WEAPON_KIT_2 | Hash weaponHash | BOOL | weapon |
| `0x936EE6A686D1C108` | _IS_WEAPON_KNIFE | Hash weaponHash | BOOL | weapon |
| `0x478505F826AA011B` | _IS_WEAPON_ONE_HANDED | Hash weaponHash | BOOL | weapon |
| `0xF5C837D4A7F62435` | _IS_WEAPON_SILENT | Hash weaponHash | BOOL | weapon |
| `0x7BFB8D1A95299AB7` | _IS_WEAPON_SNIPER | Hash weaponHash | BOOL | weapon |
| `0xED257DEECF183E94` | _IS_WEAPON_THROWABLE | Hash weaponHash | BOOL | weapon |
| `0x130C62FEFAA9162D` | _IS_WEAPON_TWO_HANDED | Hash weaponHash | BOOL | weapon |
| `0x543FAA0BF5D54848` | _REFILL_AMMO_IN_CURRENT_PED_WEAPON | Ped ped | BOOL | weapon |
| `0x14344DEBE47C3F21` | _REMOVE_ALL_PED_AMMO | Ped ped | void | weapon |
| `0x6E7EEB7AAE3C48EA` | _REMOVE_WEAPON_FROM_PED_BY_GUID | Ped ped, Any* weaponGuid, Hash removeReason | int | weapon |
| `0xADC7CC1D3363BC6C` | _SET_AMMO_TYPE_FOR_PED_WEAPON | Ped ped, Hash weaponHash, Hash ammoHash | void | weapon |
| `0xA3F368F3981DE533` | _SET_PED_WEAPON_ATTACH_POINT_VISIBILITY | Ped ped, int attachPoint, BOOL visible | void | weapon |
| `0x9AFE13AD1B3472ED` | GET_MILLISECONDS_PER_GAME_MINUTE | - | i | world |
| `0xB7253097FB1124C7` | SET_MILLISECONDS_PER_GAME_MINUTE | int ms | - | world |

## Family names

| Hash | Family | Arguments | Returns | Namespace |
|---|---|---|---|---|
| `0xC4988E95A49C8290` | _PED_<?> | ent | - | camera |
| `0xFBAFD3343AD46B39` | _SET_ENTITY_<?> | ent, i | - | camera |
| `0x86627FEF930149FE` | _SET_PED_<?> | ptr, ent | - | camera |
| `0xACC25696A15377DC` | _SET_PED_<?> | ent, ptr, ptr, i | - | camera |
| `0x11F70E936A5BD8C4` | _ENTITY_<?> | ent | - | entity |
| `0x1220024A2C5E21A7` | _ENTITY_<?> | ent | - | entity |
| `0x1EF22F2F686C14C4` | _ENTITY_<?> | ent | - | entity |
| `0x1F0EAFD4F24BE2A6` | _ENTITY_<?> | ent | - | entity |
| `0x28C3B21AA7D91029` | _ENTITY_<?> | ent | - | entity |
| `0x31FE5F2E6D38E5A1` | _ENTITY_<?> | ent | - | entity |
| `0x35D23FD0882C75F8` | _ENTITY_<?> | ent | - | entity |
| `0x522F748218065DE1` | _ENTITY_<?> | ent | - | entity |
| `0x624ADDE2767A798D` | _ENTITY_<?> | ent | - | entity |
| `0x69BBC28AFCC0AD86` | _ENTITY_<?> | ent | - | entity |
| `0x6DDF1206165E7BFC` | _ENTITY_<?> | ent | - | entity |
| `0x75EDE2B7C4BC2672` | _ENTITY_<?> | ent | - | entity |
| `0x81BB2A5FADF18311` | _ENTITY_<?> | ent | - | entity |
| `0x8AFBFE47C719B4D7` | _ENTITY_<?> | ent | - | entity |
| `0x8F9A393434BD93EF` | _ENTITY_<?> | ent | - | entity |
| `0x90AC4FB7C2836E4D` | _ENTITY_<?> | ent | - | entity |
| `0xB3184092721004CE` | _ENTITY_<?> | ent | - | entity |
| `0xB5E624F346D66A30` | _ENTITY_<?> | ent | - | entity |
| `0xF3E7324A20472DA9` | _ENTITY_<?> | ent | - | entity |
| `0xFA503D9259C7B876` | _ENTITY_<?> | ent | - | entity |
| `0xFB9CDD3093F62E7C` | _ENTITY_PHYSICS_<?> | ent | - | entity |
| `0x06E02A93249AE9DD` | _GET_ENTITY_<?> | ent, ent | i | entity |
| `0x07A22330A969A4B0` | _GET_ENTITY_<?> | ent, i, i | i | entity |
| `0x08B4C7DCDAD55422` | _GET_ENTITY_<?> | ent, i | i | entity |
| `0x0A39FD3BB0CC7794` | _GET_ENTITY_<?> | ent | i | entity |
| `0x0B9CD4714F596CF2` | _GET_ENTITY_<?> | ent, ent | f | entity |
| `0x2DAD857725B788D7` | _GET_ENTITY_<?> | ent | i | entity |
| `0x32B9C4778D77BFAA` | _GET_ENTITY_<?> | ent | ent | entity |
| `0x350ECDB6FA14F4AE` | _GET_ENTITY_<?> | ent | i | entity |
| `0x3585EE0796705488` | _GET_ENTITY_<?> | ent, i | i | entity |
| `0x386EFFA38B75F0DE` | _GET_ENTITY_<?> | ent | i | entity |
| `0x3BFBC0CDD9318DB2` | _GET_ENTITY_<?> | ent | i | entity |
| `0x473BB18D1D7C82E9` | _GET_ENTITY_<?> | ent | i | entity |
| `0x57979A4864FDF531` | _GET_ENTITY_<?> | ent | i | entity |
| `0x588B18CEA936D6EB` | _GET_ENTITY_<?> | ent | i | entity |
| `0x5D24D958058FF276` | _GET_ENTITY_<?> | ent | i | entity |
| `0x6033F30EB6812EBD` | _GET_ENTITY_<?> | ent | i | entity |
| `0x633C38B091D470EE` | _GET_ENTITY_<?> | ent | i | entity |
| `0x78CFC908AAEA8DE0` | _GET_ENTITY_<?> | ent | i | entity |
| `0x7F09F2655807E344` | _GET_ENTITY_<?> | ent, i | i | entity |
| `0x7F9A6E15A1DEBEED` | _GET_ENTITY_<?> | ent, i | vec | entity |
| `0x84E5854E21FEB0E7` | _GET_ENTITY_<?> | ent, i | i | entity |
| `0x8F48D5374B35B565` | _GET_ENTITY_<?> | ent | i | entity |
| `0x918BC0E7BB2C0EA6` | _GET_ENTITY_<?> | ent, f | i | entity |
| `0x9F5C8751A026B099` | _GET_ENTITY_<?> | ent | i | entity |
| `0xB3F771DE11164B26` | _GET_ENTITY_<?> | ent | i | entity |
| `0xB40DF5812D83D419` | _GET_ENTITY_<?> | ent | i | entity |
| `0xBA0B3E22173F9FD0` | _GET_ENTITY_<?> | ent, i | i | entity |
| `0xC422CF44DBFC497F` | _GET_ENTITY_<?> | ent | i | entity |
| `0xC4BEC4FE44FB40C6` | _GET_ENTITY_<?> | ent | vec | entity |
| `0xCE42637BF7010096` | _GET_ENTITY_<?> | ent | i | entity |
| `0xD13F5B71C9A1B7B0` | _GET_ENTITY_<?> | ent, ent | f | entity |
| `0xD336C4798690C1D2` | _GET_ENTITY_<?> | ent, i | i | entity |
| `0xD792AE61AEF08048` | _GET_ENTITY_<?> | ent | i | entity |
| `0xDBA0C219686F9FE8` | _GET_ENTITY_<?> | ent | i | entity |
| `0xE956E86716429496` | _GET_ENTITY_<?> | ent | ent | entity |
| `0xF6EC0E721D91F1EA` | _GET_ENTITY_<?> | ent, ent | i | entity |
| `0xFE05D47DDFE3E5D4` | _GET_ENTITY_<?> | ent | i | entity |
| `0x00536222C13D725E` | _GET_ENTITY_ENGINE_<?> | ent, ent, i, i | i | entity |
| `0x80A59E1951907606` | _GET_ENTITY_LOD_<?> | ent | i | entity |
| `0xA558E927B96DD88C` | _GET_ENTITY_PHYSICS_<?> | ent | f | entity |
| `0x887F389DDD2CD743` | _GET_ENTITY_SEAT_<?> | ent, ent, i, i, i, i | i | entity |
| `0xD53C9847DDA58665` | _GET_ENTITY_WEAPON_<?> | ent, i | i | entity |
| `0x059C049A71EF20F0` | _GET_PED_<?> | h | i | entity |
| `0x277BE279758C4C86` | _GET_PED_<?> | ent | ent | entity |
| `0xAEB48D53CC973E22` | _GET_PED_<?> | ent, i, i | i | entity |
| `0x2479A6CCC3FDE36C` | _GET_PED_WEAPON_<?> | ent | i | entity |
| `0xE50CC3D9642FC865` | _GET_PED_WEAPON_<?> | ent | i | entity |
| `0xCAFC7CEBDD4BECF4` | _PED_FLAG_<?> | ent | - | entity |
| `0x0AFE63CD19E102C4` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x112DDA7969E67998` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x19438C0E76A3F5C0` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x194761E6759EF93A` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x198C46E39DEC3567` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x204CB3441F2E2F57` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x2120C1A1A2CE9F84` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x2203B2465619270D` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x242E33FEE038FB77` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x26DDBE5C164B6E62` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x2A600D742A318BD9` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x3301ED661ADF9363` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x33CEBBB25F6FBF3B` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x38C4A028FEB899A0` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x44A9F41AFDE31DED` | _SET_ENTITY_<?> | ent, ent | - | entity |
| `0x4773360D08FBE3F7` | _SET_ENTITY_<?> | ent, i, f | - | entity |
| `0x47D1C2D7C2382381` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x4A6560C618A11572` | _SET_ENTITY_<?> | ent, vec, i, f, i | - | entity |
| `0x4B19141A09177B76` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x4D5D5F12195FFEEE` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x58B21C715DBFC527` | _SET_ENTITY_<?> | ent, ent | - | entity |
| `0x59133F0C1378BF4F` | _SET_ENTITY_<?> | ent, ent | - | entity |
| `0x5A45C32091206DB5` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x5BEB396E809C3855` | _SET_ENTITY_<?> | ent, ptr, ent | - | entity |
| `0x5F1BAD05D88F4B02` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x6476C36EF626339C` | _SET_ENTITY_<?> | ent, i, i, i | - | entity |
| `0x676986FEB9A66C53` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x6FE4EF4D0BD57244` | _SET_ENTITY_<?> | ent, ent | - | entity |
| `0x7147E84E70E04AF7` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x71510E0E24F643D8` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x7B6D151AC33AA2EA` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x81DAE8386FD92B07` | _SET_ENTITY_<?> | ent, i, i, vec | - | entity |
| `0x828B505A3C543043` | _SET_ENTITY_<?> | ent, i, i | - | entity |
| `0x82DF070BC4BF6B97` | _SET_ENTITY_<?> | ent, i, ent | - | entity |
| `0x8414D42F14B206A7` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x8D895E22CC55EBB1` | _SET_ENTITY_<?> | ent, ent | - | entity |
| `0x945ACBE05BE60650` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x977B4F1DC245AD87` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x9F697509DF5DBD25` | _SET_ENTITY_<?> | ent, vec | - | entity |
| `0xA0C567B69BADE54D` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0xA91FFB6553372997` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0xB814DD7D7D67D47D` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0xBB7010A275BFF591` | _SET_ENTITY_<?> | ent, i, ent | - | entity |
| `0xBE5376C2EC43A6CC` | _SET_ENTITY_<?> | ent, ent | - | entity |
| `0xBEA341AD3E2DBFFF` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0xC04F27725C76C9D0` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0xCA831A2D6C5430B0` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0xD03378EF82AED379` | _SET_ENTITY_<?> | ent, ent | - | entity |
| `0xD2E2C85DC0E3A3EA` | _SET_ENTITY_<?> | ent, ptr, i | - | entity |
| `0xD92FEE40335611E3` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0xDA24B7485219A805` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0xDCBB5EDFAD546A91` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0xE742272164C8B8F5` | _SET_ENTITY_<?> | ent, i, ent | - | entity |
| `0xE949D65FD9A8E239` | _SET_ENTITY_<?> | ent, ent | - | entity |
| `0xECD17734BC92760C` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0xEE259D14CBC7301B` | _SET_ENTITY_<?> | ent, vec, f, f, f, f, f | - | entity |
| `0xF109D710F4ED27E7` | _SET_ENTITY_<?> | ent, i, i | - | entity |
| `0xF3A1FCE55EB613D3` | _SET_ENTITY_<?> | ent, i, i | - | entity |
| `0xF96D675C5F6AC723` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0xFA37CC1E975D99EE` | _SET_ENTITY_<?> | ent, i | - | entity |
| `0x444E2D56C3138C38` | _SET_ENTITY_PHYSICS_<?> | ent, i | - | entity |
| `0x4C1B2FDA9FA72AB4` | _SET_PED_FLAG_<?> | ent, i | - | entity |
| `0xD3DC4A2C27EBE4E7` | _SET_PED_FLAG_<?> | ent, ptr, i | - | entity |
| `0xFF89AC1327885E72` | _SET_PED_FLAG_<?> | ent, ent | - | entity |
| `0x7B825B109C4BF96D` | _WEAPON_FLAG_<?> | ent | - | entity |
| `0x2A7A3A72438480BB` | _ENTITY_<?> | ent | - | fire |
| `0x7D8E439A8AB6C83D` | _ENTITY_<?> | ent | - | fire |
| `0x1717D2008BA47666` | _GET_ENTITY_<?> | ent, i, i | ent | fire |
| `0x2DAFA3BA20273F5A` | _GET_ENTITY_<?> | ent | ent | fire |
| `0x8C2E59018695AB61` | _GET_ENTITY_<?> | ent, i, i | i | fire |
| `0xD02B687D871EB9E6` | _GET_ENTITY_<?> | ent, ent | i | fire |
| `0xEA9F883BDDE03F25` | _GET_PED_<?> | ent | i | fire |
| `0x08659E40A09AAA6C` | _GET_VEHICLE_<?> | ent | i | fire |
| `0x61DEA2C9752A9062` | _SET_ENTITY_<?> | ent, i | - | fire |
| `0xDB504285E131FEF9` | _SET_ENTITY_<?> | ent, f, f | - | fire |
| `0x0E710EB3F36CCAC4` | _SET_ENTITY_HEALTH_<?> | ent, ent | - | fire |
| `0x1F25C3E7BBDD3228` | _SET_PED_<?> | ptr, i | - | fire |
| `0x9E147BC5472B7FB4` | _SET_PED_<?> | ptr, i | - | fire |
| `0xE6402D985973A366` | _SET_PED_<?> | ptr, i | - | fire |
| `0xFF97598CE5A3A2CA` | _SET_PED_<?> | ent, i | - | fire |
| `0x2353393EF86BDFC2` | _SET_PED_WANTED_<?> | ent, i, f | - | fire |
| `0xA3DD97FFE6B3D281` | _SET_PED_WANTED_<?> | ent, i | - | fire |
| `0x110CC45544E1373D` | _ENTITY_<?> | ent | - | hud |
| `0x6C9D7ED984C00D2E` | _SET_PED_<?> | h | - | hud |
| `0x2B84C7B230DC54A4` | _VEHICLE_<?> | ent | - | hud |
| `0x55B7A478431ADA8F` | _ENTITY_<?> | ent | - | inventory |
| `0x3BA6786D32DAC86E` | _GET_VEHICLE_<?> | ent | i | inventory |
| `0xE4281958371DFEEC` | _GET_VEHICLE_<?> | ent | i | inventory |
| `0x35495A6A573B5D01` | _GET_WEAPON_<?> | ent | i | inventory |
| `0x406BB357E4B54984` | _GET_WEAPON_<?> | ent | i | inventory |
| `0x9B10D2F10DC7C11E` | _SET_ENTITY_<?> | ptr, ent | - | inventory |
| `0x6C2584EC05513F56` | _SET_OBJECT_WEAPON_<?> | h | - | inventory |
| `0x9F82522B74A82A30` | _WEAPON_<?> | ent | - | inventory |
| `0x02ABA24F57D5672D` | _ENTITY_<?> | - | - | misc |
| `0x108DEA55A83574A6` | _ENTITY_<?> | ent | - | misc |
| `0x3A650F2D87854D7D` | _ENTITY_<?> | ent | - | misc |
| `0x4099BB3CF947ADCE` | _ENTITY_<?> | ent | - | misc |
| `0x4A67294CC5D220DF` | _ENTITY_<?> | ent | - | misc |
| `0x664F7B66A047DC8C` | _ENTITY_<?> | ent | - | misc |
| `0x6CEAB8DEDA79634D` | _ENTITY_<?> | ent | - | misc |
| `0x769471CF0B53E802` | _ENTITY_<?> | ent | - | misc |
| `0x7BC0BE6506CAE7AA` | _ENTITY_<?> | ent | - | misc |
| `0x9260B80BE1CB2C3A` | _ENTITY_LOD_<?> | ent | - | misc |
| `0x05DB53CE80F94EE6` | _GET_ENTITY_<?> | ent, i | i | misc |
| `0x0966BC4A9F574FC6` | _GET_ENTITY_<?> | ent, i | i | misc |
| `0x262848AD7AC0EF83` | _GET_ENTITY_<?> | ent, i | i | misc |
| `0x4382DFD9B5266CA6` | _GET_ENTITY_<?> | ent, i, f | i | misc |
| `0x50842C300C43409C` | _GET_ENTITY_<?> | ent, vec, vec, ptr, i, i, i | i | misc |
| `0x50B18F26E9C848CF` | _GET_ENTITY_<?> | ent, i, i, i | i | misc |
| `0x5AF525F1D06C8F78` | _GET_ENTITY_<?> | ent, i | i | misc |
| `0x692C9A9B3B0DACE6` | _GET_ENTITY_<?> | ptr, ent | i | misc |
| `0x735F65F2E91F7748` | _GET_ENTITY_<?> | ent, ent | i | misc |
| `0x772D41C89A888352` | _GET_ENTITY_<?> | ent, i, ent | i | misc |
| `0x8322B5196D98C143` | _GET_ENTITY_<?> | ent, i, i | i | misc |
| `0x89DB83537C66BE27` | _GET_ENTITY_<?> | ent, vec, ?, ?, ?, ?, ?, vec | i | misc |
| `0x96C24F740576EE02` | _GET_ENTITY_<?> | ptr, ent, i, ent | i | misc |
| `0xB385BE27CFC70B7A` | _GET_ENTITY_<?> | ent, i, i | i | misc |
| `0xBBBABB267446647A` | _GET_ENTITY_<?> | ent, i | i | misc |
| `0xCFC87BA6400A3F2D` | _GET_ENTITY_<?> | ptr, ent | i | misc |
| `0xD0487A38CFFAC0C9` | _GET_ENTITY_<?> | ent, vec, f, f, i, f, f, f, i, ent, f, f, f, f | i | misc |
| `0xD5FD8059A5ADD7F7` | _GET_ENTITY_<?> | ent | i | misc |
| `0xDFBDBA6EC647BCFA` | _GET_ENTITY_<?> | ent, i | i | misc |
| `0xF0458EDECC7DE566` | _GET_ENTITY_<?> | ent, i, i | ent | misc |
| `0xFAEE8DE190FD4A1A` | _GET_ENTITY_<?> | ent | i | misc |
| `0x191D55E268D66BAE` | _GET_ENTITY_LOD_<?> | ent | i | misc |
| `0x1C176B256983924E` | _GET_ENTITY_LOD_<?> | ent, i, ent | i | misc |
| `0x5DC1ECAACB63CB15` | _GET_ENTITY_RELATIONSHIP_<?> | ent | i | misc |
| `0xDF2317713B018019` | _GET_ENTITY_RELATIONSHIP_<?> | ent, i | i | misc |
| `0x7753CBBD1F06EB8C` | _GET_OBJECT_<?> | h, ?, i | i | misc |
| `0x02A538AE86A73FC5` | _GET_PED_<?> | ptr, i | i | misc |
| `0x15FA506FF1BA23FF` | _GET_PED_<?> | ent, i, ent, i | i | misc |
| `0x1A48DC6DBBEB4543` | _GET_PED_<?> | ptr, ent, ?, ?, ?, i, i, i, ent | i | misc |
| `0x1AF16A33F5E8CA9A` | _GET_PED_<?> | ptr, ent, ent | i | misc |
| `0x1DF6322485C715F2` | _GET_PED_<?> | ent, i, ent, i | i | misc |
| `0x2169896E21509C68` | _GET_PED_<?> | ent | i | misc |
| `0x32F9620FEFF5CD24` | _GET_PED_<?> | h | i | misc |
| `0x6A0BD979BF17687F` | _GET_PED_<?> | h | i | misc |
| `0x7D0EAC92549AC8DD` | _GET_PED_<?> | h | i | misc |
| `0x96B4308CDB2AFE46` | _GET_PED_<?> | h | vec | misc |
| `0x9C2D28FB1F9C1F71` | _GET_PED_<?> | ptr, h | i | misc |
| `0xCBB3608EE82081CE` | _GET_PED_<?> | ent | i | misc |
| `0xDD2D3F7F25C4288A` | _GET_PED_<?> | h | i | misc |
| `0xE88811CD02DE54CE` | _GET_PED_<?> | ptr, h | i | misc |
| `0xF4500707E601A433` | _GET_PED_<?> | ptr, i, ent | i | misc |
| `0x6616897E9C93C20C` | _GET_PED_HEALTH_<?> | ptr, ptr, i | i | misc |
| `0x1747ECB9021335F9` | _GET_PED_TASK_<?> | ptr, ent | i | misc |
| `0xCEB14B6206CCE4C5` | _GET_PED_TASK_<?> | ent | i | misc |
| `0x9AB9EA8A6F0865EC` | _GET_PED_WANTED_<?> | ent | i | misc |
| `0x22EEEF23623D1351` | _GET_WEAPON_<?> | ent | ent | misc |
| `0x3F58ACB10483A19D` | _GET_WEAPON_<?> | ent, vec, vec | i | misc |
| `0x54AFC416209EDBEC` | _GET_WEAPON_<?> | ent | i | misc |
| `0xF5DC24FD0C884394` | _GET_WEAPON_<?> | ent, ptr, ent | i | misc |
| `0x067B9E561DF371FB` | _PED_<?> | ent | - | misc |
| `0x3D5E3D9C92683648` | _PED_<?> | ent | - | misc |
| `0x418326E5C44A0CB2` | _PED_<?> | ent | - | misc |
| `0x1B177E3B8759EB29` | _PED_RELATIONSHIP_<?> | ent | - | misc |
| `0x5637C66490F80792` | _PED_RELATIONSHIP_<?> | ent | - | misc |
| `0x03281C279D719709` | _SET_ENTITY_<?> | ent, i | - | misc |
| `0x07F7AC553636FE1F` | _SET_ENTITY_<?> | ptr, ent, b | - | misc |
| `0x1490BD4CB4A1F498` | _SET_ENTITY_<?> | ent, ent, ptr, ptr, i, i, i | - | misc |
| `0x1DB5772CAD83C547` | _SET_ENTITY_<?> | ent, ent | - | misc |
| `0x26641DC33E7A3E2C` | _SET_ENTITY_<?> | ent, i | - | misc |
| `0x3416604EA3AAF407` | _SET_ENTITY_<?> | ptr, i, i, ent, i | - | misc |
| `0x48A2E72C85A0662A` | _SET_ENTITY_<?> | ptr, ent, i | - | misc |
| `0x65F45909812A5248` | _SET_ENTITY_<?> | ptr, ent | - | misc |
| `0x73AF5F856B551240` | _SET_ENTITY_<?> | ent, ?, ?, ?, f, f | - | misc |
| `0x86F7B27E53A30C34` | _SET_ENTITY_<?> | ent, i | - | misc |
| `0x9FBD092A5F0B2ED2` | _SET_ENTITY_<?> | ent, i | - | misc |
| `0xB565357909C05D62` | _SET_ENTITY_<?> | ent, i | - | misc |
| `0xC8F5969A8EA2F52B` | _SET_ENTITY_<?> | ent, i | - | misc |
| `0xC98DB4FF5D1D01DF` | _SET_ENTITY_<?> | ent, ptr, i | - | misc |
| `0xD33A36F05720C2D7` | _SET_ENTITY_<?> | ptr, ent, i | - | misc |
| `0xE2CCA3D98906D13D` | _SET_ENTITY_<?> | ptr, ent | - | misc |
| `0xF656890D1D777DA0` | _SET_ENTITY_<?> | ent, i | - | misc |
| `0xF8D32A3691B174F6` | _SET_ENTITY_<?> | ptr, ent, ?, i | - | misc |
| `0xFB52909D66F4178B` | _SET_ENTITY_<?> | ent, i | - | misc |
| `0x448FEFF7E78952C7` | _SET_ENTITY_LOD_<?> | ent, f | - | misc |
| `0xB89B3E498232E254` | _SET_ENTITY_LOD_<?> | ent, i | - | misc |
| `0x8E362010C40045F2` | _SET_ENTITY_RELATIONSHIP_<?> | ent, i | - | misc |
| `0x1201450B0E4B25BA` | _SET_OBJECT_<?> | ent, ent | - | misc |
| `0x034AA91DFBAF133D` | _SET_PED_<?> | ent, ptr, ent | - | misc |
| `0x074EB246A5DC4D0B` | _SET_PED_<?> | ptr, h | - | misc |
| `0x080FFE81EDA3499E` | _SET_PED_<?> | ptr, i | - | misc |
| `0x0D26F145E9363803` | _SET_PED_<?> | ptr, ent | - | misc |
| `0x18C604751D80CE34` | _SET_PED_<?> | ent, i, i | - | misc |
| `0x214712413F4F66B0` | _SET_PED_<?> | ptr, ent | - | misc |
| `0x765C023CFD68C8C9` | _SET_PED_<?> | ptr, i | - | misc |
| `0x7A04DDFF3F92707F` | _SET_PED_<?> | ptr, i, i | - | misc |
| `0x805795B80008F164` | _SET_PED_<?> | ent, i | - | misc |
| `0x89DBDF4C7826D5EE` | _SET_PED_<?> | ptr, i | - | misc |
| `0x98681D8AAD9781C2` | _SET_PED_<?> | ptr, i | - | misc |
| `0xA69A47FF7FACE4E7` | _SET_PED_<?> | ent, i | - | misc |
| `0xAC4B7EBCA298778F` | _SET_PED_<?> | h | - | misc |
| `0xB08642659114809D` | _SET_PED_<?> | ptr, i, i | - | misc |
| `0xBB220F6518A9D70E` | _SET_PED_<?> | ent, i, ent, i, i, i, f, i | - | misc |
| `0xFC2FB742A0E6A6F3` | _SET_PED_<?> | ptr, i | - | misc |
| `0xE62D59A309DD7787` | _SET_PED_LOOK_<?> | ptr, i, i, i, i | - | misc |
| `0x765EEACC6CBCDD50` | _SET_PED_RELATIONSHIP_<?> | ent, i, ent | - | misc |
| `0x86C2F731EA528E4D` | _SET_PED_RELATIONSHIP_<?> | ent, i, ent | - | misc |
| `0xA5A37B524A8B714E` | _SET_PED_RELATIONSHIP_<?> | ent, i, ent | - | misc |
| `0xD2E370F78B14A944` | _SET_PED_RELATIONSHIP_<?> | ent, i, vec | - | misc |
| `0x2CCF466CEB1A1080` | _SET_PED_SEAT_<?> | ptr, i | - | misc |
| `0x33332A5EA41F82F3` | _SET_PED_TASK_<?> | h | - | misc |
| `0xF617195306751EC8` | _SET_PED_WANTED_<?> | ent, i, i | - | misc |
| `0x031736BF9126F80D` | _SET_WEAPON_<?> | ent, i, i | - | misc |
| `0xB333AB9E28861EC7` | _SET_WEAPON_<?> | ent, i | - | misc |
| `0xDC34AEAED0861330` | _SET_WEAPON_<?> | ent, ent | - | misc |
| `0x201C89D2F95C87FB` | _VEHICLE_<?> | ent | - | misc |
| `0x5A5DB0DB968C7379` | _VEHICLE_<?> | ent | - | misc |
| `0xCF5F787E2ABF6876` | _WEAPON_<?> | ent | - | misc |
| `0x0FFFD09603F21411` | _ENTITY_<?> | ent | - | network |
| `0x86172DA55B3ACE36` | _ENTITY_<?> | ent | - | object |
| `0xE46A622DC81984BA` | _ENTITY_<?> | ent | - | object |
| `0x1BBAD5B14554E7F0` | _GET_ENTITY_<?> | ent, i | f | object |
| `0x1E2C169EA3892D5A` | _GET_ENTITY_<?> | ent, i | i | object |
| `0x2E1C42EE7BB4BCA2` | _GET_ENTITY_<?> | ent, i | f | object |
| `0x36281907A619C964` | _GET_ENTITY_<?> | ent, i | i | object |
| `0x3667B44F0B027E92` | _GET_ENTITY_<?> | ent, i | f | object |
| `0x6289CDECA0F87635` | _GET_ENTITY_<?> | ent, i | i | object |
| `0xC7AE675388554FF1` | _GET_ENTITY_<?> | ent, i | i | object |
| `0xCDAED99FBCB2B2F2` | _GET_ENTITY_<?> | ent, i | f | object |
| `0xF7ADED1969731342` | _GET_ENTITY_<?> | ent, i | f | object |
| `0x1A909A105245CF7D` | _SET_ENTITY_<?> | ent, i | - | object |
| `0x2DE77B7763A8DBB0` | _SET_ENTITY_<?> | ent, i, f | - | object |
| `0x5C99C16D0BAD88EF` | _SET_ENTITY_<?> | ent, i | - | object |
| `0xD83F573FD2C90F1C` | _SET_ENTITY_<?> | ent, i, f | - | object |
| `0xE0D1FF3D2AB4AA5C` | _SET_ENTITY_<?> | ent, i, f | - | object |
| `0xF5D69687CA910266` | _SET_ENTITY_<?> | ent, i, f | - | object |
| `0xF9576EEE796A546A` | _SET_ENTITY_<?> | ent, i | - | object |
| `0x40BAB5B3BF4A5426` | _SET_ENTITY_PHYSICS_<?> | ent, i, i | - | object |
| `0x4EC4A0C4EDAF53C4` | _SET_OBJECT_<?> | ent, i, f | - | object |
| `0xCF8DF71A16CBEA4C` | _ENTITY_<?> | - | - | ped |
| `0x22214561CB1D710E` | _ENTITY_SEAT_<?> | ent | - | ped |
| `0x6A3DF5ED54C0F230` | _GET_ENTITY_<?> | ent, ent | i | ped |
| `0x1A1EA23ED253F291` | _GET_ENTITY_SEAT_<?> | ent, ent | vec | ped |
| `0x03660B6150CC4169` | _GET_PED_<?> | ent, i, ?, i, i | i | ped |
| `0x03F6C255F1B3A65F` | _GET_PED_<?> | ent | i | ped |
| `0x047A20AA90AD25A6` | _GET_PED_<?> | ent, i | i | ped |
| `0x060CE1CFB5EC3AE0` | _GET_PED_<?> | ent | ent | ped |
| `0x07451A88ADFCFC70` | _GET_PED_<?> | ent, i, i | i | ped |
| `0x086F818A033CB95F` | _GET_PED_<?> | ent | f | ped |
| `0x0D0B08D30A857C71` | _GET_PED_<?> | ent | f | ped |
| `0x0D705C30D6E46F42` | _GET_PED_<?> | ptr, ent, ?, i | i | ped |
| `0x103436A0113B31BA` | _GET_PED_<?> | ent, i | i | ped |
| `0x10D1FB2EFD7EC52E` | _GET_PED_<?> | ent, i | i | ped |
| `0x14F8F79AA4FE3262` | _GET_PED_<?> | ent | f | ped |
| `0x181FBBDEB92ED425` | _GET_PED_<?> | h | i | ped |
| `0x184592ADA7D46AFB` | _GET_PED_<?> | ent, ent | i | ped |
| `0x1B308158B82E9C5D` | _GET_PED_<?> | ent, i | i | ped |
| `0x20FE5344A5BD5052` | _GET_PED_<?> | ent | i | ped |
| `0x21657BA953693A3B` | _GET_PED_<?> | ptr, ent | i | ped |
| `0x21C0E8FEBFE08354` | _GET_PED_<?> | ent | i | ped |
| `0x220A0FCDC8825C4C` | _GET_PED_<?> | ent, i, ?, i | i | ped |
| `0x2242CB248FB41555` | _GET_PED_<?> | ent | i | ped |
| `0x239BA7AE13BF1BFB` | _GET_PED_<?> | ent | f | ped |
| `0x23E1FA79050558B9` | _GET_PED_<?> | h | vec | ped |
| `0x25561F473062A7F5` | _GET_PED_<?> | ent, i | i | ped |
| `0x28911C5889C05756` | _GET_PED_<?> | ent | f | ped |
| `0x2AD891B27C2BC0F0` | _GET_PED_<?> | ent, i | i | ped |
| `0x2BFDD4D201674F42` | _GET_PED_<?> | ent | i | ped |
| `0x2F6EB4591092CCC0` | _GET_PED_<?> | ent | i | ped |
| `0x379EC409C764E2E7` | _GET_PED_<?> | ent | i | ped |
| `0x3807D83E3CB68889` | _GET_PED_<?> | ent, i | i | ped |
| `0x3FC6097E26843D85` | _GET_PED_<?> | ent, ent, i, i | i | ped |
| `0x421D6E6469061F64` | _GET_PED_<?> | ent, ent | i | ped |
| `0x42FC214F767259A1` | _GET_PED_<?> | ent | f | ped |
| `0x439346CDFF90167A` | _GET_PED_<?> | ent, i | i | ped |
| `0x445E49C55E96BD9E` | _GET_PED_<?> | ent, vec | i | ped |
| `0x44BEF7812CAA1D0E` | _GET_PED_<?> | ent | i | ped |
| `0x4983A0AA5394A213` | _GET_PED_<?> | ent | i | ped |
| `0x4A3021953243129D` | _GET_PED_<?> | ent | i | ped |
| `0x4B0F7F64F0F68A14` | _GET_PED_<?> | ent | i | ped |
| `0x4C68AA237855126A` | _GET_PED_<?> | ent | f | ped |
| `0x4DDFB6DC7BD01457` | _GET_PED_<?> | ent, i | i | ped |
| `0x5026F2526045E63E` | _GET_PED_<?> | ent | i | ped |
| `0x516A49E480F6F6A7` | _GET_PED_<?> | ent, i | i | ped |
| `0x5342057DE5A227FD` | _GET_PED_<?> | ent, i | i | ped |
| `0x55F58B62FE399A9B` | _GET_PED_<?> | ent, i | i | ped |
| `0x57EBCFE1329660B8` | _GET_PED_<?> | ent | i | ped |
| `0x5F561C8939A0B416` | _GET_PED_<?> | ent, i | f | ped |
| `0x6048892F1BEB51B4` | _GET_PED_<?> | ent | i | ped |
| `0x62F1DE37E51C3AF3` | _GET_PED_<?> | ent, i | i | ped |
| `0x63864FBF4E83982E` | _GET_PED_<?> | ent, i | i | ped |
| `0x6428F39CE8F198F5` | _GET_PED_<?> | ent, i | i | ped |
| `0x65E43BCA5614451F` | _GET_PED_<?> | ent | i | ped |
| `0x6816C417B7191100` | _GET_PED_<?> | ent, i | i | ped |
| `0x697685707DB9A009` | _GET_PED_<?> | ent | vec | ped |
| `0x69E888B9B88DD7CB` | _GET_PED_<?> | ent, i | f | ped |
| `0x6B0928717A6B6325` | _GET_PED_<?> | ent | i | ped |
| `0x700BCB9543335057` | _GET_PED_<?> | ent, ent, ent, i | i | ped |
| `0x705DA09365327E60` | _GET_PED_<?> | ent | i | ped |
| `0x70B3CB8CB7AB82B1` | _GET_PED_<?> | ent, i, i | i | ped |
| `0x71047516D733B7C2` | _GET_PED_<?> | ent, i | i | ped |
| `0x722A762503ED00B8` | _GET_PED_<?> | ent, i | i | ped |
| `0x73E621B80D6D9247` | _GET_PED_<?> | ent | vec | ped |
| `0x80307B0A1C8EFD21` | _GET_PED_<?> | ent, i | i | ped |
| `0x8056C6514B649B62` | _GET_PED_<?> | ent | i | ped |
| `0x809AA2B646E54C41` | _GET_PED_<?> | ent | i | ped |
| `0x80B98DC511564F4E` | _GET_PED_<?> | ent, i | i | ped |
| `0x8822848B713C385E` | _GET_PED_<?> | ptr, ptr, i | i | ped |
| `0x895DCFB4698674C9` | _GET_PED_<?> | ptr, ptr, i | i | ped |
| `0x8D4CF3094A393F5F` | _GET_PED_<?> | ent | i | ped |
| `0x8DB981B67C2A6B29` | _GET_PED_<?> | ent, i, i | i | ped |
| `0x8E6BEA54E2E4BB72` | _GET_PED_<?> | ent | i | ped |
| `0x8E92571EF628502C` | _GET_PED_<?> | ent, i | i | ped |
| `0x8E9AFE80626AEE27` | _GET_PED_<?> | ent, i, ent, i, i, i | i | ped |
| `0x98D2B14C164B654D` | _GET_PED_<?> | ent, i | i | ped |
| `0x9F5C423BCDBE8347` | _GET_PED_<?> | ent, i | i | ped |
| `0x9FB305D8317CB29F` | _GET_PED_<?> | ent | i | ped |
| `0xA037B6BDB9712179` | _GET_PED_<?> | ent, i | i | ped |
| `0xA1619DB3AB5B9C6B` | _GET_PED_<?> | ent, i | i | ped |
| `0xA5A0127C4208D043` | _GET_PED_<?> | ent, i | i | ped |
| `0xAB7822DC01A10F2D` | _GET_PED_<?> | ent, ent | i | ped |
| `0xABF64623D443A26C` | _GET_PED_<?> | ent | i | ped |
| `0xB35BDC5ED8786CF9` | _GET_PED_<?> | ent | i | ped |
| `0xB91B80B6976DC1F1` | _GET_PED_<?> | ent | f | ped |
| `0xB9548C32BD16DC09` | _GET_PED_<?> | ptr, ptr, i | i | ped |
| `0xBB2C8FCDBC316DF1` | _GET_PED_<?> | ent, ?, ?, i | vec | ped |
| `0xBC408BA01CA9B0AA` | _GET_PED_<?> | ent | i | ped |
| `0xC70D608404473FE8` | _GET_PED_<?> | ent | i | ped |
| `0xC876053467457493` | _GET_PED_<?> | ptr, ent | i | ped |
| `0xCA018921C3D2107A` | _GET_PED_<?> | ent | i | ped |
| `0xCDD971810F05C6DB` | _GET_PED_<?> | ent | i | ped |
| `0xD02624B2F79FC723` | _GET_PED_<?> | ent | i | ped |
| `0xD0524070845C8EA8` | _GET_PED_<?> | ent, i, ent | i | ped |
| `0xD2089D29DD0ED348` | _GET_PED_<?> | ent | i | ped |
| `0xD3772573BB676DDD` | _GET_PED_<?> | h | f | ped |
| `0xD694CD2B5ED980B4` | _GET_PED_<?> | ent | i | ped |
| `0xD90C8057DCE6B7D1` | _GET_PED_<?> | ent | i | ped |
| `0xD9AFB32292EBFD3B` | _GET_PED_<?> | ent | i | ped |
| `0xD9B76CBFB7A7D4EB` | _GET_PED_<?> | ent | i | ped |
| `0xE69C8C59E50E965F` | _GET_PED_<?> | ent, ent | i | ped |
| `0xE87223F8BC3B8547` | _GET_PED_<?> | ptr, ent | i | ped |
| `0xE8C86614412E22BD` | _GET_PED_<?> | ent, i | i | ped |
| `0xE8D8030504D180D3` | _GET_PED_<?> | ent, vec | i | ped |
| `0xE986E78B94B9F40F` | _GET_PED_<?> | ent | i | ped |
| `0xE9FD50E9639E69CC` | _GET_PED_<?> | ent | f | ped |
| `0xEA1AD4B9D17F9CB9` | _GET_PED_<?> | ent | i | ped |
| `0xEA39920003C072AF` | _GET_PED_<?> | ent, i | i | ped |
| `0xEB9DFBFC193F747E` | _GET_PED_<?> | ent, ent | i | ped |
| `0xEC17EE9CC45CD0F3` | _GET_PED_<?> | ent, ptr, i | i | ped |
| `0xEC62D94C3159124C` | _GET_PED_<?> | ent, ent | i | ped |
| `0xEF6490AA6C162BBA` | _GET_PED_<?> | ent, i | i | ped |
| `0xF2068B9D18FB0D3D` | _GET_PED_<?> | ent, i | i | ped |
| `0xF5F81D30CBD8EC18` | _GET_PED_<?> | ent, i | f | ped |
| `0xFA97E4101A5D2F1E` | _GET_PED_<?> | ent, ent | i | ped |
| `0xFD2A24DE2B008690` | _GET_PED_<?> | ent | i | ped |
| `0xFDAB495C21F6C315` | _GET_PED_<?> | ent, i, f | i | ped |
| `0xFEFB9B03C69ACE9A` | _GET_PED_<?> | ent | i | ped |
| `0xBF2AA3CD5056E70C` | _GET_PED_COMBAT_<?> | ent | i | ped |
| `0x0A6AED2813CDC146` | _GET_PED_HEALTH_<?> | ent | i | ped |
| `0x115D54F1C14FDA93` | _GET_PED_HEALTH_<?> | ptr, ent | i | ped |
| `0x4526E32722845699` | _GET_PED_HEALTH_<?> | ent, ent, i | i | ped |
| `0xCE9DC6B2D62696E0` | _GET_PED_HEALTH_<?> | ent | i | ped |
| `0xD7A983AE08CAD2D6` | _GET_PED_HEALTH_<?> | ent | i | ped |
| `0xF377EDDFD1720842` | _GET_PED_HEALTH_<?> | ent, i | f | ped |
| `0xF70DA920004908BA` | _GET_PED_HEALTH_<?> | ent | i | ped |
| `0x165C0B56704F11C7` | _GET_PED_RAGDOLL_<?> | ent, i | i | ped |
| `0xDD4463DDB0170BA1` | _GET_PED_RAGDOLL_<?> | ent | i | ped |
| `0xE635BEA1F614CD7F` | _GET_PED_RAGDOLL_<?> | ent | i | ped |
| `0xBE80DABA3149E5B4` | _GET_PED_SEAT_<?> | ent, ent | i | ped |
| `0x0743EC0CBF36EAA5` | _GET_PED_TASK_<?> | ent | i | ped |
| `0x15E6BC7F1F299128` | _GET_PED_TASK_<?> | ent | i | ped |
| `0x2C947385734B6018` | _GET_PED_TASK_<?> | ent, i | i | ped |
| `0x6261B91049114534` | _GET_PED_TASK_<?> | ent, b | i | ped |
| `0x759F299DA10575C2` | _GET_PED_TASK_<?> | ent, i | i | ped |
| `0x85BB783A449A3082` | _GET_PED_TASK_<?> | ent, ent, i | i | ped |
| `0xCBF4A825090C5505` | _GET_PED_TASK_<?> | ent | i | ped |
| `0x97C581BE878EAE8C` | _GET_VEHICLE_<?> | ent, i | i | ped |
| `0xAC4B03AA1BBE659C` | _GET_VEHICLE_<?> | ent | i | ped |
| `0xD41444646B7800A2` | _GET_VEHICLE_<?> | ent, i | i | ped |
| `0x6CAB093019D8AB2F` | _GET_VEHICLE_SEAT_<?> | ent | i | ped |
| `0xC66E5C39D8F38065` | _GET_VEHICLE_SEAT_<?> | ptr, ptr, i, i, i, i, i, ptr, i | i | ped |
| `0xCE912BD152B1B563` | _GET_WEAPON_<?> | ent, i | i | ped |
| `0x00D2F92BE706DCA6` | _PED_<?> | ent | - | ped |
| `0x07956039D15A7F34` | _PED_<?> | ent | - | ped |
| `0x08584BD1E6D5028F` | _PED_<?> | ent | - | ped |
| `0x0CB02CC860BE597F` | _PED_<?> | ent | - | ped |
| `0x10128FD6A87EE4A5` | _PED_<?> | ent | - | ped |
| `0x11F9F41C1A1C8E20` | _PED_<?> | ent | - | ped |
| `0x150500A642E44E63` | _PED_<?> | ent | - | ped |
| `0x1634B203627201D2` | _PED_<?> | ent | - | ped |
| `0x17E214FB5D7EA2AD` | _PED_<?> | ent | - | ped |
| `0x210599E39B0BDC4B` | _PED_<?> | ent | - | ped |
| `0x213B0A1D34B279B2` | _PED_<?> | ent | - | ped |
| `0x25AB50A437E9F166` | _PED_<?> | ent | - | ped |
| `0x2DBA2FFFBC28D8D8` | _PED_<?> | ent | - | ped |
| `0x36BEC24606253710` | _PED_<?> | ent | - | ped |
| `0x3AC3AA15CAAC2F42` | _PED_<?> | ent | - | ped |
| `0x3F2BDF2ECE34FAD6` | _PED_<?> | ent | - | ped |
| `0x44AA727631184CF8` | _PED_<?> | ent | - | ped |
| `0x45B71D2E50847A12` | _PED_<?> | ent | - | ped |
| `0x604D19A4CFF22B27` | _PED_<?> | ent | - | ped |
| `0x6210BAEAC5E57E0E` | _PED_<?> | ent | - | ped |
| `0x645D354421E46E97` | _PED_<?> | ent | - | ped |
| `0x67CE305FCA5A9DD2` | _PED_<?> | ent | - | ped |
| `0x67DFC8F39FF4422D` | _PED_<?> | ent | - | ped |
| `0x6D678B0C53CF4581` | _PED_<?> | ent | - | ped |
| `0x6D7347397E589D74` | _PED_<?> | ent | - | ped |
| `0x727BF12A5A3630B2` | _PED_<?> | ent | - | ped |
| `0x72E02A6409A77DFF` | _PED_<?> | ent | - | ped |
| `0x76C62781469099DD` | _PED_<?> | ent | - | ped |
| `0x966C42A658E1B4E8` | _PED_<?> | ent | - | ped |
| `0xA61F8F084BE6748A` | _PED_<?> | ent | - | ped |
| `0xA87E58867CC7A463` | _PED_<?> | ent | - | ped |
| `0xAB23D30A68850FA4` | _PED_<?> | ent | - | ped |
| `0xB5420FA979ACD641` | _PED_<?> | ent | - | ped |
| `0xBE805B0AA4322FE8` | _PED_<?> | ent | - | ped |
| `0xC3552586DCA41B1C` | _PED_<?> | ent | - | ped |
| `0xCFD4D778F92C407C` | _PED_<?> | ent | - | ped |
| `0xD26887942AEDDDC6` | _PED_<?> | ent | - | ped |
| `0xD7FEAF17C2AFD118` | _PED_<?> | ent | - | ped |
| `0xDFF0F2C237224174` | _PED_<?> | ent | - | ped |
| `0xE15FC0E50D632A34` | _PED_<?> | ent | - | ped |
| `0xEB0E902B3EDC3D5C` | _PED_<?> | ent | - | ped |
| `0xF035151831499B64` | _PED_<?> | ent | - | ped |
| `0xF14EF1058EFF53D6` | _PED_<?> | ent | - | ped |
| `0xF9F92877E2DC2C08` | _PED_<?> | ent | - | ped |
| `0xFD9C071918446FC4` | _PED_<?> | ent | - | ped |
| `0x2B125D88CA7D6825` | _PED_ANIM_<?> | ent | - | ped |
| `0x93CA7214A2F6FBF2` | _PED_ANIM_<?> | ent | - | ped |
| `0x82DFA1E171C31EAE` | _PED_COMBAT_<?> | ent | - | ped |
| `0x879D40B162C2AFA6` | _PED_COMBAT_<?> | ent | - | ped |
| `0x48726646BBCF10AC` | _PED_FLAG_<?> | ent | - | ped |
| `0xB1F8CF64CD9B6CBB` | _PED_FLAG_<?> | ent | - | ped |
| `0xF83F8C7E731618B1` | _PED_FLAG_<?> | ent | - | ped |
| `0x4E2FDF60E29312C1` | _PED_HEALTH_<?> | ent | - | ped |
| `0x54D7E080B8E64ED9` | _PED_HEALTH_<?> | ent | - | ped |
| `0x5D6B73FD4A1FFE7F` | _PED_HEALTH_<?> | ent | - | ped |
| `0x7407071E26401238` | _PED_HEALTH_<?> | ent | - | ped |
| `0x75136DAA2702537E` | _PED_HEALTH_<?> | ent | - | ped |
| `0x82BB5D1CB8C31D00` | _PED_HEALTH_<?> | ent | - | ped |
| `0xB81803F7C1D71069` | _PED_HEALTH_<?> | ent | - | ped |
| `0xBF02DDDA499ADDB5` | _PED_HEALTH_<?> | ent | - | ped |
| `0xDAF07979EB8FCFB3` | _PED_HEALTH_<?> | ent | - | ped |
| `0x13B739484ECAD9A9` | _PED_SEAT_<?> | ent | - | ped |
| `0x6652173C0D388D13` | _PED_TASK_<?> | ent | - | ped |
| `0x1E4CF9F600CCF782` | _SET_ENTITY_<?> | ptr, ent | - | ped |
| `0x89076BDD80270C41` | _SET_ENTITY_<?> | ptr, ent, f, f, f, f, f, f, f, vec, f, ?, i | - | ped |
| `0x00B9ADCF9CDA1D8F` | _SET_PED_<?> | ent, i | - | ped |
| `0x0309AB028BDB9FDC` | _SET_PED_<?> | ent, i | - | ped |
| `0x0B0B2E48F90A640D` | _SET_PED_<?> | ent, i | - | ped |
| `0x0CFD5B7FA2B4C3AC` | _SET_PED_<?> | ent, i | - | ped |
| `0x0F03683D848CC760` | _SET_PED_<?> | ent, i | - | ped |
| `0x12D28EC456982957` | _SET_PED_<?> | ent, i | - | ped |
| `0x13066B13F0A0EA11` | _SET_PED_<?> | ent, i | - | ped |
| `0x134DBE063DED7CF7` | _SET_PED_<?> | ent, i | - | ped |
| `0x13CB5954F167AFCE` | _SET_PED_<?> | ent, i, ptr, ptr, f | - | ped |
| `0x14D76F7A8AFEFF04` | _SET_PED_<?> | ent, i | - | ped |
| `0x192B8E7233431AB2` | _SET_PED_<?> | ent, i | - | ped |
| `0x1DE2344762D1AE35` | _SET_PED_<?> | ptr, ptr, i | - | ped |
| `0x1E9DC3DD4AF70C88` | _SET_PED_<?> | ent, i, i, i | - | ped |
| `0x1EA21DD31BB8EA95` | _SET_PED_<?> | ent, i, i, i | - | ped |
| `0x20C9AE54C0C7B553` | _SET_PED_<?> | h | - | ped |
| `0x220270C5B0DFC3A8` | _SET_PED_<?> | ent, i | - | ped |
| `0x2753BEA2BB08AA07` | _SET_PED_<?> | ent, i | - | ped |
| `0x295DD86469A6A4C9` | _SET_PED_<?> | ent, i | - | ped |
| `0x29EE980A60D27C04` | _SET_PED_<?> | ent, ent | - | ped |
| `0x2A14D691EE772826` | _SET_PED_<?> | ent, i | - | ped |
| `0x2BDC2796D016ECAD` | _SET_PED_<?> | ent, i | - | ped |
| `0x2C5522121E4C41F8` | _SET_PED_<?> | ent, i | - | ped |
| `0x302FF9A2AA99315B` | _SET_PED_<?> | ent, i | - | ped |
| `0x30C33E1C061B4932` | _SET_PED_<?> | ent, i, i | - | ped |
| `0x344739AAF8F29535` | _SET_PED_<?> | ent, i | - | ped |
| `0x382010F8E2E729CB` | _SET_PED_<?> | ent, i | - | ped |
| `0x4370DDF79A0D1F61` | _SET_PED_<?> | ent, ent | - | ped |
| `0x45E5B9B501DFA9A8` | _SET_PED_<?> | ent, ent | - | ped |
| `0x485DD97F8E207DDE` | _SET_PED_<?> | ent, i | - | ped |
| `0x4ADBA08B32C26691` | _SET_PED_<?> | ent, i | - | ped |
| `0x4B847FD75D0C01AA` | _SET_PED_<?> | ent, i | - | ped |
| `0x4BAA8037E4C3064B` | _SET_PED_<?> | ent, ?, i | - | ped |
| `0x4D29D2CF663C93A0` | _SET_PED_<?> | ent, i | - | ped |
| `0x5002B783FE5F3AED` | _SET_PED_<?> | ent, i | - | ped |
| `0x5024FE6DF99FBFD5` | _SET_PED_<?> | ent, f | - | ped |
| `0x5117488EEC420EA9` | _SET_PED_<?> | ent, i | - | ped |
| `0x516322E6F37A93FD` | _SET_PED_<?> | ent, i | - | ped |
| `0x5360C148C87FE2BC` | _SET_PED_<?> | ent, ent, ptr, ent | - | ped |
| `0x575318448FBD32EA` | _SET_PED_<?> | ent, i | - | ped |
| `0x582CE5FAC780410F` | _SET_PED_<?> | ent, vec, f, i, i | - | ped |
| `0x5885467E66E0494D` | _SET_PED_<?> | ent, b | - | ped |
| `0x59791CA11BEAE9E6` | _SET_PED_<?> | ent, i, i | - | ped |
| `0x5A3D1D7221172CF5` | _SET_PED_<?> | ent, i, i | - | ped |
| `0x5B0D5C1759968CEC` | _SET_PED_<?> | ent, i | - | ped |
| `0x6445CE99F491AAEC` | _SET_PED_<?> | ent, vec, f, f, f | - | ped |
| `0x66E4AFB22913D6D9` | _SET_PED_<?> | ent, i | - | ped |
| `0x68915BF02FAFDE5E` | _SET_PED_<?> | ent, i, i | - | ped |
| `0x6A46AA81E4012DFB` | _SET_PED_<?> | ent, i | - | ped |
| `0x6D1F986F8011C5A2` | _SET_PED_<?> | ent, i | - | ped |
| `0x79532B92071E7FE2` | _SET_PED_<?> | ent, i | - | ped |
| `0x7E61DEB7D20A1709` | _SET_PED_<?> | ent, i | - | ped |
| `0x8260873322470EBB` | _SET_PED_<?> | ent, i | - | ped |
| `0x8453F121B238CB53` | _SET_PED_<?> | ent, ent | - | ped |
| `0x84A34B66F4F04D1E` | _SET_PED_<?> | ent, i | - | ped |
| `0x85733301156C236F` | _SET_PED_<?> | ent, i, i | - | ped |
| `0x86791FDDB8F1D6FA` | _SET_PED_<?> | ent, ptr, i | - | ped |
| `0x88C196C67D49FB05` | _SET_PED_<?> | ent, i | - | ped |
| `0x8AC5E6383DD0BCAC` | _SET_PED_<?> | ent, i | - | ped |
| `0x8C75F7D783AEE16E` | _SET_PED_<?> | ent, ent, ent, i, i, i | - | ped |
| `0x8D7996B61B2A921B` | _SET_PED_<?> | ent, i | - | ped |
| `0x8FF7D24E3A0C8899` | _SET_PED_<?> | ptr, ptr, i | - | ped |
| `0x934298353F8068EE` | _SET_PED_<?> | ent, i | - | ped |
| `0x93FD186DEF384C9D` | _SET_PED_<?> | ent, i | - | ped |
| `0x97A08EC5E58CA267` | _SET_PED_<?> | ent, i | - | ped |
| `0x9DE5C2D4763927E9` | _SET_PED_<?> | ent, ent | - | ped |
| `0x9F1FFE9FE0A16300` | _SET_PED_<?> | ent, i | - | ped |
| `0xA222228308F4B874` | _SET_PED_<?> | ptr, ptr, i | - | ped |
| `0xA57AD1B55EB4E1D8` | _SET_PED_<?> | ent, i | - | ped |
| `0xA65A49DF750B91AE` | _SET_PED_<?> | ent, i | - | ped |
| `0xA65DE3A60F3447F0` | _SET_PED_<?> | ent, i | - | ped |
| `0xAEAA97FF9C8439D2` | _SET_PED_<?> | ent, i | - | ped |
| `0xAEE011216AFA9AF6` | _SET_PED_<?> | ent, ent, i | - | ped |
| `0xAFD758C5B0C02604` | _SET_PED_<?> | ent, i | - | ped |
| `0xB60F8316E79B116D` | _SET_PED_<?> | ent, i | - | ped |
| `0xB666544A553F11C4` | _SET_PED_<?> | ent, ent | - | ped |
| `0xBA5FD42BD0178906` | _SET_PED_<?> | ptr, ent | - | ped |
| `0xBA8FE47081B718C3` | _SET_PED_<?> | ent, ent, i | - | ped |
| `0xBB571B3FB0D89FC1` | _SET_PED_<?> | ent, i | - | ped |
| `0xBCFB5D1318C82A0E` | _SET_PED_<?> | ent, b | - | ped |
| `0xBF113FA5B6CEF325` | _SET_PED_<?> | ent, i | - | ped |
| `0xBFAF3D9680FAF84A` | _SET_PED_<?> | ent, i | - | ped |
| `0xC3085EDD7CED87A3` | _SET_PED_<?> | ent, i | - | ped |
| `0xC77B034AD5AFFB48` | _SET_PED_<?> | ptr, i | - | ped |
| `0xCA1DD9726ADFE8A4` | _SET_PED_<?> | ent, i | - | ped |
| `0xCA84E292EA0B8CD3` | _SET_PED_<?> | ent, b, i | - | ped |
| `0xCB3636BCC4F7AAC1` | _SET_PED_<?> | ent, ent | - | ped |
| `0xCF589DFC76C97EBE` | _SET_PED_<?> | ent, i | - | ped |
| `0xCFAD082CABF447A9` | _SET_PED_<?> | ent, ent | - | ped |
| `0xD34A375954DCB0DA` | _SET_PED_<?> | ent, i, i | - | ped |
| `0xD4074D363491668F` | _SET_PED_<?> | ent, ?, i, i | - | ped |
| `0xD4284D0DB6C62766` | _SET_PED_<?> | ent, i | - | ped |
| `0xD5EB02416EA6AA82` | _SET_PED_<?> | ent, i | - | ped |
| `0xD7E6EB2F7F2ABEB3` | _SET_PED_<?> | ent, i | - | ped |
| `0xD97D0242193AB931` | _SET_PED_<?> | ptr, ent | - | ped |
| `0xDB77266A4B13AB46` | _SET_PED_<?> | ent, i | - | ped |
| `0xE25769A7AD5DB275` | _SET_PED_<?> | ent, i | - | ped |
| `0xEB91589DF2AD15B8` | _SET_PED_<?> | ent, i | - | ped |
| `0xECDECAA4EBA97F19` | _SET_PED_<?> | ent, i, i | - | ped |
| `0xEE2CB9F59BC22092` | _SET_PED_<?> | ent, i, i, ?, ?, ent | - | ped |
| `0xEE6A12B8EBB94842` | _SET_PED_<?> | ent, i | - | ped |
| `0xEFD72B9234D304F3` | _SET_PED_<?> | ent, i | - | ped |
| `0xFACA287A3CDA126B` | _SET_PED_<?> | ent, i | - | ped |
| `0xFE37866B9CC07C4C` | _SET_PED_<?> | ent, i | - | ped |
| `0x1484A0E459DAA87E` | _SET_PED_COMBAT_<?> | ent, i | - | ped |
| `0x27BE6103257184C7` | _SET_PED_COMBAT_<?> | ent, i | - | ped |
| `0x55B556B1A49A69CE` | _SET_PED_COMBAT_<?> | ent, i | - | ped |
| `0x65906998C42CE8FF` | _SET_PED_COMBAT_<?> | ent, i | - | ped |
| `0x7C3F6121E0BB481D` | _SET_PED_COMBAT_<?> | ent, ?, i | - | ped |
| `0x8667064CC3AD657D` | _SET_PED_COMBAT_<?> | ent, i, i | - | ped |
| `0x8CC3E571D2F493D1` | _SET_PED_COMBAT_<?> | ent, i | - | ped |
| `0x8D4C9CA7B13B15D0` | _SET_PED_COMBAT_<?> | ent, i | - | ped |
| `0x9B68CBAF97FBC591` | _SET_PED_COMBAT_<?> | ent, i | - | ped |
| `0xAAB2F810D2AA2CDC` | _SET_PED_COMBAT_<?> | ent, i | - | ped |
| `0xB296653CEE857CE8` | _SET_PED_COMBAT_<?> | ent, i | - | ped |
| `0xCC6FFA99B91E0EFC` | _SET_PED_COMBAT_<?> | ent, i | - | ped |
| `0x778EAF02CB3EEEEB` | _SET_PED_DAMAGE_<?> | ent, i | - | ped |
| `0xEDFA1696DFAA29EF` | _SET_PED_DAMAGE_<?> | ent, i | - | ped |
| `0xFDF5C2281251A7EC` | _SET_PED_DAMAGE_<?> | ent, i | - | ped |
| `0x2FCC5740A93ADE31` | _SET_PED_FLAG_<?> | ent, i | - | ped |
| `0x3AF3ADE13DC2D490` | _SET_PED_FLAG_<?> | ent, i | - | ped |
| `0x3CA1D725E547A8A6` | _SET_PED_FLAG_<?> | ent, i | - | ped |
| `0x42048AA32DF5BD8A` | _SET_PED_FLAG_<?> | ent, i | - | ped |
| `0x560614D4B5362510` | _SET_PED_FLAG_<?> | ent, i | - | ped |
| `0x5EBF4ADCC6B66A5A` | _SET_PED_FLAG_<?> | ent, ent | - | ped |
| `0x61911F28A157AEF7` | _SET_PED_FLAG_<?> | ptr, i, i | - | ped |
| `0x6B61356A2F44E035` | _SET_PED_FLAG_<?> | ent, i | - | ped |
| `0x6FFAB5DFE61D6A06` | _SET_PED_FLAG_<?> | ent, i | - | ped |
| `0x78C7A7C05A6882F3` | _SET_PED_FLAG_<?> | ent, i | - | ped |
| `0x7D90D2B4E5F7B682` | _SET_PED_FLAG_<?> | ent, i | - | ped |
| `0x98BD55FC51470162` | _SET_PED_FLAG_<?> | ent, i | - | ped |
| `0x9BA014F6206A6627` | _SET_PED_FLAG_<?> | ent, i | - | ped |
| `0xA2EC0942BAD52D3C` | _SET_PED_FLAG_<?> | ent, i | - | ped |
| `0xD1E1C64DF6DEA04F` | _SET_PED_FLAG_<?> | ent, i | - | ped |
| `0xEA1AD9F269938B4E` | _SET_PED_FLAG_<?> | ent, i | - | ped |
| `0xF06F288995004337` | _SET_PED_FLAG_<?> | ent, i | - | ped |
| `0xF2BC1ABE7FE3E12A` | _SET_PED_FLAG_<?> | ent, ent | - | ped |
| `0xE949B37B74251850` | _SET_PED_GROUP_<?> | ent, i | - | ped |
| `0x07C52E35B40B2BFB` | _SET_PED_HEALTH_<?> | ent, i | - | ped |
| `0x3A50383585BB93AA` | _SET_PED_HEALTH_<?> | ent, i | - | ped |
| `0x4ED9C8D299271553` | _SET_PED_HEALTH_<?> | ptr, i | - | ped |
| `0x648EE3CB2A7716DB` | _SET_PED_HEALTH_<?> | ent, ent | - | ped |
| `0x762C1D88D60CAC6E` | _SET_PED_HEALTH_<?> | ent, i | - | ped |
| `0xC1ADE66288E969C9` | _SET_PED_HEALTH_<?> | ent, i | - | ped |
| `0xC753288C9B024633` | _SET_PED_HEALTH_<?> | ent, ent, i, i | - | ped |
| `0xD91AA37E72B91618` | _SET_PED_HEALTH_<?> | ptr, ptr, i | - | ped |
| `0xDD8467BEF78551EA` | _SET_PED_HEALTH_<?> | ptr, i | - | ped |
| `0xEBAC1F71D1A4A2E0` | _SET_PED_HEALTH_<?> | ent, i | - | ped |
| `0xF3043095112DFF9F` | _SET_PED_HEALTH_<?> | ent, ent, i, i | - | ped |
| `0x18BF4B8DCC2DA693` | _SET_PED_INVENTORY_<?> | ptr, ent | - | ped |
| `0xB6F2FCB5C3519AD7` | _SET_PED_INVENTORY_<?> | ent, i, i | - | ped |
| `0x1CE39AED1B36A1F5` | _SET_PED_PHYSICS_<?> | ent, ent | - | ped |
| `0x54B629567F80CD9A` | _SET_PED_RAGDOLL_<?> | ent, ent | - | ped |
| `0x6432F9AB2B49EBE8` | _SET_PED_TASK_<?> | ptr, ent | - | ped |
| `0x3EFE26EE3DC28856` | _SET_VEHICLE_<?> | ent, i, i | - | ped |
| `0xF390851D9963DA7B` | _SET_VEHICLE_<?> | ptr, ptr, ent | - | ped |
| `0xF8AF6C4B3908C2AD` | _SET_VEHICLE_<?> | ent, i | - | ped |
| `0x10808EA2BD9E11FA` | _SET_VEHICLE_SEAT_<?> | ptr, ptr, i | - | ped |
| `0x1A527EDDB4568D2F` | _SET_VEHICLE_SEAT_<?> | ent, i | - | ped |
| `0x6508903FCB3FEE66` | _SET_VEHICLE_SEAT_<?> | ent, i | - | ped |
| `0x7582F73F5741F1F4` | _SET_VEHICLE_SEAT_<?> | ent, i | - | ped |
| `0xCA9809B20288AFF2` | _SET_VEHICLE_SEAT_<?> | ent, i, ent | - | ped |
| `0x114F718A70422197` | _VEHICLE_SEAT_<?> | ent | - | ped |
| `0x93AB182059BE0264` | _WEAPON_<?> | ent | - | ped |
| `0xB80152FBA17FCA26` | _WEAPON_<?> | ent | - | ped |
| `0x17E941E849DD4541` | _GET_ENTITY_<?> | ptr, ent | i | player |
| `0x5592CCAF054A92DA` | _GET_ENTITY_<?> | ptr, ent | i | player |
| `0x68BFF247DAC48441` | _GET_ENTITY_<?> | ptr, ent | i | player |
| `0x9280FD4026166EFA` | _GET_ENTITY_<?> | ent, i | i | player |
| `0xB25C555AF7717B77` | _GET_ENTITY_<?> | ent | i | player |
| `0xEA6D46237CA963C7` | _GET_ENTITY_<?> | ent, i | i | player |
| `0x030E16E5AB6D70F9` | _GET_PED_<?> | ent, i, i, ?, i, i | i | player |
| `0x1AD78A0216DC5A93` | _GET_PED_<?> | h | i | player |
| `0x1DBE99FD7A931702` | _GET_PED_<?> | ent | i | player |
| `0x2914A92283CD0C67` | _GET_PED_<?> | h | i | player |
| `0x317FC19343F91A7B` | _GET_PED_<?> | ent | i | player |
| `0x344BA8917949F47F` | _GET_PED_<?> | h | i | player |
| `0x3D2CC1941DB023F0` | _GET_PED_<?> | h | f | player |
| `0x4C4D76F1366EEE3A` | _GET_PED_<?> | ptr, i | i | player |
| `0x4E6568CC610F8304` | _GET_PED_<?> | ent, i, i | i | player |
| `0x54EB353FB695866D` | _GET_PED_<?> | ent | f | player |
| `0x67F00F0822E9711A` | _GET_PED_<?> | h | i | player |
| `0x6F76FDF36D014BBC` | _GET_PED_<?> | ent, ?, ?, i, i | i | player |
| `0x71A21D7AE3FF7F6C` | _GET_PED_<?> | h | i | player |
| `0x7BEA0023BBB4007C` | _GET_PED_<?> | h | i | player |
| `0x8AE0D845F1506E70` | _GET_PED_<?> | ent | i | player |
| `0x9D19D207FE70CF28` | _GET_PED_<?> | ent | i | player |
| `0xA165B007F6008060` | _GET_PED_<?> | h | i | player |
| `0xBD8101C828AA9FE6` | _GET_PED_<?> | ptr, h | i | player |
| `0xCCDE4ED762A365A5` | _GET_PED_<?> | ent | i | player |
| `0xDF23DD34C99FFEF8` | _GET_PED_<?> | ent | i | player |
| `0xE8EB16D7A1645CA2` | _GET_PED_<?> | h | i | player |
| `0xEC17F3A2877D9F8F` | _GET_PED_<?> | h | i | player |
| `0xFB7F68BFFB948678` | _GET_PED_<?> | ent | i | player |
| `0xCC532654BF7AE433` | _GET_PED_HEALTH_<?> | ent | i | player |
| `0x0BA06E2224DE73DF` | _GET_PED_TASK_<?> | h | i | player |
| `0x16D2DC408C14D10D` | _GET_PED_TASK_<?> | h | i | player |
| `0x8D79ED3867FA90AD` | _GET_PED_TASK_<?> | h | i | player |
| `0xA490FD69BDBE9F54` | _GET_PED_TASK_<?> | h | i | player |
| `0x10C356DB91BC37FE` | _GET_PED_WANTED_<?> | ent, i | i | player |
| `0x13862361F7FDA81F` | _GET_PED_WANTED_<?> | ent, ?, i, ?, i, i | i | player |
| `0x1526D90058E77B0B` | _GET_PED_WANTED_<?> | ent, i | ent | player |
| `0x2241C9B6F0DCF21F` | _GET_PED_WANTED_<?> | ent, ?, i | i | player |
| `0x336FF3B161B9577A` | _GET_PED_WANTED_<?> | ent, ?, i | i | player |
| `0x40EE23F48CCDCC65` | _GET_PED_WANTED_<?> | ent, vec, i, ent, ?, i | i | player |
| `0x43D99B6876AB6B17` | _GET_PED_WANTED_<?> | ent | i | player |
| `0x607BEC74A4846816` | _GET_PED_WANTED_<?> | ent | i | player |
| `0x6CD3654A4EA32D06` | _GET_PED_WANTED_<?> | ent | i | player |
| `0x6D33F1CC8C1FB6A6` | _GET_PED_WANTED_<?> | ent, i | i | player |
| `0xA2DB9D3C520E55C6` | _GET_PED_WANTED_<?> | ent, i | i | player |
| `0xB436A07F7A99227E` | _GET_PED_WANTED_<?> | ent, ?, i, ?, i, i | i | player |
| `0xC89881405AB31556` | _GET_PED_WANTED_<?> | ent, i, i, i, ?, i, i | f | player |
| `0xD12B57E626BBC4B2` | _GET_PED_WANTED_<?> | ent | i | player |
| `0xEF280E0ED5DFF234` | _GET_PED_WANTED_<?> | ent, i | i | player |
| `0xF0A0B942B6F71A39` | _GET_PED_WANTED_<?> | ent, i | i | player |
| `0xF700889224CEC3F4` | _GET_PED_WANTED_<?> | ent, ?, i | i | player |
| `0xF956E9F9C834CCDA` | _GET_PED_WANTED_<?> | ent, i, i | ent | player |
| `0x653DF80E741CFB2E` | _GET_VEHICLE_<?> | ent, ?, vec, f, f | i | player |
| `0x822CE9FAF9E9B7DE` | _GET_VEHICLE_<?> | h | i | player |
| `0xD77E69A98E3441C5` | _GET_VEHICLE_<?> | ptr, ent | i | player |
| `0x105DBD64EA6217F7` | _PED_<?> | ent | - | player |
| `0x45CF7A3B32D3D988` | _PED_<?> | ent | - | player |
| `0xA99AE56F6F8C13AB` | _PED_<?> | ent | - | player |
| `0xAC416AA38CE5CC87` | _PED_<?> | ent | - | player |
| `0xAE02983B35A67F71` | _PED_<?> | ent | - | player |
| `0xD8D8F1CE7E5BC02B` | _PED_<?> | ent | - | player |
| `0xF707E2C0E9A5A84B` | _PED_<?> | ent | - | player |
| `0xFB6FD02E5B5417ED` | _PED_<?> | ent | - | player |
| `0x26C0FED09E467C98` | _PED_WANTED_<?> | ent | - | player |
| `0x9016459C981FF906` | _PED_WANTED_<?> | ent | - | player |
| `0x1347937AA833A71A` | _SET_ENTITY_<?> | ent, ?, ent, i, i, f, vec | - | player |
| `0x1C4C804DE367770C` | _SET_ENTITY_<?> | ptr, ent, i | - | player |
| `0x1D5E427E8092F3F2` | _SET_ENTITY_<?> | ptr, ent, ?, vec, ent | - | player |
| `0x4D5F7DEC800379F1` | _SET_ENTITY_<?> | ptr, ent | - | player |
| `0x53B7109E57A7520A` | _SET_ENTITY_<?> | ptr, ent, i | - | player |
| `0xB4C04754C63F26C5` | _SET_ENTITY_<?> | ent, ?, ent, i | - | player |
| `0xE62D59D72E80E65E` | _SET_ENTITY_<?> | ent, i | - | player |
| `0x05A8BB5E53B65B80` | _SET_PED_<?> | h | - | player |
| `0x16CA1E254AE061BD` | _SET_PED_<?> | h | - | player |
| `0x1F402CF6851761F3` | _SET_PED_<?> | h, ?, ?, i, h, ?, vec, vec, ?, f | - | player |
| `0x1FA587E85DE97A2A` | _SET_PED_<?> | ent, i | - | player |
| `0x2DF725BF818561D3` | _SET_PED_<?> | h | - | player |
| `0x308436E3C5EA8917` | _SET_PED_<?> | ent, ent | - | player |
| `0x33C12DA87A6E1196` | _SET_PED_<?> | ptr, i | - | player |
| `0x34F56E76DC3AA7C8` | _SET_PED_<?> | h | - | player |
| `0x3AF152C8B50EC629` | _SET_PED_<?> | h | - | player |
| `0x3D243633C505CAE3` | _SET_PED_<?> | h | - | player |
| `0x4FBF328F0E1881D9` | _SET_PED_<?> | ptr, ent, i | - | player |
| `0x54A7A9BEF9C3D1B2` | _SET_PED_<?> | ptr, i | - | player |
| `0x5E217FC139B197E3` | _SET_PED_<?> | h | - | player |
| `0x6880512C68E877A4` | _SET_PED_<?> | h | - | player |
| `0x6943D1B100141A55` | _SET_PED_<?> | ptr, ent | - | player |
| `0x77F2547ADB18F370` | _SET_PED_<?> | h, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, h | - | player |
| `0x7AB3709D6F72B48D` | _SET_PED_<?> | h | - | player |
| `0x7C0C547C04BDE545` | _SET_PED_<?> | ptr, i | - | player |
| `0x7FB384F8DD8F14DF` | _SET_PED_<?> | ptr, i | - | player |
| `0x8157FC4FAB4EF884` | _SET_PED_<?> | ptr, i | - | player |
| `0x81699B9B6375D40C` | _SET_PED_<?> | ent, i | - | player |
| `0x8362737567DEB4D1` | _SET_PED_<?> | h | - | player |
| `0x920EFDFEADD08B9C` | _SET_PED_<?> | ent, i | - | player |
| `0xA0AE833CB17398C0` | _SET_PED_<?> | h | - | player |
| `0xAE493F570ABD521B` | _SET_PED_<?> | h | - | player |
| `0xB75562FC1AFDD722` | _SET_PED_<?> | ptr, ent, i | - | player |
| `0xB7A6FCE3C95BF442` | _SET_PED_<?> | h, ?, ?, i, h, ?, vec, vec, ?, f | - | player |
| `0xB916583434FD0762` | _SET_PED_<?> | h | - | player |
| `0xBFECBD7BB26944AA` | _SET_PED_<?> | h | - | player |
| `0xC8CDC967C4EE1412` | _SET_PED_<?> | ent, i, f, i | - | player |
| `0xD8FF533273B5F9E3` | _SET_PED_<?> | ent, b | - | player |
| `0xDAAF288E4A0E2383` | _SET_PED_<?> | h | - | player |
| `0xDE8BEF85898FC871` | _SET_PED_<?> | ptr, i | - | player |
| `0xE0550C30FFE276C6` | _SET_PED_<?> | h | - | player |
| `0xE5D63792B56C6889` | _SET_PED_<?> | h | - | player |
| `0xEE166C178BAE6C3F` | _SET_PED_<?> | h | - | player |
| `0xEE600F22A0657B1F` | _SET_PED_<?> | ptr, i | - | player |
| `0xF646A4510EBC893F` | _SET_PED_<?> | ptr, i | - | player |
| `0xF876C0378780331F` | _SET_PED_<?> | h, ?, f | - | player |
| `0xFB9613A8A15AECAF` | _SET_PED_<?> | ptr, i | - | player |
| `0xFBF3B1BC86379A34` | _SET_PED_<?> | h | - | player |
| `0x255C369E30953857` | _SET_PED_FLAG_<?> | h | - | player |
| `0x30E8571B2AD85E6A` | _SET_PED_FLAG_<?> | ent, f, f | - | player |
| `0x57B35A271FB52BD2` | _SET_PED_FLAG_<?> | ent, f, i | - | player |
| `0x5C14911DCD0BCDF9` | _SET_PED_FLAG_<?> | ent, f | - | player |
| `0xA029F63007796864` | _SET_PED_FLAG_<?> | ptr, i | - | player |
| `0x21568C7116B0B85B` | _SET_PED_FOCUS_<?> | ent, i, i | - | player |
| `0xD552A25ECFC8B5DD` | _SET_PED_FOCUS_<?> | ent, i | - | player |
| `0xF6D6BFE6D03EA251` | _SET_PED_FOCUS_<?> | ent, ?, ent | - | player |
| `0x5C7300FDB87C96D6` | _SET_PED_HEALTH_<?> | ent, i, i | - | player |
| `0xB47AFE1F79A7F3AB` | _SET_PED_HEALTH_<?> | ent, i, i | - | player |
| `0x438462BABCECC757` | _SET_PED_TASK_<?> | h | - | player |
| `0x6E60F4ABE40C58FF` | _SET_PED_TASK_<?> | h | - | player |
| `0x99B14885FE70BBDB` | _SET_PED_TASK_<?> | h | - | player |
| `0x69AA41189543AF68` | _SET_PED_WANTED_<?> | ent, ptr, i | - | player |
| `0xB6D3463D3684A7C8` | _SET_PED_WANTED_<?> | ent, i | - | player |
| `0xDE5E897C76041647` | _SET_PED_WANTED_<?> | ent, i | - | player |
| `0xA82B4234B92EEF97` | _GET_ENTITY_<?> | ent, ent, i | i | population |
| `0x04446F6A2A65B4B4` | _GET_PED_<?> | ent, i | i | population |
| `0x6598E15722018E76` | _GET_PED_<?> | ent, ent | i | population |
| `0x8576510E08CD8533` | _GET_PED_<?> | ent, i, i | i | population |
| `0x9B018BA07C9BDEA3` | _GET_PED_<?> | ent, i | i | population |
| `0xC5A271146D698CDF` | _GET_PED_<?> | ent, i | i | population |
| `0x38CE207FD2689242` | _PED_<?> | ent | - | population |
| `0x3C237D14184A9CF6` | _PED_<?> | ent | - | population |
| `0x49BF8B0B044F142F` | _PED_<?> | ent | - | population |
| `0x70B54640DE6D2450` | _PED_<?> | ent | - | population |
| `0xF2E666008D26ABD8` | _PED_<?> | ent | - | population |
| `0xF686A9B23F1B97C5` | _PED_<?> | ent | - | population |
| `0x01FA1D628C520E9D` | _PED_HEALTH_<?> | ent | - | population |
| `0xEA8C9C6AE5A5C392` | _PED_HEALTH_<?> | ent | - | population |
| `0x7C2F08A9C0A19B60` | _PED_RAGDOLL_<?> | ent | - | population |
| `0x6B50ABCAE5A23505` | _SET_ENTITY_<?> | ent, i | - | population |
| `0x08ADEC6B6C8DF312` | _SET_PED_<?> | ent, i | - | population |
| `0x0C6A7F2CD96BA89A` | _SET_PED_<?> | ent, ent | - | population |
| `0x2769FFACB6A9A4A5` | _SET_PED_<?> | ent, b | - | population |
| `0x519147A7E5AB0182` | _SET_PED_<?> | ent, i | - | population |
| `0x620D66EB6419777A` | _SET_PED_<?> | h | - | population |
| `0x67530AF895703165` | _SET_PED_<?> | ent, i | - | population |
| `0x70D4F90A3421A63B` | _SET_PED_<?> | ent, i | - | population |
| `0x75691FE93672D757` | _SET_PED_<?> | ent, ent | - | population |
| `0xC9B528B5CB1222A6` | _SET_PED_<?> | ent, ent | - | population |
| `0xCB20DACD0159ED93` | _SET_PED_<?> | ent, i | - | population |
| `0xE90E5163FC1F8EA4` | _SET_PED_<?> | ent, i, i | - | population |
| `0xE938BD84E5FBA373` | _SET_PED_<?> | ent, i | - | population |
| `0x109B805CBD34042B` | _SET_PED_FLAG_<?> | ptr, i, f | - | population |
| `0x545B9DF63BF0C37A` | _SET_PED_FLAG_<?> | ent, i | - | population |
| `0x4717A06054BEA8CB` | _SET_PED_TASK_<?> | h | - | population |
| `0x1E5C6769E414BD3C` | _PED_<?> | ent | - | streaming |
| `0xA88707D5ED8AB5BA` | _PED_TASK_<?> | ent | - | streaming |
| `0x4ED9D3B85094E07B` | _ENTITY_<?> | ent | - | task |
| `0x6AF65AE9540919BE` | _ENTITY_<?> | ent | - | task |
| `0x74C4241B2912BA19` | _ENTITY_<?> | ent | - | task |
| `0x754907DB6142CB6A` | _ENTITY_<?> | ent | - | task |
| `0xA39D75E25DCB8010` | _ENTITY_<?> | ent | - | task |
| `0xBEFA10375C914966` | _ENTITY_<?> | ent | - | task |
| `0xC52CF6E8C7F5D1CA` | _ENTITY_<?> | ent | - | task |
| `0xE9ED1A8859FB5412` | _ENTITY_<?> | ent | - | task |
| `0xFC28595CA0088AF6` | _ENTITY_INVENTORY_<?> | ent | - | task |
| `0x083361F73537FD2C` | _GET_ENTITY_<?> | ent | i | task |
| `0x12066AC5987D965F` | _GET_ENTITY_<?> | ent, i, i | i | task |
| `0x2698153DBC2B0B9A` | _GET_ENTITY_<?> | ent | i | task |
| `0x2D6C7D8A73506B74` | _GET_ENTITY_<?> | ent, i | i | task |
| `0x31B01D2DA84EFE7B` | _GET_ENTITY_<?> | ent, i | i | task |
| `0x334FA1E99A0A0520` | _GET_ENTITY_<?> | ent, ent | i | task |
| `0x383462BD52AD0E50` | _GET_ENTITY_<?> | ent | i | task |
| `0x3ABE57D595F9AD3F` | _GET_ENTITY_<?> | ent, ?, i | i | task |
| `0x4561E0BA4D1CE9CA` | _GET_ENTITY_<?> | ent | i | task |
| `0x4566140E698983A5` | _GET_ENTITY_<?> | ent | i | task |
| `0x49A52CDA1FAD0F2E` | _GET_ENTITY_<?> | ent, i | i | task |
| `0x54A9D57ABE784094` | _GET_ENTITY_<?> | ent | i | task |
| `0x5EBD4F93250CD485` | _GET_ENTITY_<?> | ent | i | task |
| `0x744F16C49CD74411` | _GET_ENTITY_<?> | ent | i | task |
| `0xBB4785FF35F169D8` | _GET_ENTITY_<?> | ent, i, i, i | i | task |
| `0xBF04DDD5E14CFA08` | _GET_ENTITY_<?> | ent, i, i | i | task |
| `0xD74DEAB640ACE9DC` | _GET_ENTITY_<?> | ent | i | task |
| `0xE762788D92177600` | _GET_ENTITY_<?> | ent, i | i | task |
| `0xF8BC94CEA4A8CD35` | _GET_ENTITY_<?> | ent | i | task |
| `0xFCBF9A1833FF0D29` | _GET_ENTITY_<?> | ent, i, i | i | task |
| `0xB2170824FAB89C21` | _GET_ENTITY_HEALTH_<?> | ent | i | task |
| `0x30378601D0006082` | _GET_PED_<?> | ent, i | i | task |
| `0x3675FB4DB9B0380F` | _GET_PED_<?> | ent, i, i | i | task |
| `0x3822B391DCEA772F` | _GET_PED_<?> | ent, ent, i | i | task |
| `0x3CC4FD795B03AF0A` | _GET_PED_<?> | ent | i | task |
| `0x4EDCD7C29AFBD6F0` | _GET_PED_<?> | ent, i | i | task |
| `0x5680856F01EE7C7F` | _GET_PED_<?> | ent, ent | i | task |
| `0x56C92433B5671DD7` | _GET_PED_<?> | ent | i | task |
| `0x715BFA1C508041A0` | _GET_PED_<?> | ent | i | task |
| `0x72E5B1FD17513080` | _GET_PED_<?> | ent | i | task |
| `0x7B1CA18912F391E0` | _GET_PED_<?> | ent | i | task |
| `0x7BC29BDDF6231CC4` | _GET_PED_<?> | ent, i, i | i | task |
| `0x9F0E5AAAC37EC2B4` | _GET_PED_<?> | ent, i, i | i | task |
| `0x9F46BFABE7E1C7B9` | _GET_PED_<?> | ent, ent | i | task |
| `0xA4426235FB123C00` | _GET_PED_<?> | ent | i | task |
| `0xAE3B9966F92561B0` | _GET_PED_<?> | ent, ent | i | task |
| `0xB35C06B9018A1F95` | _GET_PED_<?> | ent, i, i | ent | task |
| `0xBF558117C8A3D062` | _GET_PED_<?> | ent | i | task |
| `0xBF5E0AC0FB7E20F1` | _GET_PED_<?> | ent | i | task |
| `0xC02AB9DC172DC0E7` | _GET_PED_<?> | ent | i | task |
| `0xC0DFB7B3685F237B` | _GET_PED_<?> | ent | i | task |
| `0xD7F9C3F341479E19` | _GET_PED_<?> | ent | i | task |
| `0xE97A422A2EF46064` | _GET_PED_<?> | ptr, ent | i | task |
| `0xFE7761FB8EF77B8C` | _GET_PED_<?> | ent, ent | i | task |
| `0x1D6795A831C2BBC8` | _GET_PED_FLAG_<?> | ent, ent, i | i | task |
| `0xB178F8B7600A064D` | _GET_PED_FLAG_<?> | ent | i | task |
| `0x5D521227FB0FD2B6` | _GET_PED_INVENTORY_<?> | ent, i, i, i | i | task |
| `0xB9F2DF547214DCD0` | _GET_PED_INVENTORY_<?> | ent, i | i | task |
| `0x1232269F0A2039BD` | _GET_PED_TASK_<?> | ent | i | task |
| `0x28F0B909D4C23165` | _GET_PED_TASK_<?> | ent | i | task |
| `0x31226DE2E6DC2476` | _GET_PED_TASK_<?> | ent, i | i | task |
| `0x32E3EBB80583BA39` | _GET_PED_TASK_<?> | ent, i, i, i | vec | task |
| `0x54F7DAE69D416CF8` | _GET_PED_TASK_<?> | ent | i | task |
| `0x5697258FFD8CB9AF` | _GET_PED_TASK_<?> | ent, ent | i | task |
| `0x7AE4A5CBB10B55CC` | _GET_PED_TASK_<?> | ent | i | task |
| `0x7CB0E71ADB135764` | _GET_PED_TASK_<?> | ent | i | task |
| `0x8E62ADF720093A6E` | _GET_PED_TASK_<?> | ent, i | i | task |
| `0xAE84EAB9CE6D3355` | _GET_PED_TASK_<?> | ent, i | i | task |
| `0xB5664A396CABC709` | _GET_PED_TASK_<?> | ent, i | i | task |
| `0xB8E5B1CB4CD9C024` | _GET_PED_TASK_<?> | ent, ent | i | task |
| `0xBE6D5ABED21E81D5` | _GET_PED_TASK_<?> | ent, i | ent | task |
| `0xE990B8F8DBC86F4F` | _GET_PED_TASK_<?> | ent, i | i | task |
| `0xEBE966D91E204ECA` | _GET_PED_TASK_<?> | ent, i | i | task |
| `0xF7643302E64BE4F1` | _GET_PED_TASK_<?> | ent, i | vec | task |
| `0x33D8038EC5429B60` | _GET_VEHICLE_<?> | ent | i | task |
| `0x3A8E5347150E48E1` | _GET_VEHICLE_<?> | ptr, ent | i | task |
| `0x424322D68CD4480D` | _GET_VEHICLE_<?> | ptr, ptr, i | i | task |
| `0x43C713462465671F` | _GET_VEHICLE_<?> | ent, i | i | task |
| `0x4A9663B789EF56CA` | _GET_VEHICLE_<?> | ent, i | i | task |
| `0x684CDB00D4E6FA8F` | _GET_VEHICLE_<?> | ptr, ent | i | task |
| `0x850F4949D168964B` | _GET_VEHICLE_<?> | ptr, ent | i | task |
| `0xB3B4C0C5D125F2C1` | _GET_VEHICLE_<?> | ptr, ent | i | task |
| `0xB3BF6B4F52778969` | _GET_VEHICLE_<?> | ptr, ent | i | task |
| `0xB574C7AA735A086D` | _GET_VEHICLE_<?> | ptr, ent | i | task |
| `0xBAA8C2B9A8A70C35` | _GET_VEHICLE_<?> | ent | i | task |
| `0xBCC93DCE29E0A883` | _GET_VEHICLE_<?> | ptr, ent | i | task |
| `0xC6FC12853E50A12C` | _GET_VEHICLE_<?> | ptr, ent | i | task |
| `0xCA3844AB49934A59` | _GET_VEHICLE_<?> | ptr, ent | i | task |
| `0xCB6DC38CD04024A4` | _GET_VEHICLE_<?> | ptr, ent | i | task |
| `0xDDA4BF37298E2A5D` | _GET_VEHICLE_<?> | ent | i | task |
| `0x93D7D93C96518E53` | _OBJECT_<?> | ent | - | task |
| `0x152651B84D5E9BBB` | _SET_ENTITY_<?> | ptr, ptr, vec, ent, ?, ?, i, i, i | - | task |
| `0x21B3BCF476A90367` | _SET_ENTITY_<?> | ent, i | - | task |
| `0x2532048ECA2A8720` | _SET_ENTITY_<?> | ptr, ptr, ent, ?, ?, ?, ?, i, i, i | - | task |
| `0x2CADEF1668B9A779` | _SET_ENTITY_<?> | ptr, ptr, ent, ent, ?, ?, i, i, i | - | task |
| `0x54D905CE96338FCF` | _SET_ENTITY_<?> | ptr, ent | - | task |
| `0x5B7B50A4B51DBB0F` | _SET_ENTITY_<?> | ptr, ent | - | task |
| `0x5BECFEAEC355D2C9` | _SET_ENTITY_<?> | ent, ptr, ent | - | task |
| `0x6031E80E0CB40FCC` | _SET_ENTITY_<?> | ent, ?, ent | - | task |
| `0x6ABE55C01B13BF23` | _SET_ENTITY_<?> | ptr, ent | - | task |
| `0x738FA490DB1C35C1` | _SET_ENTITY_<?> | ent, i | - | task |
| `0x76135DBC8D4B5FD5` | _SET_ENTITY_<?> | ptr, ent | - | task |
| `0x7732FA1794976637` | _SET_ENTITY_<?> | ent, ent, i | - | task |
| `0x79D1FF578D38C62B` | _SET_ENTITY_<?> | ptr, ent | - | task |
| `0x8A6F13E7CB1538E6` | _SET_ENTITY_<?> | ent, i, i | - | task |
| `0x8EC3AB43B3C128B2` | _SET_ENTITY_<?> | ptr, ent | - | task |
| `0xA295A3E7493C5D63` | _SET_ENTITY_<?> | ent, ent, f, ?, ?, f | - | task |
| `0xCF10B9349B27F688` | _SET_ENTITY_<?> | ptr, ent | - | task |
| `0xD49F6A56CC71810A` | _SET_ENTITY_<?> | ptr, ptr, ent, i | - | task |
| `0xE7F6642277E42D09` | _SET_ENTITY_<?> | ent, i | - | task |
| `0xEA8BDD2E7DA931BA` | _SET_ENTITY_<?> | ptr, i, ent | - | task |
| `0x44A83F2D92D708CB` | _SET_OBJECT_<?> | ptr, ptr, i | - | task |
| `0x1379A0B8ED06694C` | _SET_OBJECT_PROJECTILE_<?> | ptr, ptr, ptr, ptr, i | - | task |
| `0x004EEA922F2370BD` | _SET_VEHICLE_<?> | ptr, ent | - | task |
| `0x0261F9CB4CC307DC` | _SET_VEHICLE_<?> | ptr, ent | - | task |
| `0x02E327438D4413F4` | _SET_VEHICLE_<?> | ptr, ptr, ent, ?, ?, vec, f, ?, i, i, i, vec | - | task |
| `0x0E476E913B7E5DC2` | _SET_VEHICLE_<?> | ent, i, i | - | task |
| `0x1003CB0EF3DBFA1A` | _SET_VEHICLE_<?> | ptr, ent | - | task |
| `0x2A4BE507A09EF9BE` | _SET_VEHICLE_<?> | ent, i | - | task |
| `0x36B0DA5231CFE40B` | _SET_VEHICLE_<?> | ptr, ptr, ptr, i, i | - | task |
| `0x45F6FB2EF464C2C6` | _SET_VEHICLE_<?> | ent, ?, ent | - | task |
| `0x4CA70A8B038A94FB` | _SET_VEHICLE_<?> | ent, vec | - | task |
| `0x54476B887203F3CE` | _SET_VEHICLE_<?> | ptr, i, ent | - | task |
| `0x559F02CA6A239557` | _SET_VEHICLE_<?> | ptr, ent | - | task |
| `0x56E97964CDFBF2A6` | _SET_VEHICLE_<?> | ptr, ptr, i | - | task |
| `0x6670D09317835129` | _SET_VEHICLE_<?> | ptr, ent | - | task |
| `0x7A6DF518FE8F00DA` | _SET_VEHICLE_<?> | ent, vec, f | - | task |
| `0x8D23E81F25D0258C` | _SET_VEHICLE_<?> | ent, ?, ?, ent, ?, ?, ?, f, f | - | task |
| `0xA012FE5FF833DC7F` | _SET_VEHICLE_<?> | ent, i, f | - | task |
| `0xA0B7BC9237C2D41B` | _SET_VEHICLE_<?> | ent, i, i, f, i, i, i | - | task |
| `0xA7AB46F8C7289882` | _SET_VEHICLE_<?> | ent, ?, ent | - | task |
| `0xB79C24D385DE0363` | _SET_VEHICLE_<?> | ptr, ent | - | task |
| `0xB885A724498124A9` | _SET_VEHICLE_<?> | ent, ?, ent | - | task |
| `0xC2E08EC7A087E958` | _SET_VEHICLE_<?> | ptr, ent | - | task |
| `0xC4FFB93352332618` | _SET_VEHICLE_<?> | ent, f | - | task |
| `0xC794B27456A4CCE0` | _SET_VEHICLE_<?> | ent, ?, ent | - | task |
| `0xCAB5B4FC7CB24446` | _SET_VEHICLE_<?> | ent, ?, ent | - | task |
| `0xCFA56EAFB3B46504` | _SET_VEHICLE_<?> | ent, i | - | task |
| `0xDCDA5E7A5BF07361` | _SET_VEHICLE_<?> | ptr, ptr, i | - | task |
| `0xE94D8ED728CDA515` | _SET_VEHICLE_<?> | ptr, ent | - | task |
| `0x5CDA93460596EBD1` | _SET_WEAPON_<?> | ent, i | - | task |
| `0x8F32D78F7BC2CA1D` | _SET_WEAPON_<?> | ent, ?, ?, ?, ?, ?, ent | - | task |
| `0x95D7E0D259589299` | _SET_WEAPON_<?> | ent, i | - | task |
| `0x1787362C8E3DD9D5` | _TASK_<?> | ptr, ent | - | task |
| `0x18C6D4AAB7600333` | _TASK_<?> | ptr, ptr, ent, ?, ?, ?, ?, ent, ?, ?, ?, i | - | task |
| `0x204C99396C7344D9` | _TASK_<?> | ptr, ptr, ent, i | - | task |
| `0x20B4D7A044EE231D` | _TASK_<?> | ent | - | task |
| `0x23484B47EED61BC4` | _TASK_<?> | ent | - | task |
| `0x24871E0CADE84849` | _TASK_<?> | ent, i | - | task |
| `0x2DD645A598C57886` | _TASK_<?> | ent, vec, ?, i | - | task |
| `0x315D07B534D88A3C` | _TASK_<?> | ptr, ptr, ent | - | task |
| `0x37C2A57BF1776B43` | _TASK_<?> | h | - | task |
| `0x40E8B892FB88FC97` | _TASK_<?> | ent, i, i | - | task |
| `0x40EFC0472B82B810` | _TASK_<?> | ent, i | - | task |
| `0x42DF04CF8F2D2B40` | _TASK_<?> | ptr, ptr, ent | - | task |
| `0x4FC294013F87E677` | _TASK_<?> | ent, ent, i | - | task |
| `0x503859E25F493741` | _TASK_<?> | ent, f | - | task |
| `0x568CC7DB2DA2B00B` | _TASK_<?> | ent, i | - | task |
| `0x590A808DDABEEE4A` | _TASK_<?> | ptr, ptr, ent, i | - | task |
| `0x593B20376E51EA4A` | _TASK_<?> | ptr, ptr, ent | - | task |
| `0x5F6457FA0A39DB7F` | _TASK_<?> | h | - | task |
| `0x6387B378476E7A0A` | _TASK_<?> | ptr, ptr, ent, i, vec, ptr, f, i | - | task |
| `0x6BE8C71E50E68923` | _TASK_<?> | ent, ent | - | task |
| `0x7615D0A185F4B2AC` | _TASK_<?> | ent, ent | - | task |
| `0x794E332BFAC1C285` | _TASK_<?> | ptr, ptr, ptr, ent | - | task |
| `0x7BBFF09D6FE42966` | _TASK_<?> | ptr, ptr, ent, ?, i | - | task |
| `0x7E9A4699512D1E93` | _TASK_<?> | ent, ent | - | task |
| `0x86D46EAE7127A875` | _TASK_<?> | ent, i | - | task |
| `0x8852786E0E699005` | _TASK_<?> | ent, ent | - | task |
| `0x89BDC75BE9528797` | _TASK_<?> | ent, i | - | task |
| `0x8BE4B2446849EF14` | _TASK_<?> | ent, ?, ent | - | task |
| `0x8D9A217ED906DA86` | _TASK_<?> | ent | - | task |
| `0x95FBCAB45144FE29` | _TASK_<?> | ent | - | task |
| `0xA15B990021F374EB` | _TASK_<?> | ent, f, f, f, f, f | - | task |
| `0xA270090D76B26A72` | _TASK_<?> | ent, i, i | - | task |
| `0xA3A3D0595FE75ED1` | _TASK_<?> | ptr, ent, i, i, i, i, i, i | - | task |
| `0xA3AE83F2BD1CAD11` | _TASK_<?> | ent | - | task |
| `0xA7C52ECA04D493C8` | _TASK_<?> | ptr, ent | - | task |
| `0xABA16E88DDC31078` | _TASK_<?> | ent | - | task |
| `0xAE525813EE9C9927` | _TASK_<?> | ent, ent | - | task |
| `0xB6B00B5C2A0CCECA` | _TASK_<?> | ent, i | - | task |
| `0xBFB78EEC4A400596` | _TASK_<?> | ent, i | - | task |
| `0xC16F576B054990AC` | _TASK_<?> | ptr, ptr, ent | - | task |
| `0xC554E190C71CC675` | _TASK_<?> | ent, i, ?, ?, ?, i, i, b, b, ?, ?, ?, ?, ?, ?, ?, ?, i | - | task |
| `0xC5915E096167EC72` | _TASK_<?> | ent | - | task |
| `0xC86FEA3B3089418C` | _TASK_<?> | ent, i | - | task |
| `0xCB94482DD1E29278` | _TASK_<?> | ent, ent, ?, i | - | task |
| `0xCC398F7355E68EE2` | _TASK_<?> | ptr, ptr, ent | - | task |
| `0xD9C01B4B8F539DCA` | _TASK_<?> | ent, ?, ?, i, i | - | task |
| `0xE0B32438927A18FF` | _TASK_<?> | ent | - | task |
| `0xE4F44DDCE5829C34` | _TASK_<?> | ent | - | task |
| `0xEA9D86AA43C6E811` | _TASK_<?> | ent, i | - | task |
| `0xEBD307C0D2ACD155` | _TASK_<?> | ent, ent, ent, ?, i | - | task |
| `0xED711D804A7D349C` | _TASK_<?> | ent, i | - | task |
| `0xEDAA64445FAD9F75` | _TASK_<?> | ent, ent | - | task |
| `0xEDF5173E2EC6C616` | _TASK_<?> | ent | - | task |
| `0xF121C1B254B9E9A0` | _TASK_<?> | ent, i | - | task |
| `0xF3B516B4BECDC0B1` | _TASK_<?> | ent, ?, ?, i, i, i | - | task |
| `0xF625BBF071B1E61D` | _TASK_<?> | ent, ?, ?, i, i | - | task |
| `0xF658A1A982B7210A` | _TASK_<?> | ent, i | - | task |
| `0xFB20B8A5825E7177` | _TASK_<?> | ent, i | - | task |
| `0x8618285D86AEC909` | _TASK_FLAG_<?> | ent, i | - | task |
| `0x93245F0797E99747` | _TASK_INVENTORY_<?> | ent, i | - | task |
| `0xD62F05CC9AB7E9A5` | _TASK_SEAT_<?> | ent | - | task |
| `0xDCBB31CE88D92416` | _TASK_SEAT_<?> | ent, i | - | task |
| `0xC69645F312B47851` | _ENTITY_<?> | ent | - | vehicle |
| `0xE9017602FFA7F6F6` | _ENTITY_<?> | ent | - | vehicle |
| `0xD592797508A108A0` | _ENTITY_SEAT_<?> | ent | - | vehicle |
| `0x0B4FE790A3F92FF0` | _GET_ENTITY_<?> | ent, i | i | vehicle |
| `0x4940038CC22DA48C` | _GET_ENTITY_<?> | ent | i | vehicle |
| `0xFDC3FF6D4426BD55` | _GET_ENTITY_<?> | ent | i | vehicle |
| `0x1DCC2C16FEAFF6BF` | _GET_PED_<?> | ent, i | i | vehicle |
| `0xF73BB8B4588F1292` | _GET_PED_<?> | ent | i | vehicle |
| `0x53D9A003883D029E` | _GET_PED_HEALTH_<?> | h | i | vehicle |
| `0xADD262B0CC2E22FE` | _GET_PED_HEALTH_<?> | h | f | vehicle |
| `0xEDC25D1410AB9091` | _GET_PED_HEALTH_<?> | ptr, i | f | vehicle |
| `0x098A5D55219FEBD4` | _GET_VEHICLE_<?> | ent, i | f | vehicle |
| `0x0B586D9EFBE0BE69` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0x0BD67FB8D7739376` | _GET_VEHICLE_<?> | ent, i, i, b | i | vehicle |
| `0x0C9944B00BBAAA5B` | _GET_VEHICLE_<?> | ent, i, i, b | i | vehicle |
| `0x0CB72C05680C2188` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0x0E2EAF351DD42328` | _GET_VEHICLE_<?> | ent, i | f | vehicle |
| `0x13D369A3CA56FC2B` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0x14E5F2782BB15189` | _GET_VEHICLE_<?> | ent, i, b | i | vehicle |
| `0x1595C752D7F33290` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0x1721E2C44D50D142` | _GET_VEHICLE_<?> | ent, i | f | vehicle |
| `0x1A15286F2D390FFA` | _GET_VEHICLE_<?> | ent, ent | i | vehicle |
| `0x1A222320871FDED3` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0x1CCF9BB8A9653CFA` | _GET_VEHICLE_<?> | ent, i | i | vehicle |
| `0x1D786AA96BCE2FAF` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0x22F74E670A7452D6` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0x2406FA358778EF86` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0x27E7B33B0CC9215F` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0x2D38D84FA78DE555` | _GET_VEHICLE_<?> | ent, i, i | i | vehicle |
| `0x2FB102F52A8CC950` | _GET_VEHICLE_<?> | ent, ptr, ent | i | vehicle |
| `0x2FB2FA06BE5442A1` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0x3090BE32D0316550` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0x37092468DD860B52` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0x3B8DE6D73078E050` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0x3C78FFBE0EB10A9B` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0x3FCAEFF921DFB6A6` | _GET_VEHICLE_<?> | ent | f | vehicle |
| `0x42BCC36F0815FE67` | _GET_VEHICLE_<?> | ent, ent | i | vehicle |
| `0x44C7D18B3358FD04` | _GET_VEHICLE_<?> | ent | f | vehicle |
| `0x46BF6C6691559A1D` | _GET_VEHICLE_<?> | ent, i | vec | vehicle |
| `0x46E82A5954F3ADAE` | _GET_VEHICLE_<?> | ent | f | vehicle |
| `0x482590AB1FA75036` | _GET_VEHICLE_<?> | ent | ent | vehicle |
| `0x5480F51BCA4DD119` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0x55884961C95B8932` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0x5B532239C068DB3A` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0x5F92584040AFFA8B` | _GET_VEHICLE_<?> | ent, i | i | vehicle |
| `0x668E1BDBC2DA5019` | _GET_VEHICLE_<?> | ent, i | i | vehicle |
| `0x6740619AD7787698` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0x67DBA2EBEC606795` | _GET_VEHICLE_<?> | ent | f | vehicle |
| `0x6BC62C6CCDC75E99` | _GET_VEHICLE_<?> | ptr, ent | f | vehicle |
| `0x6CD4873A6CEDFAC5` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0x75184D8663916D1F` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0x7B4F18B61EF608EC` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0x81289C2011ED8A5D` | _GET_VEHICLE_<?> | ent, i | vec | vehicle |
| `0x8D195A833E7B9681` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0x8E42F445123DFA25` | _GET_VEHICLE_<?> | ent, i | i | vehicle |
| `0x9399B76927E69743` | _GET_VEHICLE_<?> | ptr, ptr, i | i | vehicle |
| `0x9C80E5122448EE26` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0xA6F550B006AEC831` | _GET_VEHICLE_<?> | ptr, ent | i | vehicle |
| `0xA95B3C2418E398C3` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0xB06B500DCD937238` | _GET_VEHICLE_<?> | ent, i | i | vehicle |
| `0xB0FD0B996326BA85` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0xB3E191FB51F0E95F` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0xB64AF11F02C23FA3` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0xB9A1D69F41F0839E` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0xBA26F0546829725B` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0xBEC8F63383D6598D` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0xC427798F0A4DD78D` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0xC6283BF84E39FF5B` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0xCF8C9C9D77880E7A` | _GET_VEHICLE_<?> | ent, ent | i | vehicle |
| `0xD4FDD90280068F62` | _GET_VEHICLE_<?> | ent, i, i, i, ptr, i | i | vehicle |
| `0xD972C27B2C02FCC7` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0xDB6F2B9CDDEE9300` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0xE78CFDF3E21262AF` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0xE8C4A6C5DC9806C9` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0xE92BFD6718D9FDC2` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0xEAF13A1328424614` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0xEE4205B1CDCE0A87` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0xEF99580478F91280` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0xF15B520E5BC58EDA` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0xF6534AAD44D4B5D5` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0xF7EA3C00D74A1F86` | _GET_VEHICLE_<?> | ent | i | vehicle |
| `0xFE34BDA9FCF6B6B6` | _GET_VEHICLE_<?> | ent, i | vec | vehicle |
| `0x08DEC77710F86AAA` | _GET_VEHICLE_DIRT_<?> | ent | f | vehicle |
| `0x0A701377E82B5CF3` | _GET_VEHICLE_DIRT_<?> | ent | f | vehicle |
| `0x5F025CB9FDEB6D7D` | _GET_VEHICLE_DIRT_<?> | ent | f | vehicle |
| `0x9A0C5429826FCC3C` | _GET_VEHICLE_DIRT_<?> | ent | i | vehicle |
| `0x1A7C08EC2F2AD549` | _GET_VEHICLE_ENGINE_<?> | ent, ent | i | vehicle |
| `0x6A3A984C13B3B0E7` | _GET_VEHICLE_ENGINE_<?> | ent | i | vehicle |
| `0xCAC43A3DF62352DD` | _GET_VEHICLE_ENGINE_<?> | ent | i | vehicle |
| `0xD7975CEE62DF45D9` | _GET_VEHICLE_ENGINE_<?> | ent | i | vehicle |
| `0x127FAA37E18754BC` | _GET_VEHICLE_HEALTH_<?> | ent, i | f | vehicle |
| `0x282FA1C2890CEA5F` | _GET_VEHICLE_HEALTH_<?> | ent, i | i | vehicle |
| `0x3A3276E85EA2736E` | _GET_VEHICLE_HEALTH_<?> | ent, i, i | i | vehicle |
| `0x3AF90116C7183177` | _GET_VEHICLE_HEALTH_<?> | ent, i | f | vehicle |
| `0x7E4128590A47CC92` | _GET_VEHICLE_HEALTH_<?> | ent | i | vehicle |
| `0xAB22C6F2876507BD` | _GET_VEHICLE_HEALTH_<?> | ent | i | vehicle |
| `0xC2A9EC39C422A806` | _GET_VEHICLE_HEALTH_<?> | ent | f | vehicle |
| `0xD47F7ED518D78418` | _GET_VEHICLE_HEALTH_<?> | ent | f | vehicle |
| `0xD525D75318B2353C` | _GET_VEHICLE_HEALTH_<?> | ent, i, i | i | vehicle |
| `0x4D649D5A69C1BD17` | _GET_VEHICLE_LIGHTS_<?> | ent, i | i | vehicle |
| `0x67AB7A0838693A63` | _GET_VEHICLE_LIGHTS_<?> | ent, i | i | vehicle |
| `0x72108D977846C5D0` | _GET_VEHICLE_LIGHTS_<?> | ent, i | i | vehicle |
| `0xFC9D0AD97D30A03C` | _GET_VEHICLE_LIGHTS_<?> | ent, i | i | vehicle |
| `0x219079AB3CB207EC` | _GET_VEHICLE_LOOK_<?> | ent | i | vehicle |
| `0xC5FDA9F7CD48D9FF` | _GET_VEHICLE_LOOK_<?> | ent | i | vehicle |
| `0xF5794C05D9290ABC` | _GET_VEHICLE_LOOK_<?> | ent | i | vehicle |
| `0x21198AC5880B28AC` | _GET_VEHICLE_PHYSICS_<?> | ent | i | vehicle |
| `0x0BE9ACFC940DE496` | _GET_VEHICLE_SEAT_<?> | ent | i | vehicle |
| `0x73ECAFC5B85FCEBB` | _GET_VEHICLE_SEAT_<?> | ent | i | vehicle |
| `0x7C4A420DE0927E91` | _GET_VEHICLE_SEAT_<?> | ent | i | vehicle |
| `0xD1B461FC37233075` | _GET_VEHICLE_SEAT_<?> | ent | i | vehicle |
| `0x3FFEBA819F9FD60A` | _GET_VEHICLE_TYRE_<?> | ent | i | vehicle |
| `0x4F69C0F97CCD0A35` | _GET_VEHICLE_TYRE_<?> | ent | i | vehicle |
| `0x9189233313C710AC` | _GET_VEHICLE_TYRE_<?> | ent | i | vehicle |
| `0xB2A7B40FB307E3DD` | _GET_VEHICLE_TYRE_<?> | ent | i | vehicle |
| `0xEAD93914F4F2AE6F` | _GET_WEAPON_<?> | ent | i | vehicle |
| `0x480901571F47CE59` | _PED_<?> | ent | - | vehicle |
| `0x7F0389929C8724FE` | _PED_SEAT_<?> | ent | - | vehicle |
| `0x5A75DDC1186C4668` | _SET_ENTITY_<?> | ent, f | - | vehicle |
| `0x0CC0B6F6B3F609C7` | _SET_PED_<?> | ptr, i | - | vehicle |
| `0x6C780BC5BBF8C1C0` | _SET_PED_<?> | ent, i | - | vehicle |
| `0x6D028598F91FEBEC` | _SET_PED_<?> | h | - | vehicle |
| `0x6FB943AA32795E6E` | _SET_PED_<?> | ptr, i | - | vehicle |
| `0x70FC2BB90F213B00` | _SET_PED_<?> | h | - | vehicle |
| `0x81B7D300CAD6E34D` | _SET_PED_<?> | ptr, i | - | vehicle |
| `0xA39FA4DD3F91F338` | _SET_PED_<?> | h | - | vehicle |
| `0xD53B89EF900F8F54` | _SET_PED_<?> | ptr, i | - | vehicle |
| `0xFFE8FBF09FF2555D` | _SET_PED_<?> | ptr, i | - | vehicle |
| `0x9CDD08BFDE9ED873` | _SET_PED_HEALTH_<?> | ptr, i, i, ?, i | - | vehicle |
| `0x00D76C63BC94B752` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x039B66B0C22181AA` | _SET_VEHICLE_<?> | ent, i, i | - | vehicle |
| `0x04EAE2A0D72C38BF` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x07D64BA4BED55C55` | _SET_VEHICLE_<?> | ptr, ent | - | vehicle |
| `0x07E9C92EEC14D8A4` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x09BC1070B32D8BD9` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x0E6ECF1C245613A7` | _SET_VEHICLE_<?> | ent, ent | - | vehicle |
| `0x0FF237CD046BCD0F` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x112FE25D2FF11EC7` | _SET_VEHICLE_<?> | ent, f | - | vehicle |
| `0x119635536CC86D8E` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x11ECF43F24F334C0` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x12200912444685B0` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x12F6388599A76A09` | _SET_VEHICLE_<?> | ent, ?, ?, ?, i | - | vehicle |
| `0x1440C81C22EFF31E` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x148D253A58F70D6A` | _SET_VEHICLE_<?> | ent, i, i | - | vehicle |
| `0x15A392F3BE10012F` | _SET_VEHICLE_<?> | ent, ptr, i, ?, ?, ptr, f, b | - | vehicle |
| `0x15A8D414E7A35DC4` | _SET_VEHICLE_<?> | ent, f | - | vehicle |
| `0x175210AED6D16017` | _SET_VEHICLE_<?> | ent, f | - | vehicle |
| `0x1AD3930C68CFA872` | _SET_VEHICLE_<?> | ent, i, i | - | vehicle |
| `0x1B34698A7F7E8794` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x1B9C1D158B720C17` | _SET_VEHICLE_<?> | ent, f, f, f | - | vehicle |
| `0x2028E822EB5D2B44` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x20A01C981840D3DE` | _SET_VEHICLE_<?> | ptr, ent | - | vehicle |
| `0x211100CAE409CC8F` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x214452E3787C9FCD` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x239E7047ECACEBD3` | _SET_VEHICLE_<?> | ent, ent, i | - | vehicle |
| `0x23A7A4429A41EACE` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x25E1A7CCE49C0CF5` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x2B04D92D74EB602D` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x2EC822AA99C53D68` | _SET_VEHICLE_<?> | ent, i, i | - | vehicle |
| `0x3662484A019EC053` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x399E0CA5841E1407` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x3D3EFDBC5EF45AE0` | _SET_VEHICLE_<?> | ent, f | - | vehicle |
| `0x3D4DCE627CB666A2` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x3D56226E656A4724` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x3DC6DBB87789B026` | _SET_VEHICLE_<?> | ent, f | - | vehicle |
| `0x44910DF88ADCA835` | _SET_VEHICLE_<?> | ent, i, f, f | - | vehicle |
| `0x45EDAF98C943DDED` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x480A9699F266E31D` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x4BBD850EEB898E4A` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x4BC5A54C77EE34E7` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x4DE55F6043573D55` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x50A8695BA4DD157D` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x50DA6AD7E0691AF6` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x52217E13FD005437` | _SET_VEHICLE_<?> | ent, ent | - | vehicle |
| `0x5301BE5AE8740118` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x545A532061BB3115` | _SET_VEHICLE_<?> | ptr, ptr, f | - | vehicle |
| `0x587DBD5A922CB14D` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x5B8FBCE89C08F648` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x5EACBDEB0F91A9D4` | _SET_VEHICLE_<?> | ent, b, i | - | vehicle |
| `0x62DC67671EB57C32` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x644FAD83099BCA80` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x6491AA8BD4A69DB8` | _SET_VEHICLE_<?> | ent, f, f, i, i | - | vehicle |
| `0x67096786675FFCB9` | _SET_VEHICLE_<?> | ent, f | - | vehicle |
| `0x67ECBD982B3D09A5` | _SET_VEHICLE_<?> | ent, ptr, i, i | - | vehicle |
| `0x68DE53D66EC185BE` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x6B577B79D6CBA4DA` | _SET_VEHICLE_<?> | ent, ent | - | vehicle |
| `0x6E20D1C36CF323AE` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x73018455AC002583` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x78E49D9AE5D899D9` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x796B354617DD1CEB` | _SET_VEHICLE_<?> | ent, f, f | - | vehicle |
| `0x7A846B2858D4E40C` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x7B82813A5F4CB43F` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x7B979FB614C5499E` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x7BD652D27F35005D` | _SET_VEHICLE_<?> | ent, f, i | - | vehicle |
| `0x7DC679BC88D6D0F1` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x8604DA1A956F997C` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x9057E2A16DD88D98` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x91753F641F5D1848` | _SET_VEHICLE_<?> | ent, ent | - | vehicle |
| `0x92D2F165D48A28BA` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x9329D1192BF3BB2D` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x93B1AD06A957D264` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x93B934401587D3FF` | _SET_VEHICLE_<?> | ent, i, i | - | vehicle |
| `0x965BAB901B3D392E` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x975A19DEEE7F7124` | _SET_VEHICLE_<?> | ent, f | - | vehicle |
| `0x9873BFAF9451F639` | _SET_VEHICLE_<?> | h | - | vehicle |
| `0x9D56A17DE82BD0C7` | _SET_VEHICLE_<?> | ent, f | - | vehicle |
| `0xA1F1DEE0AEDBD5CF` | _SET_VEHICLE_<?> | ent, f | - | vehicle |
| `0xA27BA470752F9564` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xA647587907CCC565` | _SET_VEHICLE_<?> | ent, f | - | vehicle |
| `0xA6B7FAA17851B238` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xA6EC0A6FABFA920B` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xA8021EF79500BB16` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xAA47986C76046EAA` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xAD1695F626AD9EE8` | _SET_VEHICLE_<?> | ent, i, i | - | vehicle |
| `0xB32331A3C746CB20` | _SET_VEHICLE_<?> | ent, ent | - | vehicle |
| `0xB38E458478468B1A` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xB400FB7162A3A5BE` | _SET_VEHICLE_<?> | ent, ent, i | - | vehicle |
| `0xB453528FA42C4386` | _SET_VEHICLE_<?> | ptr, ent | - | vehicle |
| `0xB48B18AC6B115480` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xB4CE654F54B6E26B` | _SET_VEHICLE_<?> | ent, f, f, i | - | vehicle |
| `0xB9CC3597CC6ED20C` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xBA00E44BE991C666` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xBAFAA7F73ED6833B` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xBCAEA8542F700DA7` | _SET_VEHICLE_<?> | ptr, ptr, i | - | vehicle |
| `0xBD1954EDD1219FC6` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xBD344EA606A608E5` | _SET_VEHICLE_<?> | ent, ent, f, f, f, f, f, f, f, f, f, i, i, i | - | vehicle |
| `0xBDCF7852670F10D8` | _SET_VEHICLE_<?> | ent, f | - | vehicle |
| `0xBF8DB1700AE93DC1` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xBFF4BED033D87F63` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xC4988093EB9C438F` | _SET_VEHICLE_<?> | ptr, ptr, i | - | vehicle |
| `0xC8BFEBB65D78B4E6` | _SET_VEHICLE_<?> | ent, i, f | - | vehicle |
| `0xC94FBBCAD4B9A1F2` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xCC88631CFFBC6758` | _SET_VEHICLE_<?> | ent, ?, i | - | vehicle |
| `0xCE8D72FFBB04E340` | _SET_VEHICLE_<?> | ent, ptr, i | - | vehicle |
| `0xD1CDEF5332C972AB` | _SET_VEHICLE_<?> | ent, i, i | - | vehicle |
| `0xD37DE96EBD7E76AF` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xD5DF19643D726C73` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xDB92BB9C153F1B6B` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xDC7C7DA891F2910A` | _SET_VEHICLE_<?> | ent, f | - | vehicle |
| `0xDC8C88C37BC1E494` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xDC987046E61C3B9E` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xDD0FC4180A6C4582` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xDF5BB823580520A2` | _SET_VEHICLE_<?> | ent, ent, i, i, i | - | vehicle |
| `0xE01AA75E6EB59490` | _SET_VEHICLE_<?> | ent, f | - | vehicle |
| `0xE385B1084ABE6B63` | _SET_VEHICLE_<?> | ent, i, f | - | vehicle |
| `0xE58DF7C6A242574A` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xE6589CA2122D5D42` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xE692876F0EBD24C2` | _SET_VEHICLE_<?> | ptr, ent | - | vehicle |
| `0xE80895E54AD301C5` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xE92DAF88603C3425` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xED60C59FF0F96510` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xEE1A7C2D94AC0B47` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xEF7C1021FB479A54` | _SET_VEHICLE_<?> | ptr, ent | - | vehicle |
| `0xEFC0EC16E9C3227D` | _SET_VEHICLE_<?> | ent, ent | - | vehicle |
| `0xF130C437FD58B580` | _SET_VEHICLE_<?> | ent, i, i | - | vehicle |
| `0xF1A556FF345A1F7A` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xF68C07BB40B1A8E9` | _SET_VEHICLE_<?> | ent, ?, i, ?, ?, ?, i | - | vehicle |
| `0xF695BB46F6B5FD33` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xF912E34CC5C474BD` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0xFA465116B7A4FA10` | _SET_VEHICLE_<?> | ent, i | - | vehicle |
| `0x83EC5DAEB55542D8` | _SET_VEHICLE_DIRT_<?> | ent, i | - | vehicle |
| `0xB9B374CC2F030170` | _SET_VEHICLE_DIRT_<?> | ent, vec, f, i | - | vehicle |
| `0x20040CD6E8318D64` | _SET_VEHICLE_ENGINE_<?> | ent, f | - | vehicle |
| `0x3DF58423E9949391` | _SET_VEHICLE_ENGINE_<?> | ent, i | - | vehicle |
| `0x9D3825FF88C2ACF0` | _SET_VEHICLE_ENGINE_<?> | ent, ptr, ent | - | vehicle |
| `0xB45E11C68DBF9030` | _SET_VEHICLE_ENGINE_<?> | ent, i | - | vehicle |
| `0xBC58A442E1F84703` | _SET_VEHICLE_ENGINE_<?> | ent, i | - | vehicle |
| `0xE0EF4FFB6A7C23C7` | _SET_VEHICLE_ENGINE_<?> | ent, i | - | vehicle |
| `0x54C380911DBA2857` | _SET_VEHICLE_EXTRA_<?> | ent, i | - | vehicle |
| `0xCCCFF4730001EA4B` | _SET_VEHICLE_EXTRA_<?> | ent, ent, i | - | vehicle |
| `0xF79B7B595908D70B` | _SET_VEHICLE_EXTRA_<?> | h | - | vehicle |
| `0x017A5FD5D6677F0C` | _SET_VEHICLE_HEALTH_<?> | ent, i | - | vehicle |
| `0x39BF898F1305D8F6` | _SET_VEHICLE_HEALTH_<?> | ent, i | - | vehicle |
| `0x3D6794180DCB4191` | _SET_VEHICLE_HEALTH_<?> | ent, i | - | vehicle |
| `0x41281B362479E5A8` | _SET_VEHICLE_HEALTH_<?> | ent, ent | - | vehicle |
| `0x4206462198644846` | _SET_VEHICLE_HEALTH_<?> | ent, i | - | vehicle |
| `0x51DC189B5D8AEC27` | _SET_VEHICLE_HEALTH_<?> | ent, i, i, i | - | vehicle |
| `0x5F3B5E8B3A87F93A` | _SET_VEHICLE_HEALTH_<?> | ent, i | - | vehicle |
| `0x763A381E2860FF6B` | _SET_VEHICLE_HEALTH_<?> | ent, i | - | vehicle |
| `0x7D6D6C67FD875D32` | _SET_VEHICLE_HEALTH_<?> | ent, i, f, i, i, vec, i | - | vehicle |
| `0xB7820AED37E20D40` | _SET_VEHICLE_HEALTH_<?> | ent, i | - | vehicle |
| `0xE328B8CEB1FC19FA` | _SET_VEHICLE_HEALTH_<?> | ent, i, f | - | vehicle |
| `0xF4CDF374E3EB9E69` | _SET_VEHICLE_HEALTH_<?> | ent, i | - | vehicle |
| `0x1AE2DB228675D0A9` | _SET_VEHICLE_LIGHTS_<?> | ent, i | - | vehicle |
| `0x1B9107B9A2DDFF65` | _SET_VEHICLE_LIGHTS_<?> | ent, i | - | vehicle |
| `0x322DBCF7D628E999` | _SET_VEHICLE_LIGHTS_<?> | ent, i, i | - | vehicle |
| `0x4F5D183C846CFE99` | _SET_VEHICLE_LIGHTS_<?> | ent, i | - | vehicle |
| `0x7DA10FE89C13A666` | _SET_VEHICLE_LIGHTS_<?> | ent, i | - | vehicle |
| `0x815106AA134B48C1` | _SET_VEHICLE_LIGHTS_<?> | ent, i | - | vehicle |
| `0x88638E3B8C6873BA` | _SET_VEHICLE_LIGHTS_<?> | ent, i | - | vehicle |
| `0xE4DD7ADCA161102B` | _SET_VEHICLE_LIGHTS_<?> | ent, i | - | vehicle |
| `0x0E0FD900737C79F8` | _SET_VEHICLE_LOOK_<?> | ent, i | - | vehicle |
| `0x656F4E4D7BF52DB0` | _SET_VEHICLE_LOOK_<?> | ent, i, i, i | - | vehicle |
| `0xE51D7285C47A12D1` | _SET_VEHICLE_LOOK_<?> | ent, i | - | vehicle |
| `0xA44FA5AF6C1D21B8` | _SET_VEHICLE_PHYSICS_<?> | ent, f | - | vehicle |
| `0x0EF09C0BCE05C4AD` | _SET_VEHICLE_SEAT_<?> | ent, i | - | vehicle |
| `0x128FB78EEF05D67F` | _SET_VEHICLE_SEAT_<?> | ent, i, i, i | - | vehicle |
| `0x2CC5F65D18384C09` | _SET_VEHICLE_SEAT_<?> | ent, ent | - | vehicle |
| `0x65EB595747E04F8D` | _SET_VEHICLE_SEAT_<?> | ent, i | - | vehicle |
| `0x6FB8352B1760566E` | _SET_VEHICLE_SEAT_<?> | ent, ent | - | vehicle |
| `0x066BB7701A1F08A3` | _SET_VEHICLE_TYRE_<?> | ent, b, i | - | vehicle |
| `0x26C8AB6462ED073B` | _SET_VEHICLE_TYRE_<?> | ent, i | - | vehicle |
| `0x94B68849B4AE98AD` | _SET_VEHICLE_TYRE_<?> | ent, i | - | vehicle |
| `0xC29302BCC12E9057` | _SET_VEHICLE_TYRE_<?> | ent, i | - | vehicle |
| `0x0FD5071A3B9FCF98` | _VEHICLE_<?> | ent | - | vehicle |
| `0x10BB3CFC3250A9D5` | _VEHICLE_<?> | ent | - | vehicle |
| `0x2CA2B25AA4F2F072` | _VEHICLE_<?> | ent | - | vehicle |
| `0x422CD0CBFB0FA862` | _VEHICLE_<?> | ent | - | vehicle |
| `0x47C77FC1BD0B5A74` | _VEHICLE_<?> | ent | - | vehicle |
| `0x4C2A12F35187DD87` | _VEHICLE_<?> | ent | - | vehicle |
| `0x52D51748927C61DD` | _VEHICLE_<?> | ent | - | vehicle |
| `0x658EC017F69F28BD` | _VEHICLE_<?> | ent | - | vehicle |
| `0x6701043B76F92249` | _VEHICLE_<?> | ent | - | vehicle |
| `0x696CF6284BD35199` | _VEHICLE_<?> | ent | - | vehicle |
| `0x698DDFF64BCF35EE` | _VEHICLE_<?> | ent | - | vehicle |
| `0x73BC36E97F8814A2` | _VEHICLE_<?> | ent | - | vehicle |
| `0x90DCE48DDC4A0657` | _VEHICLE_<?> | ent | - | vehicle |
| `0xA8BD90BA1AD47A73` | _VEHICLE_<?> | ent | - | vehicle |
| `0xB355AA74DF65D1B5` | _VEHICLE_<?> | ent | - | vehicle |
| `0xB556764C21EF8306` | _VEHICLE_<?> | ent | - | vehicle |
| `0xBC9EDC58F7E8F587` | _VEHICLE_<?> | ent | - | vehicle |
| `0xC2AA01AE86445C34` | _VEHICLE_<?> | ent | - | vehicle |
| `0xC6FD67CD328ED51C` | _VEHICLE_<?> | ent | - | vehicle |
| `0xD7BA8774BEA96B8F` | _VEHICLE_<?> | ent | - | vehicle |
| `0xE620810A20AB3B7E` | _VEHICLE_<?> | ent | - | vehicle |
| `0xF11E7CCD193A47CC` | _VEHICLE_<?> | ent | - | vehicle |
| `0xF5297C699B69D355` | _VEHICLE_<?> | ent | - | vehicle |
| `0x627BE048D91DF1C7` | _VEHICLE_DIRT_<?> | ent | - | vehicle |
| `0xBF4D48DAFE1A0EC1` | _VEHICLE_EXTRA_<?> | ent | - | vehicle |
| `0x6E0B2C1768B0DA7B` | _VEHICLE_HEALTH_<?> | ent | - | vehicle |
| `0x79C3A6DD968D5E7B` | _VEHICLE_LIGHTS_<?> | ent | - | vehicle |
| `0x79CE36F6A8616FA2` | _VEHICLE_LIGHTS_<?> | ent | - | vehicle |
| `0x16622DEA083F0D14` | _VEHICLE_LOOK_<?> | ent | - | vehicle |
| `0x1AAE56AB524CF015` | _VEHICLE_LOOK_<?> | ent | - | vehicle |
| `0x2E5604C482904422` | _VEHICLE_LOOK_<?> | ent | - | vehicle |
| `0xA94B764BC661FD57` | _VEHICLE_LOOK_<?> | ent | - | vehicle |
| `0x3C606152DC93FBC2` | _VEHICLE_SEAT_<?> | ent | - | vehicle |
| `0xD7D7C7A6864E6652` | _VEHICLE_SEAT_<?> | ent | - | vehicle |
| `0x07B4887FF02E094C` | _VEHICLE_TYRE_<?> | ent | - | vehicle |
| `0x1D91856CFCC36D71` | _VEHICLE_TYRE_<?> | ent | - | vehicle |
| `0x203C27638DCA7EED` | _VEHICLE_TYRE_<?> | ent | - | vehicle |
| `0x22DE892D5313DC2E` | _VEHICLE_TYRE_<?> | ent | - | vehicle |
| `0x5BC35F59B5296BF2` | _VEHICLE_TYRE_<?> | ent | - | vehicle |
| `0x6C3A3CC588007F74` | _VEHICLE_TYRE_<?> | ent | - | vehicle |
| `0x7B709051A1569264` | _VEHICLE_TYRE_<?> | ent | - | vehicle |
| `0x8753EB13DE77F4FC` | _VEHICLE_TYRE_<?> | ent | - | vehicle |
| `0xD1C9210493224FBF` | _VEHICLE_TYRE_<?> | ent | - | vehicle |
| `0xF775565A7369F548` | _VEHICLE_TYRE_<?> | ent | - | vehicle |
| `0x04D5B3652DDC5779` | _GET_ENTITY_<?> | ent, i, i, ent | i | weapon |
| `0x0576C0D444F18393` | _GET_ENTITY_<?> | ent, i, i | f | weapon |
| `0x0BA017E7BE1AA375` | _GET_ENTITY_<?> | ent, i, i, ent | i | weapon |
| `0x25CD72995F2B7D30` | _GET_ENTITY_<?> | ent | i | weapon |
| `0x40685E48ED5D7DE5` | _GET_ENTITY_<?> | ent | i | weapon |
| `0x4CE7928F8528FBC5` | _GET_ENTITY_<?> | ent | i | weapon |
| `0x4E8B8FB65B80AA74` | _GET_ENTITY_<?> | ent | i | weapon |
| `0x62918CED7CBC0752` | _GET_ENTITY_<?> | ent | i | weapon |
| `0x6EEF8131DFB05192` | _GET_ENTITY_<?> | ent | i | weapon |
| `0x99AA091336E23A77` | _GET_ENTITY_<?> | ent | i | weapon |
| `0xBE72557D090ABB82` | _GET_ENTITY_<?> | ent | i | weapon |
| `0xC4D79D4D2E1E1788` | _GET_ENTITY_<?> | ent, i, ent | i | weapon |
| `0x516CCA3A3FB37DC3` | _GET_OBJECT_<?> | h | ent | weapon |
| `0xB462B7D1CCF5FD3E` | _GET_OBJECT_<?> | ent | i | weapon |
| `0xCE5A199ACE0F5739` | _GET_OBJECT_<?> | h | ent | weapon |
| `0xE18BBEDBDDCB13CC` | _GET_OBJECT_<?> | ptr, h | i | weapon |
| `0x024B350665F335D4` | _GET_PED_<?> | ent | i | weapon |
| `0x0C76704333786CA0` | _GET_PED_<?> | ent | i | weapon |
| `0x16960EE3286DA07D` | _GET_PED_<?> | ent, i | i | weapon |
| `0x19A0C5033BDC7EBE` | _GET_PED_<?> | ent | i | weapon |
| `0x1DC671CA5DD91A31` | _GET_PED_<?> | ent, i | i | weapon |
| `0x3666A6F0D1E16AE4` | _GET_PED_<?> | ent, i, i | i | weapon |
| `0x462AB879AFF3BBB1` | _GET_PED_<?> | h | i | weapon |
| `0x4B9A8E71926063E3` | _GET_PED_<?> | ent | vec | weapon |
| `0x53FA6326711A0183` | _GET_PED_<?> | ent, i | i | weapon |
| `0x63A9D53D4780C66D` | _GET_PED_<?> | ent | i | weapon |
| `0x6935E212F470F8EE` | _GET_PED_<?> | ent, i | i | weapon |
| `0x6ACBD6952CABDC9E` | _GET_PED_<?> | ent | i | weapon |
| `0x6F1311684178A291` | _GET_PED_<?> | ent, i, i | i | weapon |
| `0x7030AF245D52AA90` | _GET_PED_<?> | ent | i | weapon |
| `0x790A5E6474E3089F` | _GET_PED_<?> | ent | i | weapon |
| `0x82ED7FBC8826B3C3` | _GET_PED_<?> | ent | i | weapon |
| `0x916768C5DC5526AD` | _GET_PED_<?> | ent, i | i | weapon |
| `0x94DEE5E8B9DAF941` | _GET_PED_<?> | ent | i | weapon |
| `0x954E99E9B5AD21EC` | _GET_PED_<?> | ent | i | weapon |
| `0x96F1441FCF093B9A` | _GET_PED_<?> | ent, vec, f | i | weapon |
| `0xA5B2BE144B19336C` | _GET_PED_<?> | ent, i | i | weapon |
| `0xAE5032B6D67DF055` | _GET_PED_<?> | ent, i, i | i | weapon |
| `0xBAC7810A17F0FD26` | _GET_PED_<?> | ent, ent | i | weapon |
| `0xBC06F313686F26B2` | _GET_PED_<?> | ent, i | i | weapon |
| `0xC981A23D29869D65` | _GET_PED_<?> | ent, i | i | weapon |
| `0xC9C4698B309482AE` | _GET_PED_<?> | ent | i | weapon |
| `0xD0E93B68BF567D00` | _GET_PED_<?> | ent | i | weapon |
| `0xD7510256C5C1AE15` | _GET_PED_<?> | h | i | weapon |
| `0xD809B4AB263B9F59` | _GET_PED_<?> | ent | i | weapon |
| `0xE2EB7E2EB1B8BA6C` | _GET_PED_<?> | ent | i | weapon |
| `0xED5232186B69FB6C` | _GET_PED_<?> | ent | i | weapon |
| `0xF380A6478D1C5B1B` | _GET_PED_<?> | ent | i | weapon |
| `0xF7B925104D03C73F` | _GET_PED_<?> | ent, i | i | weapon |
| `0x080ED752EDC9FB6E` | _GET_PED_FLAG_<?> | ent | i | weapon |
| `0x12BD107A5DF6EB7D` | _GET_PED_INVENTORY_<?> | ent | i | weapon |
| `0x78E8893BD9BFBF72` | _GET_PED_INVENTORY_<?> | ent | i | weapon |
| `0xA0567FFC02A30D36` | _GET_PED_INVENTORY_<?> | ent | i | weapon |
| `0xA4B340BDB0255DE6` | _GET_PED_INVENTORY_<?> | ent | i | weapon |
| `0xB242861C8F623782` | _GET_PED_INVENTORY_<?> | ent | i | weapon |
| `0xBA8D5AFA8221D032` | _GET_PED_INVENTORY_<?> | ent | i | weapon |
| `0xC19A80D20BE2AE9D` | _GET_PED_INVENTORY_<?> | ent | i | weapon |
| `0xD1850149DD0BAE01` | _GET_PED_INVENTORY_<?> | ent | i | weapon |
| `0xDCE05283B904C370` | _GET_PED_INVENTORY_<?> | ent | i | weapon |
| `0xEE08AEB317290C94` | _GET_PED_INVENTORY_<?> | ent | i | weapon |
| `0x6B3565F08B6C6D72` | _GET_PED_TASK_<?> | ent | i | weapon |
| `0x8CFC4B146284F076` | _GET_PED_TASK_<?> | ent, f | i | weapon |
| `0x9D116AD25640C507` | _GET_PED_TASK_<?> | ent | i | weapon |
| `0xC8FCA87ACD4A3FA2` | _GET_PED_TASK_<?> | ent | i | weapon |
| `0xCA39FC3F1EE623A8` | _GET_PED_TASK_<?> | ent | i | weapon |
| `0xC2C6F549CEA56D14` | _GET_PED_WEAPON_<?> | ent, ent, ?, ?, i | f | weapon |
| `0xC498B5E24B6DE1D7` | _GET_PED_WEAPON_<?> | ent | i | weapon |
| `0xFA8A33A686CE9E58` | _GET_PED_WEAPON_<?> | ent | i | weapon |
| `0x00D31BCE46639701` | _GET_WEAPON_<?> | ent | i | weapon |
| `0x025CAFF2ACF09065` | _GET_WEAPON_<?> | ent | i | weapon |
| `0x097C22FBD51D88D4` | _GET_WEAPON_<?> | ent, i | i | weapon |
| `0x0BBE7D0D80981DB3` | _GET_WEAPON_<?> | ent, i | i | weapon |
| `0x0BEF5D03B6EBC651` | _GET_WEAPON_<?> | ent | i | weapon |
| `0x1D4245553D40C914` | _GET_WEAPON_<?> | ent, ent | i | weapon |
| `0x24F3F576C9731D15` | _GET_WEAPON_<?> | ent | i | weapon |
| `0x27977681D72C2E0B` | _GET_WEAPON_<?> | ent | i | weapon |
| `0x2EC787B5B6839B3A` | _GET_WEAPON_<?> | ent, i | i | weapon |
| `0x42781B0042461BAD` | _GET_WEAPON_<?> | ent, ent | i | weapon |
| `0x47A38E27535068A9` | _GET_WEAPON_<?> | ent | i | weapon |
| `0x635344FA7BEFA8BF` | _GET_WEAPON_<?> | ent | i | weapon |
| `0x6F96CA1470CDD36D` | _GET_WEAPON_<?> | ent, ent | i | weapon |
| `0x7EB4D8252084C7E1` | _GET_WEAPON_<?> | ent, ent | i | weapon |
| `0xA080DE528DD57632` | _GET_WEAPON_<?> | ent | f | weapon |
| `0xAA9383B0DA81FB6C` | _GET_WEAPON_<?> | ent | i | weapon |
| `0xCC83D880123F409D` | _GET_WEAPON_<?> | ent, i | i | weapon |
| `0xD6344483D0CD661B` | _GET_WEAPON_<?> | ent, f, f | i | weapon |
| `0xD987FDDB1BFED843` | _GET_WEAPON_<?> | ent | i | weapon |
| `0xDE70272384A816A7` | _GET_WEAPON_<?> | ent, i | i | weapon |
| `0xE72C15645374D90C` | _GET_WEAPON_<?> | ent | i | weapon |
| `0xE7792AAFEEF5A851` | _GET_WEAPON_<?> | ent | i | weapon |
| `0xF6BA60FB7DFB224A` | _GET_WEAPON_<?> | ent, i | i | weapon |
| `0xFC9F28BE7220A67E` | _GET_WEAPON_<?> | ent | i | weapon |
| `0x6A3EE91456A88ADE` | _OBJECT_<?> | ent | - | weapon |
| `0x338BA50A44ED0EE7` | _PED_<?> | ent | - | weapon |
| `0x44A2FA4AF7437839` | _PED_<?> | ent | - | weapon |
| `0x45C31B9F8782A497` | _PED_<?> | ent | - | weapon |
| `0x63F2CFDEDA1DC8D3` | _PED_<?> | ent | - | weapon |
| `0x9969DAA0EF7B46F3` | _PED_<?> | ent | - | weapon |
| `0x99C31C733F25BFC5` | _PED_<?> | ent | - | weapon |
| `0xC1C7C0904B53C419` | _PED_<?> | ent | - | weapon |
| `0xEFD6DB54B79843AA` | _PED_<?> | ent | - | weapon |
| `0x7DE5578A4424564E` | _PED_HEALTH_<?> | ent | - | weapon |
| `0xD323463F4E179BC7` | _PED_INVENTORY_<?> | ent | - | weapon |
| `0x2D1DB6A23A7663B3` | _PED_WEAPON_<?> | ent | - | weapon |
| `0x022B466821EE9130` | _SET_ENTITY_<?> | ent, i | - | weapon |
| `0x13BA7A0C119878CD` | _SET_ENTITY_<?> | ent, ent, f, f | - | weapon |
| `0x46D70CF796A253D2` | _SET_ENTITY_<?> | ptr, ent | - | weapon |
| `0x76F4E17736ADDD93` | _SET_ENTITY_<?> | ent, i | - | weapon |
| `0x95D8CC32BFAFCE0B` | _SET_ENTITY_<?> | ent, i, ?, f | - | weapon |
| `0xF96D5A8E41EFEA9D` | _SET_ENTITY_<?> | ent, i | - | weapon |
| `0x20EC7702F599BCE0` | _SET_OBJECT_<?> | h, ?, i | - | weapon |
| `0x3B63083E829E8335` | _SET_OBJECT_<?> | h | - | weapon |
| `0x3CE0D06D17E5230F` | _SET_OBJECT_<?> | h, ?, i | - | weapon |
| `0x47ED6DBD9052004A` | _SET_OBJECT_<?> | h, ?, i | - | weapon |
| `0x5372511E1F717AFE` | _SET_OBJECT_<?> | h, ?, i, vec | - | weapon |
| `0x560B2C8F98982057` | _SET_OBJECT_<?> | h, ?, i, vec | - | weapon |
| `0xA2A64F95E82383DD` | _SET_OBJECT_<?> | h | - | weapon |
| `0xCC07BD2C9EB2F4BA` | _SET_OBJECT_<?> | h | - | weapon |
| `0xDD9AF6E8DA22B212` | _SET_OBJECT_<?> | h | - | weapon |
| `0xE0F77EF5F108143D` | _SET_OBJECT_<?> | ptr, ptr, h | - | weapon |
| `0x2C5AF4C43264E58B` | _SET_OBJECT_PROJECTILE_<?> | ptr, ptr, i | - | weapon |
| `0x9EA506425251CEF5` | _SET_OBJECT_PROJECTILE_<?> | ptr, ptr, i | - | weapon |
| `0x05EEB529A39B2789` | _SET_PED_<?> | ent, ent | - | weapon |
| `0x0F456975F69039B3` | _SET_PED_<?> | ent, i, i | - | weapon |
| `0x13271B19192BEE83` | _SET_PED_<?> | ent, f | - | weapon |
| `0x13F607AA1635F0E1` | _SET_PED_<?> | ent, f | - | weapon |
| `0x1C20467F01ED5D89` | _SET_PED_<?> | ent, i, i | - | weapon |
| `0x1FC70F329BB6F5B9` | _SET_PED_<?> | ptr, i, i, ent, i | - | weapon |
| `0x2190BED3ECEB9AE7` | _SET_PED_<?> | ent, f, i | - | weapon |
| `0x255D8C0D2A8AA6A7` | _SET_PED_<?> | ent, i | - | weapon |
| `0x2B88CDD863B13AF6` | _SET_PED_<?> | ent, i | - | weapon |
| `0x3B9D8736CB06CE45` | _SET_PED_<?> | ptr, ent | - | weapon |
| `0x43D5F41AED047FF0` | _SET_PED_<?> | h, ?, f, i | - | weapon |
| `0x4507AB24F1A1BD0E` | _SET_PED_<?> | ent, ent | - | weapon |
| `0x4A65139BDC9381C0` | _SET_PED_<?> | ent, vec, i | - | weapon |
| `0x5014CBD0304182E2` | _SET_PED_<?> | ent, i | - | weapon |
| `0x58A5FA329C21404B` | _SET_PED_<?> | ent, f | - | weapon |
| `0x5BA70317CD6A8746` | _SET_PED_<?> | ent, ?, i, i, i | - | weapon |
| `0x67680E44A9AF860E` | _SET_PED_<?> | ptr, ent | - | weapon |
| `0x6A27F4C73C40C1A5` | _SET_PED_<?> | ent, vec | - | weapon |
| `0x71AFD7922C6D05A4` | _SET_PED_<?> | ptr, ptr, ent, b, i | - | weapon |
| `0x73406ED11F4030B6` | _SET_PED_<?> | ent, f | - | weapon |
| `0x76570C38C86DF1F3` | _SET_PED_<?> | ent, i | - | weapon |
| `0x778A1EDA835E6355` | _SET_PED_<?> | ent, i | - | weapon |
| `0x80EDDF9E68B3948F` | _SET_PED_<?> | ent, i | - | weapon |
| `0x90BBF18029130F9D` | _SET_PED_<?> | ent, i, i | - | weapon |
| `0x9610BF2F2B098A0D` | _SET_PED_<?> | ptr, ptr, i, ent, b, i | - | weapon |
| `0x96FB48A4A6113751` | _SET_PED_<?> | ent, ent | - | weapon |
| `0x9E756C70052AED9B` | _SET_PED_<?> | ent, i, f | - | weapon |
| `0xAA1583712AD20CFC` | _SET_PED_<?> | ptr, ent, i | - | weapon |
| `0xADD7D9C0205EDC80` | _SET_PED_<?> | ptr, ptr, ent | - | weapon |
| `0xBB479BFA6AEB504A` | _SET_PED_<?> | h | - | weapon |
| `0xCFFBC2925714DF35` | _SET_PED_<?> | ent, i | - | weapon |
| `0xD23A06ED14825609` | _SET_PED_<?> | ent, i | - | weapon |
| `0xD24BF2C8F2E87588` | _SET_PED_<?> | ent, f | - | weapon |
| `0xE56DFA02B0C7B1A4` | _SET_PED_<?> | ent, i, i | - | weapon |
| `0xF4F8302A9720DDC6` | _SET_PED_<?> | ptr, ent | - | weapon |
| `0xFFE64C367C8FF442` | _SET_PED_<?> | ent, i | - | weapon |
| `0x6B7AB5B6B0A7B729` | _SET_PED_FLAG_<?> | ent, i, i | - | weapon |
| `0x9BAAB367846C7BE1` | _SET_PED_INVENTORY_<?> | ent, ?, ?, i | - | weapon |
| `0xC0E4642E65478112` | _SET_PED_INVENTORY_<?> | ent, i | - | weapon |
| `0xEA2BB98924C11E6C` | _SET_PED_INVENTORY_<?> | ent, i | - | weapon |
| `0xFB2F78A04FC0C8EE` | _SET_PED_INVENTORY_<?> | ent, i | - | weapon |
| `0x8540D7475BA32A23` | _SET_PED_TASK_<?> | ptr, ent, ent, i, ?, i | - | weapon |
| `0xD5E67457C2683A11` | _SET_PED_WANTED_<?> | ent, b | - | weapon |
| `0x1ACCEB7BC3D619F5` | _SET_PED_WEAPON_<?> | ent, i, i | - | weapon |
| `0x230E8BDB5C8E9588` | _SET_PED_WEAPON_<?> | ent, i | - | weapon |
| `0x4EE5B0CDE747CC22` | _SET_PED_WEAPON_<?> | ent, i | - | weapon |
| `0x6442E99B24BDFAB4` | _SET_PED_WEAPON_<?> | ent, i | - | weapon |
| `0x74A4D9418BADF123` | _SET_PED_WEAPON_<?> | ent, i | - | weapon |
| `0xA7EA74E43F9AD851` | _SET_VEHICLE_<?> | ent, i, i, vec, i, i, i | - | weapon |
| `0x0FF370C83441E757` | _SET_WEAPON_<?> | ent, i | - | weapon |
| `0x1782B2A3176DB5F1` | _SET_WEAPON_<?> | ent, ent | - | weapon |
| `0x263424AFBCBFBE12` | _SET_WEAPON_<?> | ent, i | - | weapon |
| `0x2B4E089BA69A7F64` | _SET_WEAPON_<?> | ent, i | - | weapon |
| `0x5E4DAB1B523144E7` | _SET_WEAPON_<?> | ent, f | - | weapon |
| `0x86136ED3E98E15B0` | _SET_WEAPON_<?> | ent, i | - | weapon |
| `0x9666E63C9AF239FB` | _SET_WEAPON_<?> | ent, i, i, i | - | weapon |
| `0xA63E7E095D355162` | _SET_WEAPON_<?> | ptr, i | - | weapon |
| `0xA7EBF496566D6210` | _SET_WEAPON_<?> | ptr, ptr, i, i, i, i, ?, ?, vec, i, f, i | - | weapon |
| `0xCC3E4B57B7CE42AB` | _SET_WEAPON_<?> | ent, f | - | weapon |
| `0xD582B233A47DC5D1` | _SET_WEAPON_<?> | ptr, ptr, i, i, i, vec, ent | - | weapon |
| `0xDE5C317E1F242342` | _SET_WEAPON_<?> | ptr, i, i, ptr, ptr, ent, i | - | weapon |
| `0xF293FF178DF6CD4B` | _SET_WEAPON_<?> | ent, i | - | weapon |
| `0xFCE6DF4CC56FA9C8` | _SET_WEAPON_<?> | ent, f | - | weapon |
| `0x1EEE791FC7DFAD5E` | _SET_WEAPON_INVENTORY_<?> | ent, ent, i | - | weapon |
| `0x0EDAF24C4F42011D` | _WEAPON_<?> | ent | - | weapon |
| `0x2A165B97AEDD7CE4` | _WEAPON_<?> | ent | - | weapon |
| `0x37FAB8C8CE7F39E4` | _WEAPON_<?> | ent | - | weapon |
| `0x77C9FD563BA89632` | _WEAPON_<?> | ent | - | weapon |
| `0xA090BB4E508ADB54` | _WEAPON_<?> | ent | - | weapon |
| `0xD648B8B1C7FFB862` | _WEAPON_<?> | ent | - | weapon |

## Unnamed

| Hash | Arguments | Returns | Namespace |
|---|---|---|---|
| `0x03E1D92B25423A35` | h | - | camera |
| `0x06AE570AB66D82EB` | h | - | camera |
| `0x15BCF836160842C5` | h, ?, vec, f, i, i, f | - | camera |
| `0x1D77FD96640D7676` | h, ?, f, f | i | camera |
| `0x1E41D470FA1C2965` | h | - | camera |
| `0x224E1DBA852E7778` | h, ?, i | - | camera |
| `0x27562CE5E8973564` | ptr, i, h | i | camera |
| `0x2B63C47A5A5303F0` | h | - | camera |
| `0x2CF00221E03938D8` | h | - | camera |
| `0x2FD87D99797956E1` | h | - | camera |
| `0x353680C7EFF988BE` | h | - | camera |
| `0x3AE90DD31506F196` | h | - | camera |
| `0x3D071693B6654C41` | h | - | camera |
| `0x3F7352F891FCAF8B` | h | - | camera |
| `0x3F742D3AE00F6D4C` | h | - | camera |
| `0x421665A2B8669A5F` | h | i | camera |
| `0x45F06CF45EEF51DA` | h | - | camera |
| `0x4957A61D1C70F2DF` | h, ?, f, f, f, f | f | camera |
| `0x4A6B5CCCEFA7811A` | h | - | camera |
| `0x4CEEDCC24AA10604` | ptr, i, i | - | camera |
| `0x5C1AA3DF0CD60C71` | h | f | camera |
| `0x5D51AD41BD033BA8` | h | i | camera |
| `0x684AEED2590D8249` | ptr, i | - | camera |
| `0x6F6F1BF6D2B4DF2C` | h, ?, i, i | - | camera |
| `0x7020758A01022391` | h | - | camera |
| `0x71172154609F503F` | h | - | camera |
| `0x719237E0C685CB26` | ptr, i, vec, vec, vec, f, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, f | - | camera |
| `0x7989721DEFD1FBB7` | h | i | camera |
| `0x79E95F6C9DC103FC` | ptr, i | i | camera |
| `0x85DD325BCE8D9E28` | h | - | camera |
| `0x8A3BB2FCB3507760` | h, ?, vec, i, i, i, f | - | camera |
| `0x8F2AF5909D142522` | h | f | camera |
| `0x9A7EE6A1D6661AD0` | h | - | camera |
| `0x9A87E367ADB62BA4` | h | f | camera |
| `0x9DE5429C2D9AB686` | h, ?, f | - | camera |
| `0xA26E871147659F51` | h | f | camera |
| `0xAAFE785D7DF794DE` | ptr, i, i, i | i | camera |
| `0xB10C245BE06C34AA` | h | i | camera |
| `0xB1C4929E3F0CECF8` | h | - | camera |
| `0xB701846E24BBE5E4` | ptr, i | i | camera |
| `0xBCEC04005EA61048` | h | i | camera |
| `0xC4E16243430F7907` | ent, i, i, i | - | camera |
| `0xCD53FC8437702511` | h | - | camera |
| `0xD4A6336CBA38DA2B` | h | - | camera |
| `0xD505EC79F6B13A40` | ptr, i | - | camera |
| `0xD6B5E3B63D7A02DE` | h | i | camera |
| `0xDB223C24C0253DD2` | ent, i, i | - | camera |
| `0xDFA4DD96B0DE810E` | h | - | camera |
| `0xE18B647351886512` | h, ?, f, i | - | camera |
| `0xE72CDC3C0B121FAC` | ptr, i | - | camera |
| `0xE785627253B5B4E5` | h | - | camera |
| `0xEE35B42DB169C5D0` | h, ?, i, i, i | - | camera |
| `0xF9D89F596FC8A650` | ptr, i, i, i, i, i, i, i | - | camera |
| `0xFA5A25197421F11B` | h | - | camera |
| `0x07AE058BDDD392EC` | h | i | clock |
| `0x281B084452BF53D8` | h | - | clock |
| `0x313A665390F9BECD` | ptr, h | - | clock |
| `0x352E720374F7BCBC` | h | i | clock |
| `0x399E0B206844DDFF` | ptr, h | - | clock |
| `0x484E801B01B4B2DF` | h, ?, ?, ?, i | - | clock |
| `0x4EEA37250E2A1346` | h | i | clock |
| `0x55043C6DE50EE2DD` | h | - | clock |
| `0x7D23A5EF4A67E1DF` | h | - | clock |
| `0x8508E2CB3193B91F` | h | - | clock |
| `0x874FA571DF2E3C4B` | h | f | clock |
| `0x8D85DF810E9C5634` | h | i | clock |
| `0x93ABE68735F453C8` | h | - | clock |
| `0xAA05BD7BCC3E29C1` | h | - | clock |
| `0xB8D92EFD5703A770` | ptr, i | - | clock |
| `0xBF3452B158BC08F6` | h | i | clock |
| `0xC47DF8E8CE79AF1C` | h | i | clock |
| `0xCBC750F428797FB8` | ptr, i | - | clock |
| `0xCBD31FB762AAE2C8` | h | - | clock |
| `0xD9EA3C9383EA2D5F` | h | - | clock |
| `0xF003D3B9496D287E` | h | - | clock |
| `0x144D456E691F7AD6` | h | i | entity |
| `0x19ABD85B91CEBB7D` | ptr, ptr, i | - | entity |
| `0x2182A6CDBAE7E971` | ptr, i | - | entity |
| `0x263380AB316081AC` | h | vec | entity |
| `0x29903C7A0C637A32` | ptr, ptr, i, ptr, ptr, h | i | entity |
| `0x2B2BAEAC460E8369` | ent, ent | i | entity |
| `0x2E3C18BC20C353DB` | ent, i | i | entity |
| `0x2FAA28C16C830F1C` | ptr, h | i | entity |
| `0x35CE4BC91654C7BA` | h | - | entity |
| `0x3980B5AE465105CB` | ptr, ptr, vec, i | i | entity |
| `0x47AD80BB81FD40B6` | ent, i, ent | - | entity |
| `0x489EE2373C24DB9B` | ptr, ptr, i | - | entity |
| `0x4EEB383E9AF1CFD9` | h | - | entity |
| `0x51ABEE187023A594` | ent, i, ent | - | entity |
| `0x562E4C2A72A20A2F` | ptr, h | - | entity |
| `0x618BFCE29642D86F` | ptr, ptr, i, i | - | entity |
| `0x6794003CE830F2E7` | ent, i | - | entity |
| `0x7907CD4D8D69CD89` | ent, i, i | i | entity |
| `0x7B3970ECBECF5106` | ptr, ptr, vec | - | entity |
| `0x81CFD7C096D67A69` | h | i | entity |
| `0x90764633157666D2` | ptr, ptr, i, ptr, ptr, i | i | entity |
| `0x935E617EC43B0E02` | ptr, ptr, i, i | i | entity |
| `0x93B20676CEE6B075` | ptr, ptr, i | i | entity |
| `0x9EB040991466AE6B` | ptr, i, i | i | entity |
| `0xB7CABC5805CB43F8` | ptr, h | i | entity |
| `0xCB597BC119FC3BCE` | ptr, ptr, i | - | entity |
| `0xDA2DD28D9463378A` | h | i | entity |
| `0xDD4B49BEFF1901C9` | ptr, ptr, f | i | entity |
| `0xE3EDB5DDBDE4CB12` | ent, i, i, i | - | entity |
| `0xE692F121AA0A2CCA` | ptr, i | i | entity |
| `0xE7140EE413B80B9F` | ptr, i | - | entity |
| `0xEB4BDA9D2F48B992` | h, ?, f | - | entity |
| `0xEC8FD993D6AB21EF` | h, ?, f | - | entity |
| `0xECDA45FE2912BC38` | ptr, h | - | entity |
| `0xF264E6DA6193AEFB` | ptr, i, i, i, ptr, h | i | entity |
| `0xF73E2ACAF9E7A743` | ent, ptr, i | - | entity |
| `0x051A91985E653B3A` | h | - | fire |
| `0x0AD4C346F4CD486B` | h | - | fire |
| `0x2C729AAE36200A80` | ent, ent | i | fire |
| `0x3DF2532E5ACD9A72` | h | i | fire |
| `0x5A8659E2BE07757A` | h | - | fire |
| `0x65813967860DE210` | ent, i | - | fire |
| `0xAC69B7B41EFE003A` | h | - | fire |
| `0xB1E7B22CB8441C23` | ptr, i, i, ?, ?, b | - | fire |
| `0xC402774945653AA1` | h | - | fire |
| `0x0067EE82A39D21CF` | h | i | hud |
| `0x0434E92F06C192B2` | h | - | hud |
| `0x086F87AEE620131E` | h | - | hud |
| `0x16F673F7EF8D8444` | ptr, h | - | hud |
| `0x2721C52BC1154ECB` | h | i | hud |
| `0x2C2F8EDD73C80E8F` | h | - | hud |
| `0x455AEFACDC8EA909` | ptr, i | i | hud |
| `0x528F0329465B2DE0` | h | i | hud |
| `0x5884F8A080EB112A` | ptr, i | i | hud |
| `0x5A73D8FC1A9CBB6E` | h | - | hud |
| `0x5CC58B425D05D95C` | ptr, i | i | hud |
| `0x5FC24D5E36ADEC2C` | ptr, ptr, i | i | hud |
| `0x62A9BE8131B3751D` | h | i | hud |
| `0x6321D48241F15CF0` | h | - | hud |
| `0x68F3A3FA45CE9514` | h | i | hud |
| `0x69C5F4C25BE3A6C6` | h | f | hud |
| `0x6AA98A5ECE88B9C7` | h | i | hud |
| `0x72C7F66A4407ABB9` | h | i | hud |
| `0x80B8CBB6ACCA7A53` | h | - | hud |
| `0x865ECCD833FB256E` | h | - | hud |
| `0x895D8AE7D61C50ED` | h | i | hud |
| `0x8DA7CBB0391AC350` | h | i | hud |
| `0x92024E199580110E` | h | i | hud |
| `0x92C37C7C312577E2` | h | i | hud |
| `0x98DD817C6CDB3EDC` | h | i | hud |
| `0x9949A125D979426A` | h | - | hud |
| `0x9C14A58ACAFF1F22` | h | - | hud |
| `0x9F27FDEB59666A81` | h | i | hud |
| `0xA8A34E5AC8A36D95` | ptr, i | - | hud |
| `0xB072DED4B6622B03` | h | - | hud |
| `0xB29ADB63B686DF13` | h | - | hud |
| `0xB3F48E673F454605` | h | - | hud |
| `0xB632FA114CF4ED4F` | h | - | hud |
| `0xB69F133EADFB8D13` | h | - | hud |
| `0xB82E05472CF0134E` | h | - | hud |
| `0xB91544EC9476D61C` | h | - | hud |
| `0xBA43A917EB3B7F52` | h | - | hud |
| `0xBCCFDDF43BD542E9` | h | - | hud |
| `0xBF64AD50A15D864B` | h | - | hud |
| `0xC0451B94F722C6BE` | ptr, b | - | hud |
| `0xC3144654613674A9` | h | - | hud |
| `0xC40F157BEC0A6D03` | ptr, i, f | - | hud |
| `0xDD0A6164C4CC9BD9` | h, ?, ?, ptr, i | i | hud |
| `0xE0ACE4E7BFA22104` | ptr, i | - | hud |
| `0xE3A87DD4FB9152ED` | h | i | hud |
| `0xE469432E8083F500` | h | i | hud |
| `0xE7D5CA98441B87C8` | h | - | hud |
| `0xE8AC2129CAFCF569` | ptr, i | i | hud |
| `0xEADE61AC0844F396` | h | i | hud |
| `0xF4E94F908573B33D` | h | i | hud |
| `0xF790D5CA9BC464E8` | h | - | hud |
| `0xF97551FBB528A0AE` | h | i | hud |
| `0xFCD1F30D09AB4611` | h | - | hud |
| `0x007D089A5F4A8CBA` | h | i | inventory |
| `0x01E80CB455F4D57A` | ptr, h | i | inventory |
| `0x0307BB72CAD44418` | ptr, h | - | inventory |
| `0x0328E842CB0780BF` | ptr, i, i, h | - | inventory |
| `0x06453B8AE7AE3E39` | h | i | inventory |
| `0x0AAC99DD4E228B5E` | h | i | inventory |
| `0x0B88DA9E042A8057` | ptr, i, i | - | inventory |
| `0x0C684A9E1350568E` | h | - | inventory |
| `0x0CF51CD7FE7BFD8A` | ptr, h | i | inventory |
| `0x1447D878C2BBC92C` | ptr, i | - | inventory |
| `0x14CF9C31606769B5` | ptr, h | i | inventory |
| `0x18CF65CAE4C1D544` | ent, ?, ?, ?, ent | - | inventory |
| `0x1911CB718B03970E` | h | - | inventory |
| `0x1AA4540B8F029320` | h | - | inventory |
| `0x1CBF7518D855D957` | ptr, i | i | inventory |
| `0x1D700EA3D8997483` | h | i | inventory |
| `0x223487AAD381956F` | ptr, i, i | - | inventory |
| `0x33A0BCDC3D828DE9` | ptr, h | i | inventory |
| `0x370F26D5ED02CF31` | ptr, i | i | inventory |
| `0x3804B0766C7C3C45` | ptr, i, i, h | i | inventory |
| `0x3A4F8A203A40DC55` | h | - | inventory |
| `0x3ACEE1955E2D7A53` | ptr, h | i | inventory |
| `0x3B4847F6025E2FB2` | ptr, ptr, i | i | inventory |
| `0x3D6802361C5BBB26` | h | i | inventory |
| `0x3E2BAA92DAD86190` | h | i | inventory |
| `0x3F78690E9BF05522` | ptr, i | i | inventory |
| `0x3FBA615FA8BDD24A` | ptr, h | i | inventory |
| `0x412FBFBBAD843E28` | h | - | inventory |
| `0x47B8464CA68E127D` | ptr, ptr, i | i | inventory |
| `0x4C1CEDAD1A068D83` | h | i | inventory |
| `0x516AB3462C14431D` | ptr, i, i, h | i | inventory |
| `0x5244C93E0454924A` | h | i | inventory |
| `0x526663DE0590F705` | ptr, i | i | inventory |
| `0x54BBBDF3456E23C5` | h | - | inventory |
| `0x59AA21A0E6CDE74E` | h | i | inventory |
| `0x5A40EA054C33F259` | ptr, i | - | inventory |
| `0x5B18E7A46F12F62E` | h | i | inventory |
| `0x5CC9FBE1A2B8EE20` | h | i | inventory |
| `0x5D62B2105F6B4819` | h | i | inventory |
| `0x5EC56300AD7D1084` | h | - | inventory |
| `0x677D547AB69E8E97` | h | - | inventory |
| `0x69BA2F8A74D8585D` | ptr, h | i | inventory |
| `0x6B17F62D4AAF7658` | ptr, h | i | inventory |
| `0x6C2973E1EC132C3D` | h | i | inventory |
| `0x700BF7CCD29D042B` | ptr, i, i, i | i | inventory |
| `0x70B8F3167CBC667E` | h | - | inventory |
| `0x7145869C1D7EF209` | ptr, i, h | - | inventory |
| `0x729BF23DF0F35D0D` | h | i | inventory |
| `0x767DF28F7ACBEBBB` | h | i | inventory |
| `0x7924F9AB59D03AFB` | ptr, i | i | inventory |
| `0x7974A009B6EC32E0` | ptr, h | - | inventory |
| `0x805257DB900F3DE4` | ptr, h | i | inventory |
| `0x816B3FF0E9A2B799` | h, ?, i | i | inventory |
| `0x8494376A48A2BF5C` | ptr, i | i | inventory |
| `0x89A26B655BE4EE2C` | ptr, h | i | inventory |
| `0x8B0CFD21E25B51C4` | h | - | inventory |
| `0x8BAC713CC3A0E4B8` | h | i | inventory |
| `0x8BFBFDE2CEE11699` | ptr, h | i | inventory |
| `0x8F1FD60C134D4A0C` | h | i | inventory |
| `0x8F4C0D000EAB7E44` | ptr, i | i | inventory |
| `0x8FA3EB75D0CF4B5B` | ptr, ptr, h | i | inventory |
| `0x966C9177B27F5C85` | h | i | inventory |
| `0x97EF00AE2929FDB1` | ptr, i | i | inventory |
| `0xA3D6688E35566E81` | h | - | inventory |
| `0xA438C806B972B667` | ptr, h | i | inventory |
| `0xA5E78ACDE0708B78` | ptr, h | i | inventory |
| `0xAAD84E6D43647EEB` | ptr, i | - | inventory |
| `0xB16211843394CBCF` | ptr, i | i | inventory |
| `0xB1C514F4193141C0` | ptr, h | i | inventory |
| `0xB4050785364D865A` | h | - | inventory |
| `0xB48FBC6D23CF4507` | ptr, i | i | inventory |
| `0xB565F6212F904127` | h | i | inventory |
| `0xB5AD4707FB5E74A2` | h | vec | inventory |
| `0xB92F90AC7F21B6AD` | h | i | inventory |
| `0xBA84388F35C64927` | ptr, h | i | inventory |
| `0xBDAD82FDFA0F51C5` | h | - | inventory |
| `0xBEE0057C21BA7283` | ptr, i, i | - | inventory |
| `0xC64DB284D4D105EB` | h | i | inventory |
| `0xC9EDCC5CD8AED9FD` | ptr, h | i | inventory |
| `0xCB42F8FF25FC62F2` | h | i | inventory |
| `0xCB698BE5499AABE9` | h | - | inventory |
| `0xCBAAABFE40F0766F` | h | i | inventory |
| `0xCF585BE8C3E5AD49` | ptr, i, h | - | inventory |
| `0xD164F9540BA81328` | ptr, h | i | inventory |
| `0xD3DDBD29249CD056` | h | - | inventory |
| `0xD4FA814DA5711897` | h | i | inventory |
| `0xD502D51366AA74F3` | h | i | inventory |
| `0xD542F43AAF6245E2` | ptr, i | i | inventory |
| `0xD60FBEFE15804600` | ptr, i, i | i | inventory |
| `0xD6970931B37304B3` | h | - | inventory |
| `0xD790C2F4B1F419C5` | ptr, i, i, i | i | inventory |
| `0xDB556AD884F1EAA1` | h | - | inventory |
| `0xDBEAF62AAB3C57DD` | h | i | inventory |
| `0xDD3CEDB4D0457EDD` | h | i | inventory |
| `0xDF7F8024FCA558F1` | h | i | inventory |
| `0xDFD713058BEEB473` | h | i | inventory |
| `0xE041D5177BD5F2F5` | ptr, i | - | inventory |
| `0xE303B820846F6E53` | ptr, h | i | inventory |
| `0xE31904351FEC1B2A` | h | i | inventory |
| `0xE34EDF9C15A49831` | h | i | inventory |
| `0xE7A071149A73631C` | ptr, h | i | inventory |
| `0xEC3033DE5262205E` | h | - | inventory |
| `0xEEE1A7927BDBDDFD` | ptr, ptr, i, i, ptr, i | i | inventory |
| `0xF1F90ECDD790EABF` | h, ?, h | i | inventory |
| `0xF1FDDA92A0A0FE0D` | ptr, h | i | inventory |
| `0xF67692D39CA33C5A` | h | - | inventory |
| `0xF84A314BE7F31CCE` | - | - | inventory |
| `0xFBEE0B72DA4A38F0` | h | - | inventory |
| `0xFDF92E7C584EED5A` | h | i | inventory |
| `0xFE42D314AE5BFD32` | ptr, h | i | inventory |
| `0xFE58E801D3E689E1` | h | i | inventory |
| `0xFFE079C8E451C6C2` | h | i | inventory |
| `0x000003E800000000` | - | - | misc |
| `0x0027EED4D15D9B32` | h | - | misc |
| `0x004F03956E95666E` | h | - | misc |
| `0x0100000000000000` | - | - | misc |
| `0x01A9E2B2E1441547` | h | - | misc |
| `0x021990947F4E56D6` | ptr, i | - | misc |
| `0x023176B41DE41F5D` | h | - | misc |
| `0x0250A25D02FF11AC` | h | i | misc |
| `0x0272DACEE5EA99AD` | h | i | misc |
| `0x029900C58121D059` | h | - | misc |
| `0x02F2A0E141F18198` | ptr, i, i | - | misc |
| `0x03E9775F2B4218A4` | ptr, i, h | i | misc |
| `0x03EA8FCE23FA8479` | h | i | misc |
| `0x0435B9DE747F9CE2` | h | i | misc |
| `0x046647A0E676706E` | ptr, i, h | i | misc |
| `0x04B2C374EA2D9616` | h | i | misc |
| `0x052867662CC3A791` | h | - | misc |
| `0x0556C8FC52328DC2` | h | i | misc |
| `0x0570E526EFE38435` | ptr, i | i | misc |
| `0x05F23D92E3E4FE8D` | ptr, h | i | misc |
| `0x06553FFF8EA70F66` | h | - | misc |
| `0x067CE418333A1B8A` | ptr, i | i | misc |
| `0x06FB542BB1BCCDC7` | ptr, i | - | misc |
| `0x072D43FA5D8F67C2` | h | - | misc |
| `0x079672557DDCDDD8` | h | i | misc |
| `0x079CC8ACD422F8FD` | h | i | misc |
| `0x07DF407B3A0722FF` | h | i | misc |
| `0x084EA65F90B3C606` | ptr, i, h | i | misc |
| `0x0872A3BC859C70FC` | ptr, i | i | misc |
| `0x0888FECCDB7E6084` | h | - | misc |
| `0x08A5D54B45F63C56` | ptr, i | i | misc |
| `0x08E7C6BC9F842D48` | h | - | misc |
| `0x08FF8E6019BAF963` | h | - | misc |
| `0x0915253D05EC4541` | h | i | misc |
| `0x091F78A6E0F81670` | h | i | misc |
| `0x094D350D658FC9FF` | ptr, i | - | misc |
| `0x096670BC462BAF50` | h | - | misc |
| `0x099EECD180E7F9E9` | h, ?, f, i, h | i | misc |
| `0x09E3FC0CC35714E5` | ptr, i | - | misc |
| `0x0A448C7BE12A8065` | h | - | misc |
| `0x0AA0D35B0AD89469` | h | i | misc |
| `0x0AA7656EB23C0C68` | h | - | misc |
| `0x0BB20F74B5A25613` | h | i | misc |
| `0x0BB4E5BDAF5B995F` | h | - | misc |
| `0x0BBFCA70F8D303A0` | h | i | misc |
| `0x0C201D841C5F1050` | h | - | misc |
| `0x0C32ECC43A566964` | h | - | misc |
| `0x0CA73D1CBCB7EB67` | ptr, i | - | misc |
| `0x0CD6A57D5C8BD79E` | ptr, ptr, h | i | misc |
| `0x0CDE8ACB5D22736D` | h | i | misc |
| `0x0D47F8294BEF4CB2` | h | i | misc |
| `0x0D96F281DFAF76C5` | ptr, i, vec | - | misc |
| `0x0DA33E45F301059F` | h | i | misc |
| `0x0DD97259FFBCB442` | ptr, ptr, i | - | misc |
| `0x0E65466DBDACA6B2` | h | - | misc |
| `0x0EC0B5A6047BD465` | ptr, i | - | misc |
| `0x0EECA5B3CCE76195` | ptr, i, i | - | misc |
| `0x0F7C0675598327EC` | h | i | misc |
| `0x0F8559501E73048A` | ptr, i | - | misc |
| `0x0FA73EDF06E56BE5` | ptr, i | - | misc |
| `0x0FEAC5B8054E4D49` | h | - | misc |
| `0x100615D94FDC6AED` | ent | - | misc |
| `0x101DC030D715D333` | ptr, i | i | misc |
| `0x102D596C28D54642` | h | i | misc |
| `0x1042FF45EADB37E1` | h | i | misc |
| `0x10440F8E0FE74B32` | h | - | misc |
| `0x10487757FAA18802` | h | - | misc |
| `0x107BB423DDF436EA` | h | - | misc |
| `0x10EBE15121CAB32A` | ptr, i, i | i | misc |
| `0x11B15EEA1371A386` | h | - | misc |
| `0x128B4AF1E366DE4D` | h | i | misc |
| `0x12E3B40F13CFCC30` | ent | i | misc |
| `0x13280013DA93A704` | h | i | misc |
| `0x1398B9B9FEC0649D` | ptr, h | - | misc |
| `0x13EDF6655820CE6F` | h | i | misc |
| `0x14530F74F9DD2614` | h | i | misc |
| `0x1460DCEE7DFF25A3` | h | i | misc |
| `0x146B1CD1E0D9C3C3` | ptr, i, i | i | misc |
| `0x14CD904C595AE9FD` | ptr, h | i | misc |
| `0x1686F04F5757B0FB` | h | i | misc |
| `0x16B21D1D1304863F` | h | i | misc |
| `0x16D61BD21189FA24` | ptr, i | - | misc |
| `0x16EB5DC7B31C08F6` | h | i | misc |
| `0x16F835B4613DC2DA` | ptr, i | - | misc |
| `0x1709ABE3666B28F6` | ptr, h | i | misc |
| `0x1739EA0648CE27FD` | ptr, i | - | misc |
| `0x1790CCB4DF2EC0CF` | ptr, i, i | - | misc |
| `0x17DD3CABB194332B` | h | i | misc |
| `0x17FA81CF6B917402` | h | i | misc |
| `0x185C7A594EA92E29` | ptr, i, i | - | misc |
| `0x1883A66F05E02502` | ptr, i | i | misc |
| `0x188CF7D85F250922` | h | - | misc |
| `0x189AD3A2FDAB671C` | h | i | misc |
| `0x1901FB8088931194` | h, ?, vec, f, f, f | i | misc |
| `0x1970F7D08DCC69EC` | ptr, i, i | i | misc |
| `0x1997D1309AC36699` | h | i | misc |
| `0x199A58B6202B1C44` | h | i | misc |
| `0x19AE747E17A5C889` | h, ?, f, i | i | misc |
| `0x19D25903B1E4B747` | h, ?, h | i | misc |
| `0x19FD7C058006B8CD` | ptr, h | - | misc |
| `0x1AAAD5644BD46B02` | ptr, i | i | misc |
| `0x1ACBD22F4F52F0C1` | ptr, i | - | misc |
| `0x1AD580815ED69C46` | h | i | misc |
| `0x1B6671E00CA94D27` | ptr, i | - | misc |
| `0x1BB5DAAD21AA23D1` | h | i | misc |
| `0x1BBEB270B8C1C77B` | ptr, b | - | misc |
| `0x1C5FD52FA5B1E5BE` | ptr, i, ?, i | i | misc |
| `0x1C97BB4B57671734` | h | - | misc |
| `0x1C9988A5E9EC7241` | h | - | misc |
| `0x1D08D64CD52A2376` | h, ?, f, i, i, i, i, h | i | misc |
| `0x1D3E605C8C266E8F` | h | i | misc |
| `0x1D7FBA4C5BE761AA` | ptr, i, i | - | misc |
| `0x1D8CEC47A52B0F48` | h | i | misc |
| `0x1DB7C07A600EA75A` | h, ?, ?, ptr, ptr, ptr, i | - | misc |
| `0x1E39988B8EE0911D` | h | i | misc |
| `0x1EB7555E83290BD6` | h | - | misc |
| `0x1EBA27D032078FA0` | ptr, i | - | misc |
| `0x1F246A04BDDA99AE` | ptr, i | i | misc |
| `0x1F33DC2C833FD48B` | h | - | misc |
| `0x1F92EB6E86D71533` | ptr, i, i | i | misc |
| `0x2041CB14F92D92CD` | h | i | misc |
| `0x204BCBA2DC0FB235` | ptr, i | - | misc |
| `0x205E220513E8BBD1` | h | - | misc |
| `0x2082B2A2816D154D` | ptr, i, i, h | i | misc |
| `0x2193BF6A96393F03` | ptr, i, i | - | misc |
| `0x21BDB85D84375015` | ptr, i | - | misc |
| `0x21E712425D4C26DC` | h | - | misc |
| `0x22659BE4BEDD26A1` | h | - | misc |
| `0x22844464E328C28F` | h | - | misc |
| `0x22F9E65651D3EEE8` | h | - | misc |
| `0x22FB932ECB86D078` | ptr, i | - | misc |
| `0x2387008DF9672C78` | ptr, ptr, ptr, i | - | misc |
| `0x23C6CA4EAF1F38F6` | h | - | misc |
| `0x23F90D5DC9C26249` | h | - | misc |
| `0x24275406D0F56DF7` | h | i | misc |
| `0x245E17293069B62F` | ptr, i | - | misc |
| `0x249A764B1F4692DB` | h | - | misc |
| `0x24F432657ED52B5A` | ptr, h | - | misc |
| `0x25568505BB137518` | h | - | misc |
| `0x257073C642C90323` | h | i | misc |
| `0x25FB18B92A6F2FE1` | h | - | misc |
| `0x26FA619ECE2C18F9` | ptr, i | - | misc |
| `0x272F4B91CAB1B055` | h | - | misc |
| `0x2775E4827D907A69` | h | i | misc |
| `0x2785B3FB4295D0FA` | ptr, i, i | - | misc |
| `0x27AE1A7DF77AC763` | h, ?, i | - | misc |
| `0x27BFC989DE9F7B5B` | h | i | misc |
| `0x27E79D1ED3E8D4CB` | ptr, i, i | - | misc |
| `0x282F8C103DA27291` | h | - | misc |
| `0x2942C9D941FA1070` | ptr, i | i | misc |
| `0x29517EB3D1233D86` | h | i | misc |
| `0x297621194AA4E314` | h | - | misc |
| `0x2979BE146454AA8E` | h | - | misc |
| `0x29BD103B42C45009` | h | - | misc |
| `0x29C54BAFD6B2D9CC` | h | i | misc |
| `0x29CCF77C6C3D946A` | h | - | misc |
| `0x29D25E8CEB64B77F` | h | i | misc |
| `0x29D7CBBB791D763F` | ptr, i | - | misc |
| `0x2A136AFB59D3DF0C` | h | - | misc |
| `0x2A7CF556B27DD496` | h | - | misc |
| `0x2AD2076436266599` | h | - | misc |
| `0x2AF962D0FF6A627F` | h | i | misc |
| `0x2B97DF47AF6EA711` | h | i | misc |
| `0x2BA2D5BE6349EA8C` | ptr, i | - | misc |
| `0x2BE0C75F0255927C` | h | - | misc |
| `0x2BFC148BF0492F25` | ptr, i, i | - | misc |
| `0x2C36CA707D7F4C8F` | h | i | misc |
| `0x2C7BE5A3FA68CDEF` | ptr, i | i | misc |
| `0x2C9486A292777E21` | ptr, i, i | - | misc |
| `0x2CA5AF396475846F` | h | i | misc |
| `0x2D863BDBD9D067A5` | ptr, i | - | misc |
| `0x2DDE16B244EC816F` | h | i | misc |
| `0x2E7A623E6370BD5A` | h | - | misc |
| `0x2E89A454BD6A8373` | h | i | misc |
| `0x2F2C2DDB1F188FC5` | ptr, i | i | misc |
| `0x2F40D851A5AE175E` | h | - | misc |
| `0x2F4A88ADBC88B9E7` | ptr, h | - | misc |
| `0x2F989D7004B07C3F` | h | i | misc |
| `0x2FAD4E388F044CC2` | h | - | misc |
| `0x2FF1B85A20BAE9E1` | h | - | misc |
| `0x3018DD44F15019DC` | h | - | misc |
| `0x30732038B243CD3B` | h | - | misc |
| `0x307E2A711E175731` | ptr, i | - | misc |
| `0x30A139CBBDC97C89` | ptr, i, i | - | misc |
| `0x30C707A4C482EF90` | - | - | misc |
| `0x310E70095B7F69CA` | ptr, i | - | misc |
| `0x313893F4A8CE6F55` | h | f | misc |
| `0x31786E57AA97969D` | h | - | misc |
| `0x31CF9DDB420738AB` | ptr, i, i | i | misc |
| `0x31D7A1B3F5B2A613` | h | - | misc |
| `0x32616B30FE2E8248` | ptr, ptr, i | - | misc |
| `0x32745BC262D684F9` | h | - | misc |
| `0x33451AC70E83BC37` | h | - | misc |
| `0x3354F168955D6D0C` | ptr, i | - | misc |
| `0x33D253FD995F1CE2` | ptr, i | - | misc |
| `0x33F3AD9A608AC56E` | ptr, b | - | misc |
| `0x347FA2EDFFEA438B` | ptr, i, h | i | misc |
| `0x3485F4AEA9569DED` | ptr, i, h | i | misc |
| `0x34C0078901D1C621` | h | i | misc |
| `0x34F86AE695B4F660` | ptr, h | - | misc |
| `0x35AA1A4E49E43CEA` | ptr, i | i | misc |
| `0x36A2FD5E51462329` | h | - | misc |
| `0x36D9BB332F527F59` | h | - | misc |
| `0x36EB3900A8A0EB2F` | ent, ent | i | misc |
| `0x36F111084DF563F4` | h | - | misc |
| `0x375442F85CEAD890` | h | i | misc |
| `0x376812AF05A97A81` | ptr, i | i | misc |
| `0x37A6A63FE57FA549` | h | - | misc |
| `0x37B74C570D5DE885` | h | - | misc |
| `0x37C62CA51CFFFBFF` | ptr, i | - | misc |
| `0x37CE04C68AA1A8A0` | h | - | misc |
| `0x37E7EAF72A7ECC79` | h | i | misc |
| `0x3810B937A8A573E0` | ptr, i | i | misc |
| `0x3812C7965DE32F7B` | h | i | misc |
| `0x382121B2748F00E4` | h | i | misc |
| `0x382E44B1F99F91B5` | h | i | misc |
| `0x382F441F14BAC41F` | h | - | misc |
| `0x38C1AF6813EE286F` | h | - | misc |
| `0x38CDAD58BEC805F2` | ptr, i | i | misc |
| `0x393274A71CE3067D` | ptr, i, h | i | misc |
| `0x39E90BE336D26161` | ptr, h | - | misc |
| `0x3A0AF4C29C855645` | h | i | misc |
| `0x3A44BF3B9E8247F2` | ptr, i | i | misc |
| `0x3AC50C3C66808414` | ptr, i, h | - | misc |
| `0x3AD0964A4EA29E71` | h | i | misc |
| `0x3B4DC664B99D2889` | ent, i | i | misc |
| `0x3B648C6FCA9BB8DD` | ptr, h | i | misc |
| `0x3B9F6C4A576A5640` | h | - | misc |
| `0x3BD829C2732F126A` | h | i | misc |
| `0x3BDA92CAF145DB56` | ptr, i | i | misc |
| `0x3C43E9F6C5800962` | h | i | misc |
| `0x3CC4845128E435CF` | h | - | misc |
| `0x3CE405F3E671A847` | h | - | misc |
| `0x3CFB9100DA269303` | h | i | misc |
| `0x3CFD57A79D6877CE` | h | - | misc |
| `0x3D4A679EFA8D90BC` | ptr, i | i | misc |
| `0x3D5707022479A126` | h | i | misc |
| `0x3DB3E6ECD04CD1B6` | ptr, i | - | misc |
| `0x3DC7ED18A4717EB2` | ptr, i | - | misc |
| `0x3DD1902544B361DE` | h | - | misc |
| `0x3E19E6E89A725429` | ptr, h | - | misc |
| `0x3E6850828449100F` | h | i | misc |
| `0x3E87DBFD88373C07` | h | - | misc |
| `0x3EE3A8EDB00C611A` | h | i | misc |
| `0x3F3ACBCC0677FAF4` | h | i | misc |
| `0x3F61A01D97F4E87F` | h | i | misc |
| `0x3F800000FFFFFFFF` | - | - | misc |
| `0x3FB8B0D662E10230` | h | - | misc |
| `0x40077D8A2516D4DC` | h | i | misc |
| `0x40221393C9671267` | h | i | misc |
| `0x4049F64BD9922282` | h | - | misc |
| `0x4095C5D4D9C37B64` | h | - | misc |
| `0x4120447EF3E09F9E` | h | i | misc |
| `0x412701E11D67D939` | h | - | misc |
| `0x4194D89441A3EFEF` | h | i | misc |
| `0x41A3B779106F0024` | ptr, i, i, i, i | i | misc |
| `0x41E264A6206A2CCB` | h | - | misc |
| `0x4216A58F72734BD2` | h | - | misc |
| `0x425D8DB2F85D0FDD` | ptr, i, ptr, h | i | misc |
| `0x428C3B6501DBFE54` | h | i | misc |
| `0x42941DA5FAB0C91A` | h | - | misc |
| `0x4390F967CB756C77` | h | - | misc |
| `0x43E850F1523BAFEF` | h | - | misc |
| `0x43F6C662AC4B7271` | h | - | misc |
| `0x44237F5568BF8AB6` | h | - | misc |
| `0x450A1E803F60E50E` | h | - | misc |
| `0x452DF102B925F743` | ptr, i | - | misc |
| `0x454974AD8F840A43` | h | vec | misc |
| `0x45A95ACAA3489E76` | ptr, i | i | misc |
| `0x45E7400267E0181B` | h, ?, i | i | misc |
| `0x4660FB5C51610A71` | h | - | misc |
| `0x468C4356AD8674E6` | h | - | misc |
| `0x46CAAF7F04EBA75E` | ptr, i | - | misc |
| `0x4709248C3D8E6098` | h | - | misc |
| `0x476D759F624BD885` | ptr, i | - | misc |
| `0x4772AFEDF55520CC` | h | i | misc |
| `0x47843B2F01E68D8C` | h | - | misc |
| `0x478CCB452B238A2B` | h | - | misc |
| `0x47B44F3D493AC37E` | h | i | misc |
| `0x47BE20CE2B844077` | h | - | misc |
| `0x480014E54CD33903` | ptr, i | - | misc |
| `0x480B3D4C08C4EA8E` | h | i | misc |
| `0x484BDE13288DF543` | ptr, i, i | i | misc |
| `0x4867B623E50FD1C3` | h, ?, f | - | misc |
| `0x488C21F73A69C576` | h | - | misc |
| `0x48C6960883FA7617` | ptr, i | i | misc |
| `0x48E254F24539F00A` | h | i | misc |
| `0x48F99BB6E9DD9D4D` | h | i | misc |
| `0x49C4F0018C4927CC` | ptr, h | - | misc |
| `0x4A38EC146ADCB8B0` | h | - | misc |
| `0x4A471F8B5A8B1353` | h | f | misc |
| `0x4AA9A66CA9376574` | h | vec | misc |
| `0x4BB3B03E90B90753` | h | i | misc |
| `0x4C47CBFF01301B5A` | h | - | misc |
| `0x4C95611645602345` | h | i | misc |
| `0x4D28C916FF0C513B` | h | i | misc |
| `0x4D96E0CBD540401B` | h | - | misc |
| `0x4DE9EE52F9F0508C` | h | i | misc |
| `0x4DF095208267EDC3` | h | - | misc |
| `0x4E2819059500D803` | ptr, i | i | misc |
| `0x4EA87858C27B335A` | h | - | misc |
| `0x4F82B1292711B1BA` | ptr, i | - | misc |
| `0x4FA3A918D3A62600` | h | - | misc |
| `0x4FE6BB85FEA33ED6` | ptr, i | - | misc |
| `0x50309267421BFAA2` | ptr, i, i | i | misc |
| `0x505C1435D0F8B556` | ptr, i | i | misc |
| `0x5071F60BB354A77E` | ptr, i | f | misc |
| `0x50A8836310CB8585` | h | i | misc |
| `0x5113626BDE76A7FC` | h | - | misc |
| `0x516368F76EA0F2D6` | h | - | misc |
| `0x51BF6DDF6E7237B1` | h | i | misc |
| `0x51E810D95B44FFF6` | h, ?, ptr, f | - | misc |
| `0x51F5238905C9A639` | h | - | misc |
| `0x5200D00C0C67AB21` | h | i | misc |
| `0x525936EE924FE9ED` | ptr, h | i | misc |
| `0x526951D18539A63F` | h | - | misc |
| `0x52A5345C81531C7F` | h | - | misc |
| `0x52A875784069DC29` | ptr, i | i | misc |
| `0x52E4BD2C3639D638` | ptr, i, h | - | misc |
| `0x530F84B8F3334ACC` | ptr, i, ptr, h | i | misc |
| `0x53367505DC197C72` | h | f | misc |
| `0x53C4A60D683DA651` | h | i | misc |
| `0x53E6F24E5FE3AEE7` | h | i | misc |
| `0x547E6D1C1BBD6D88` | h, ?, f | - | misc |
| `0x549A950E5103428F` | h | f | misc |
| `0x54A63D96614B0E50` | ptr, h | - | misc |
| `0x54BD042C5F2699A4` | h | - | misc |
| `0x54F8BB06CCFEB1E8` | ptr, i | - | misc |
| `0x553C103F196025BF` | h | - | misc |
| `0x55413AD8FBD994C2` | h | i | misc |
| `0x55BA386B4D608246` | h | - | misc |
| `0x55DF89ED587EA8DF` | h, ?, f | i | misc |
| `0x5620AB87BC663474` | h | - | misc |
| `0x562C7EF61621054C` | ptr, i, i | i | misc |
| `0x56A85F0636EC3719` | h | - | misc |
| `0x56AB15273612967B` | ptr, i, i | - | misc |
| `0x56DA22EEE710CD38` | h, ?, vec, f, f, f, f | - | misc |
| `0x5701BA0F71F4A5FB` | h | i | misc |
| `0x573D03D9781CE434` | h | i | misc |
| `0x576D3C5F2CD8CAE0` | h | - | misc |
| `0x57CF6D095691C719` | h | i | misc |
| `0x581750061E0C2116` | h | - | misc |
| `0x58257ED08C62A66A` | h | i | misc |
| `0x583F7E82D7AEF40D` | ptr, i | i | misc |
| `0x5841BD5608DDAE5F` | ptr, ptr, ptr, vec, vec, f, i, i, i, ?, i | i | misc |
| `0x591D551A3AEFC4CC` | ptr, h | - | misc |
| `0x59394921903842F9` | ptr, i | i | misc |
| `0x59B3347D71B7FBF2` | h | i | misc |
| `0x59C5FD2519E6ADD4` | ptr, i | i | misc |
| `0x5A1D052797B8F304` | h | i | misc |
| `0x5A61BC091BDB0458` | h | - | misc |
| `0x5A927AB28C7653A7` | h | - | misc |
| `0x5A9ADD7EA74AAD19` | h | - | misc |
| `0x5A9D873E78161EBA` | h | i | misc |
| `0x5AA9D48EB12EA410` | h | - | misc |
| `0x5AABB75840D3E886` | ptr, h, ?, ptr, ptr, i, i, i | - | misc |
| `0x5B04A4E43A3A5641` | h | - | misc |
| `0x5BCEDE49ECAADB25` | h | i | misc |
| `0x5C92280F8C31EFBB` | h | - | misc |
| `0x5C9CF2457D368D8B` | ptr, i, h | i | misc |
| `0x5CCA85C227C32007` | ptr, i, i | - | misc |
| `0x5CF9E36084F43F80` | h | i | misc |
| `0x5D4685E6C5EFEE4F` | h | - | misc |
| `0x5D7F2C20F8505C79` | h | - | misc |
| `0x5DC1B8E8C7FA6938` | h | - | misc |
| `0x5DC95A285DF53D4D` | ptr, i | - | misc |
| `0x5E40D52A15D002D1` | ptr, b | i | misc |
| `0x5EB9148687FC9B77` | ptr, i | - | misc |
| `0x5EE48C3A7C3DDCE6` | h, ?, ?, i | - | misc |
| `0x5F1FCCF0AE7A57DB` | h | - | misc |
| `0x5F456E2725862BDD` | ptr, i | - | misc |
| `0x60C3ABAF41CD75E1` | h | f | misc |
| `0x6176263D9ADFEB38` | h, ?, ?, h | - | misc |
| `0x618C23260BB535A9` | h | i | misc |
| `0x61AFCD525911DC6C` | ptr, i, ptr, i | - | misc |
| `0x61BC3587F75FBDFC` | ptr, i | - | misc |
| `0x61E8027667A9FFC6` | ptr, i, i | - | misc |
| `0x6220A49297974C21` | h | - | misc |
| `0x622C67FF3C2BDB16` | h | i | misc |
| `0x627AE424B521075B` | ptr, i | - | misc |
| `0x62AEE2205EAFFC15` | h | i | misc |
| `0x62D6FDFEA82F839E` | h | - | misc |
| `0x634D7D8354291CC0` | ptr, i | - | misc |
| `0x643DD00429F52E8E` | h | - | misc |
| `0x64582A4F8B3D4155` | ptr, ptr, ptr, ptr, i | - | misc |
| `0x6537F43C1BA186C5` | ptr, i | i | misc |
| `0x654F5B4D56EE660C` | h, ?, i | - | misc |
| `0x655434928AD8173A` | h | i | misc |
| `0x65A35CABEDA0A9B5` | h | i | misc |
| `0x65C66DBA6C3C6A4B` | h, ?, i | i | misc |
| `0x66290311F0CBB909` | h | i | misc |
| `0x6674573ADCBC327A` | h | - | misc |
| `0x667EB624B4425D48` | ptr, i | i | misc |
| `0x670513015E5CCC78` | h | - | misc |
| `0x67EA04702D722FD5` | ptr, i | i | misc |
| `0x67F1BF9C5E9C0AA1` | h | - | misc |
| `0x6803B06A9E424E19` | h | i | misc |
| `0x6831EE4F62630BBA` | ptr, h | i | misc |
| `0x68679A54F36E038F` | ptr, i, i | - | misc |
| `0x6879640220779097` | ptr, i, ?, i | i | misc |
| `0x68E60CFD8037E898` | h | - | misc |
| `0x69E55D6C3357A17E` | h | i | misc |
| `0x6A19993CF58EAD74` | ptr, i, h | i | misc |
| `0x6A6B0A7AC35D2D29` | ptr, i, i | i | misc |
| `0x6A74796B707524B6` | h | - | misc |
| `0x6A8C223DC7097FB8` | ptr, i | i | misc |
| `0x6AB115D955C103DB` | h | i | misc |
| `0x6AF9F7BD3763C8DE` | h | - | misc |
| `0x6B56EBD5447CE98C` | h | i | misc |
| `0x6B68A1623F0CEE1E` | h | i | misc |
| `0x6B9D823F6721FBB8` | ent, i | i | misc |
| `0x6BD9D020BE9E9B7C` | h, ?, f | - | misc |
| `0x6C016EBB332ED942` | h | i | misc |
| `0x6C8431D01F4F5EDA` | h | - | misc |
| `0x6C86541175C8A400` | ptr, i, h | i | misc |
| `0x6CCA5195C8F61FA8` | h | i | misc |
| `0x6CE28DBD0B767812` | h | - | misc |
| `0x6D35B9EE98B2FDA3` | ptr, i, h | i | misc |
| `0x6D433D5A67282592` | h | i | misc |
| `0x6D7D3C8D8C395577` | h | i | misc |
| `0x6D8EA72D59D06D57` | ptr, i, h | i | misc |
| `0x6DA2FD9E44C7B556` | ptr, i | - | misc |
| `0x6E175F50E7EE34E6` | ptr, h | i | misc |
| `0x6E17E8E6D54EB2D2` | h | - | misc |
| `0x6E372E2F4153D4BB` | ptr, i, i | i | misc |
| `0x6E4F3215992D8BC6` | h | i | misc |
| `0x6EB039853E3CE8B9` | ptr, i | - | misc |
| `0x6EE1E720B7892B16` | ptr, i | - | misc |
| `0x6F04859F3376A6E7` | h | - | misc |
| `0x6F91CCCA2BDFBA5F` | h | - | misc |
| `0x6FA1A1E83DD2C8BE` | ent | - | misc |
| `0x6FBAC3921B05138F` | h | - | misc |
| `0x6FE0A6811EB17395` | h | i | misc |
| `0x7054A6E64AD67658` | h | - | misc |
| `0x708516B9C4A33070` | ptr, i | - | misc |
| `0x70B3F63F7CD86634` | ent | i | misc |
| `0x712B37120B6C799B` | h | - | misc |
| `0x7191C011FD1040FD` | ptr, i, i | i | misc |
| `0x71F7D7BC499601A7` | ptr, i, i | i | misc |
| `0x71F899B60AD82152` | ptr, i, h | i | misc |
| `0x723168B594433AC4` | ent, i, i | i | misc |
| `0x738CECCD5D3E098C` | ptr, h | - | misc |
| `0x739CE144D3B98AE5` | h | i | misc |
| `0x74D8C81302912328` | ptr, i, h | i | misc |
| `0x750584A25925483D` | h | i | misc |
| `0x75549F1970AC6ACD` | ptr, i | - | misc |
| `0x75799611F6C92911` | ptr, ent | - | misc |
| `0x75E00FA63758A428` | ptr, i | i | misc |
| `0x760409C0C75079C0` | h | i | misc |
| `0x76964E85722C83E5` | ptr, h | - | misc |
| `0x76FB2BE168F4C794` | h, ?, i | - | misc |
| `0x77594609CC7DA58C` | ptr, i | i | misc |
| `0x77949F0967B23000` | h | - | misc |
| `0x77ED75D81388E968` | h | - | misc |
| `0x77F6F7E56E58787C` | h | i | misc |
| `0x78C1E91A6EC215A7` | h | i | misc |
| `0x79066333149CF13C` | ptr, i, i, i, i | i | misc |
| `0x792FBBF0DA35D0F9` | h | - | misc |
| `0x79A0E2D3F1CB9FAA` | ptr, i | - | misc |
| `0x7A3440DE25F038B4` | h | - | misc |
| `0x7A6B9C85D0AEC247` | ptr, i, i | i | misc |
| `0x7A7272897F7E8A4B` | ptr, i | - | misc |
| `0x7B0EB0FC814EBD45` | h | i | misc |
| `0x7B2271320C996713` | h | - | misc |
| `0x7B50C4B17652077A` | h, ?, h | ent | misc |
| `0x7BD20023EF9828A2` | ptr, i, i | - | misc |
| `0x7BF294AA422DDE1A` | ptr, i, i | i | misc |
| `0x7C18D4585F0BA630` | h | i | misc |
| `0x7C6958A17E7DE0FA` | ptr, ptr, i | - | misc |
| `0x7C8D371B53AD0347` | ptr, i, i, h | i | misc |
| `0x7CCAEC052B6D8675` | ptr, i | - | misc |
| `0x7DD4B79896E5E480` | ptr, h | - | misc |
| `0x7DFC3475D2052D4E` | ptr, i, i | - | misc |
| `0x7E91805A03AEDDFF` | h | - | misc |
| `0x7EC277E8679C958F` | h | - | misc |
| `0x7EE9354ECFC00A3E` | ptr, i | - | misc |
| `0x7F5ACEFFA35F1771` | h | i | misc |
| `0x7F60561B4C0BEB25` | ptr, ptr, i, i | - | misc |
| `0x7FDE211BF54D8DD8` | h | i | misc |
| `0x8028CA454FC6BBFA` | ptr, i, ?, i | i | misc |
| `0x8077C1877E7F2923` | ptr, i | - | misc |
| `0x808588301E24E772` | h | - | misc |
| `0x80DAB6C990766F75` | h | i | misc |
| `0x80FBAA671CCD5F19` | ptr, i, h | i | misc |
| `0x81117D3AD6C08F2B` | ptr, i | - | misc |
| `0x817B0652BB38D9C2` | h | - | misc |
| `0x81AEDAEBE1CCA948` | h | i | misc |
| `0x81BF65AC657CD72E` | h | i | misc |
| `0x81EB895A8F9063D0` | ptr, i | i | misc |
| `0x81FC72D73621E286` | ent, i | i | misc |
| `0x82858323ADB3CCB8` | h | - | misc |
| `0x82A28379F1D6C35F` | ptr, i | - | misc |
| `0x82C436D9CF2D9600` | ptr, i, i | i | misc |
| `0x8328220B8FBD3BF3` | h | i | misc |
| `0x83425A3D6CC38D18` | ptr, i | i | misc |
| `0x8355B9036B837360` | ptr, i, i | i | misc |
| `0x8358A8449AB90357` | h | i | misc |
| `0x83680C18D6BD6BBF` | h | i | misc |
| `0x838FC95D5910AAFA` | ptr, i | i | misc |
| `0x83B0DF0FFCBE9C28` | ptr, i | - | misc |
| `0x83CD1CF74C1DBDBA` | ptr, i | - | misc |
| `0x8456A4A63BF91AF7` | ptr, i | i | misc |
| `0x84760FFBBA83E5AF` | h | i | misc |
| `0x848A876352892F16` | h | - | misc |
| `0x84A07D673D6789C5` | ptr, i, i | - | misc |
| `0x84CF02E7B3799D9D` | h | i | misc |
| `0x85225889AB617288` | - | - | misc |
| `0x85681B14BD101642` | h | - | misc |
| `0x8575899695989DB0` | ptr, h | i | misc |
| `0x85AE99BD03132B2C` | ptr, i, i | - | misc |
| `0x85CF5CC01E0013D5` | h | i | misc |
| `0x85D46A373AFC11FC` | ptr, h | - | misc |
| `0x85D9F0FEF9001AA5` | h | i | misc |
| `0x85F32F00ECA27047` | h | i | misc |
| `0x8633229BB9084E2F` | h | i | misc |
| `0x8637ED34701B9A10` | h | - | misc |
| `0x86F40BC640AB7F07` | ptr, i | - | misc |
| `0x87417DE2610632F0` | ptr, i | - | misc |
| `0x87AEEACD9CD27646` | h | - | misc |
| `0x87B39BF60F47B847` | ptr, h | i | misc |
| `0x8831E3130CC3E2F3` | h | f | misc |
| `0x8858FA4DABAF01CF` | ptr, i, f, f | - | misc |
| `0x88DEDACFB3A4908C` | h, ?, ?, ?, ?, ?, vec, ?, ?, vec | - | misc |
| `0x899A7A8AEDA43CE7` | h | - | misc |
| `0x89E617DC04FBE9CF` | ptr, i | i | misc |
| `0x8A98AA610C184525` | ptr, h | - | misc |
| `0x8AA8F2901B2AADEC` | ptr, i | - | misc |
| `0x8B744E64C8395EDC` | h | - | misc |
| `0x8B8AE2175CD2651A` | h | i | misc |
| `0x8BAF5C1B28EA8D8D` | h | i | misc |
| `0x8BB3AB79D08FB71F` | ptr, i, i, i | - | misc |
| `0x8C39ACC2F779164D` | h | - | misc |
| `0x8C7E3B143C915291` | h | i | misc |
| `0x8CAFBB99DFF17B5F` | ptr, i, i | i | misc |
| `0x8D0258883745CB4F` | ptr, h | i | misc |
| `0x8D0C84EEE94B8C82` | h | i | misc |
| `0x8D49840EF45D8215` | h, ?, ?, f, i, i, i, i | - | misc |
| `0x8D855A807AA0B5BB` | ptr, i, h | i | misc |
| `0x8D8F3FA93F9BF140` | h | - | misc |
| `0x8DF6C5F2C685DE34` | h | i | misc |
| `0x8E7E5529D775CC9F` | h | i | misc |
| `0x8EB367D7044B2F79` | h | i | misc |
| `0x8F093A0F13461EC2` | h | f | misc |
| `0x8F3A432BAA08CFCE` | h | i | misc |
| `0x8F82310ED7195F38` | h | i | misc |
| `0x8FB1D17D678986D9` | ptr, i, ptr, i | i | misc |
| `0x8FC37BBA67E67836` | ptr, i | i | misc |
| `0x8FDF54E53E8E7186` | ptr, i | i | misc |
| `0x8FEF5D9811B475D3` | h | i | misc |
| `0x9021C1961FBF4B10` | h | i | misc |
| `0x90AF79FF69428A0E` | h | - | misc |
| `0x90B4E77CC07D8C75` | h | i | misc |
| `0x90D0F9EF97816486` | ptr, i | i | misc |
| `0x912443527F91A3A9` | ptr, i | - | misc |
| `0x9153EDBE7629FB58` | h | - | misc |
| `0x91C24DBF39E12254` | ptr, i, i | - | misc |
| `0x91C7DC428878E14F` | h | i | misc |
| `0x921B8B8F86AFFA74` | ptr, i | i | misc |
| `0x92401802BD470FED` | h | - | misc |
| `0x924D50736A78FDA3` | ptr, i | - | misc |
| `0x92C93F43E72CA7D7` | h | i | misc |
| `0x92CC222DF2B386FC` | ptr, i, h | i | misc |
| `0x931FB9A64F52A3C5` | h | - | misc |
| `0x9347F6ECD4C10884` | h, ?, f, ?, f, f, f | - | misc |
| `0x9385820775FF5704` | ptr, i | i | misc |
| `0x93A628ADC1909628` | ptr, i | i | misc |
| `0x94072A1041DC457F` | h | i | misc |
| `0x9490C558468C28BD` | h | - | misc |
| `0x94A74E5AE05FE832` | h | - | misc |
| `0x94EEF9AB986182A1` | h | f | misc |
| `0x9504A68AF6E55DAB` | h | i | misc |
| `0x95870E1A0ED5FA36` | h | i | misc |
| `0x95A9533DC8877A64` | ptr, i | - | misc |
| `0x9608BA7361EBD265` | h | i | misc |
| `0x96151F28F799DF19` | ptr, i | i | misc |
| `0x964673CA0A45364F` | h | i | misc |
| `0x969EC4B3DBF5952A` | ptr, ptr, i | - | misc |
| `0x96C64CAEA84EF45C` | h | - | misc |
| `0x96C6E47F52783B96` | ptr, i | - | misc |
| `0x96D7EF6B315A0371` | h | i | misc |
| `0x96EBBC979964A1E8` | h | - | misc |
| `0x970900E5BAE85721` | h | - | misc |
| `0x9716FF6D86EA6F24` | h | - | misc |
| `0x9742203B2FF3D67C` | ptr, i | - | misc |
| `0x97A994169AF43049` | h | i | misc |
| `0x985F76BAEAD4B959` | h | i | misc |
| `0x9887ABBBBA8F8913` | h | i | misc |
| `0x989C88F1B5DBE932` | ptr, i, ?, i | i | misc |
| `0x98CB030ADFD471EF` | h | - | misc |
| `0x98D4E85898651331` | ptr, i, i | - | misc |
| `0x98DF1D7AC33CD18C` | h, ?, ?, ?, ?, ?, i, i, i, ?, i | i | misc |
| `0x9914C97A3B571487` | h | i | misc |
| `0x992FCF3F04AF2EBD` | h | - | misc |
| `0x994D249873256FCA` | - | - | misc |
| `0x99933F39324E25B7` | ptr, ptr, i, ptr, i | - | misc |
| `0x9A32FF9998EAE7BC` | h, ?, ?, ?, ?, i | - | misc |
| `0x9A57564FCCB72942` | h | i | misc |
| `0x9AC9E12458B86049` | h, ?, i | - | misc |
| `0x9AFBCFD872BA77EC` | ptr, h | - | misc |
| `0x9B59BE8D75811EA2` | h | - | misc |
| `0x9B600506AF390D26` | h | - | misc |
| `0x9B712EB409038D31` | ptr, h | - | misc |
| `0x9BFDBBCCD9146AD2` | h | - | misc |
| `0x9C0B22273BD19545` | ptr, i | - | misc |
| `0x9CC36EC490BF8052` | h | - | misc |
| `0x9D082B7562BFD308` | ptr, h | - | misc |
| `0x9D88EF5E0845B08C` | h | - | misc |
| `0x9DBD999782D7B7F1` | - | - | misc |
| `0x9DBF793AA7A8D112` | h | - | misc |
| `0x9DE59DC1E06795F6` | h | i | misc |
| `0x9DF3B998E4196A44` | h | i | misc |
| `0x9E1672BF38BA217A` | ptr, i | - | misc |
| `0x9E7143820E68C2C3` | h | i | misc |
| `0x9E8EDC53B061C128` | h | i | misc |
| `0x9E97248D209BAC99` | h | i | misc |
| `0x9ED008F5E359FFF8` | ptr, i, i | i | misc |
| `0x9F09554B2B2A8CCD` | h | i | misc |
| `0x9F0DA767C013CCBF` | h | - | misc |
| `0x9F27CDC3B3F9CCBF` | ptr, i | i | misc |
| `0x9F423A432B425A7F` | h | i | misc |
| `0xA0384CDFEE91C91E` | h | - | misc |
| `0xA04DB08D465E063D` | h | i | misc |
| `0xA07CFB5742F38176` | ptr, i, i | - | misc |
| `0xA0A8E2F9BB2F0509` | h | i | misc |
| `0xA0F855F83DB2884B` | h, ?, f, ?, i, ?, h | i | misc |
| `0xA0FF88CCEB14A8C0` | h | - | misc |
| `0xA1522E40CA1C2973` | h | f | misc |
| `0xA199544B1C8095C8` | h | - | misc |
| `0xA1AFF1EBFAAD1345` | ptr, i | - | misc |
| `0xA1CFFEF1A3F42846` | ptr, i | - | misc |
| `0xA2198AE3A7ABEE4B` | h | - | misc |
| `0xA23F519231AA0FDD` | h | - | misc |
| `0xA2BA141A894AAF2E` | h | f | misc |
| `0xA2BD4F18E965537B` | h | i | misc |
| `0xA35DCD7409FEFE79` | h | - | misc |
| `0xA411D12C1B516328` | h | - | misc |
| `0xA41BBA6BCF0EC57E` | h | i | misc |
| `0xA465BA109B2A16B7` | ptr, i | i | misc |
| `0xA4C7A256FEF781ED` | h | i | misc |
| `0xA5016779EEC949E3` | h | - | misc |
| `0xA515C2FD7B30A88F` | h | - | misc |
| `0xA536E843692D1ABF` | ptr, i | i | misc |
| `0xA53751F6BC7AAB90` | h | - | misc |
| `0xA55825FFCF7E16EF` | h | i | misc |
| `0xA60E381EC1A27E66` | ptr, h | - | misc |
| `0xA62271C0366ECBA9` | h | i | misc |
| `0xA639BE0BAF3CDDB1` | h | - | misc |
| `0xA63AF79C781BB541` | ptr, i | i | misc |
| `0xA6519DD076800888` | h | - | misc |
| `0xA68511918A064CEA` | h | i | misc |
| `0xA6B3CD9B125884DC` | h | i | misc |
| `0xA752236B2DB6B400` | h | - | misc |
| `0xA7C8BB82E66EA20D` | h | - | misc |
| `0xA84D8DCE8C50DBB3` | ptr, i, h | i | misc |
| `0xA879DC766CAD02DF` | ptr, i | i | misc |
| `0xA88D9297C4D9358E` | ptr, i | - | misc |
| `0xA8D808BA0CA20D9C` | h, ?, f | - | misc |
| `0xA8DEA12430B4DBDA` | h | i | misc |
| `0xA8EB713BC9EADFD5` | ptr, i | - | misc |
| `0xA959FDDA343677C8` | h | i | misc |
| `0xA95AF82C238B2A71` | ptr, i | - | misc |
| `0xA998F96C4C70F6A3` | h | i | misc |
| `0xAAA541CDE20D92EE` | h | i | misc |
| `0xAAAAAAAAAAAAAAAB` | - | - | misc |
| `0xAB054F7E44472D20` | h | i | misc |
| `0xAB6E5C88EE520CAC` | ptr, i | i | misc |
| `0xABBC7BD3B2060572` | h | i | misc |
| `0xAC491CAF5FD9421C` | ptr, i | - | misc |
| `0xAC5A626F2003C20A` | h | - | misc |
| `0xAC6FA54338A21472` | h | f | misc |
| `0xAC78197D136FD94B` | h | - | misc |
| `0xAC82BA573EF4F584` | h | - | misc |
| `0xAD448C4FA59E71C8` | h | - | misc |
| `0xAD5DE3C4D6CD6A2C` | h | i | misc |
| `0xAD8AF72A3A7F5A90` | h | - | misc |
| `0xAD99F2BEBF0B1BA8` | h | i | misc |
| `0xAE2AA13AB3174218` | ptr, i | - | misc |
| `0xAE5F26A1F7F1B0E8` | h | - | misc |
| `0xAEC2F0891F05374F` | ptr, i, i | i | misc |
| `0xAEF2ADBC05DF3388` | ptr, i | i | misc |
| `0xAF10CDDE830690ED` | h | i | misc |
| `0xAF1936091C11044F` | h | - | misc |
| `0xAF373E716D510F6C` | ptr, ptr, i | - | misc |
| `0xAFC818779E5946F7` | ptr, i | - | misc |
| `0xAFE15833077E8610` | h | i | misc |
| `0xAFEF6B9511D9DE3A` | h | - | misc |
| `0xAFEFEECB03608D2A` | ptr, i | - | misc |
| `0xB0376315DFDECD2D` | ptr, i | i | misc |
| `0xB0584804833510A0` | ptr, i, i | i | misc |
| `0xB1753F84B3925BEB` | ent, i | i | misc |
| `0xB1C45259EB284998` | h | i | misc |
| `0xB1F9F3E4F917063E` | h | - | misc |
| `0xB20705DDFA4B039A` | h | - | misc |
| `0xB26F723EC6E0F618` | h | i | misc |
| `0xB2880CF59A968B44` | h | - | misc |
| `0xB2BE85D00ECEEAB4` | ptr, i | - | misc |
| `0xB2D3D1F420EDAE03` | h | i | misc |
| `0xB2F58CB4F6B65D3B` | h | - | misc |
| `0xB330F335BBABBCF7` | h | i | misc |
| `0xB33E8AB4585E4033` | ptr, i, i | i | misc |
| `0xB3482A05B38622A2` | h | - | misc |
| `0xB349B42239365CDF` | h | - | misc |
| `0xB3A33482906E998C` | h | - | misc |
| `0xB42B7EB3D84B4BCD` | ptr, i | - | misc |
| `0xB444D69D74E254E2` | h | i | misc |
| `0xB48A4EDED52CC46D` | h | i | misc |
| `0xB4AE3238384F9D22` | ptr, i | - | misc |
| `0xB4FC8C80A0C07ECD` | h | i | misc |
| `0xB508B6766FBBCC27` | ent | - | misc |
| `0xB55A9FF9567B7181` | h | i | misc |
| `0xB64F9880642AC1D1` | ptr, ptr, i | i | misc |
| `0xB6FE1171701C7161` | h | - | misc |
| `0xB735284B7A23BA3C` | ptr, i | i | misc |
| `0xB776F68AB1521E6B` | ptr, i, ptr, i | i | misc |
| `0xB7C49838D170D6A7` | h | - | misc |
| `0xB7F7404E9EBEE732` | h | i | misc |
| `0xB82973D8CEC7B558` | h | i | misc |
| `0xB8D9D4CC1D4995AA` | ptr, i, i | - | misc |
| `0xB8EC41AD9BE24AB8` | ptr, i, i | - | misc |
| `0xB95D6C052D41C9D1` | h | - | misc |
| `0xB996FBF1B9CC5802` | h | i | misc |
| `0xB99BA0E3611EFFBB` | h | - | misc |
| `0xB9CEA79AAB8FE916` | ptr, ptr, h | i | misc |
| `0xBA025254EF860BBA` | ptr, i, i | - | misc |
| `0xBA22CF0CD6185A91` | ptr, i | - | misc |
| `0xBA435D08165B8026` | ptr, i, h | i | misc |
| `0xBA589ECC2CCB87A6` | h | - | misc |
| `0xBA6669384FF81113` | h | - | misc |
| `0xBAE671650F1973DD` | h | - | misc |
| `0xBAE974AEF471004C` | h, ?, ?, ?, ?, ?, ptr, i | i | misc |
| `0xBAEC6F3F2E276FB6` | ptr, h | - | misc |
| `0xBB2B5BD41887D70D` | h | i | misc |
| `0xBB4A9EAB2204A5D7` | h | - | misc |
| `0xBB645630B481D399` | ptr, i | - | misc |
| `0xBB71524C3F619DEF` | h | i | misc |
| `0xBB8624235B4B2E37` | ptr, i, h | i | misc |
| `0xBC20BCC96319F611` | ptr, i, ptr, i | i | misc |
| `0xBC2126ECAD47C890` | ptr, b | - | misc |
| `0xBCB8D01730405DC9` | ptr, ent | - | misc |
| `0xBCC17A4FCD6A1581` | ptr, i, i | - | misc |
| `0xBD9503EBA72EEA97` | h | vec | misc |
| `0xBE0CD35CB9D2103D` | ptr, ptr, i | - | misc |
| `0xBEBA30120A24985E` | h | i | misc |
| `0xBECF73D91A46571D` | ptr, i, i | i | misc |
| `0xBF35B4D438C3A2A1` | ptr, i | - | misc |
| `0xBF720201793E14A2` | h | - | misc |
| `0xBF7F799A6B0EEE29` | h | - | misc |
| `0xBFA8DF38322848BE` | h | - | misc |
| `0xBFA8E3D1FB55A635` | ptr, i | i | misc |
| `0xBFAB5EA7388E1A98` | h | i | misc |
| `0xBFF72BC0132D011F` | ptr, ptr, h | - | misc |
| `0xC00942940C1601B1` | ptr, i | i | misc |
| `0xC0A47B91D6754971` | h | - | misc |
| `0xC0AA44A215CB8933` | ptr, h | - | misc |
| `0xC15ACC90F5FD6D94` | h | i | misc |
| `0xC181F49F6446A4A6` | h | - | misc |
| `0xC18C8131B14C7EA1` | ptr, i | - | misc |
| `0xC192853F65E4A3DC` | h, ?, vec | - | misc |
| `0xC1C129DDC33173A2` | h | i | misc |
| `0xC1D326E309B1F532` | ptr, ptr, i | i | misc |
| `0xC20997AF2658F6AD` | ptr, i, h | - | misc |
| `0xC2195EB4C8D8B319` | h | - | misc |
| `0xC23D59A3EE379366` | h | - | misc |
| `0xC242E7CD0E84F211` | h | - | misc |
| `0xC271766EB1B0A56E` | h | i | misc |
| `0xC29F49177ABF643A` | ptr, i | - | misc |
| `0xC2C63EA7453EAD41` | h | - | misc |
| `0xC3485200EFB3AAFE` | h | - | misc |
| `0xC362C39E29C959CE` | h, ?, f, vec, ?, ptr, i | i | misc |
| `0xC3939178C5E11AA9` | h | - | misc |
| `0xC3DA0D0CF636657D` | h | - | misc |
| `0xC40C9383829F8F61` | ptr, i | - | misc |
| `0xC42F5B30F87E8D0F` | ptr, i, i, i, i | - | misc |
| `0xC4388B49EE7538BA` | h | - | misc |
| `0xC46319F18F5AA1F3` | h | - | misc |
| `0xC49EC99CF953A24B` | h | - | misc |
| `0xC4D52EF90A2440C4` | ptr, i | i | misc |
| `0xC5445812B8BAA3E4` | ptr, i | - | misc |
| `0xC558FB942845F764` | h | i | misc |
| `0xC632EEABCBB403C9` | h | i | misc |
| `0xC6396759E4A85D45` | ptr, i | i | misc |
| `0xC64DAA4BCC4151FA` | h | i | misc |
| `0xC65CB2F2359E5F03` | ptr, i | i | misc |
| `0xC663AE0D5D968A80` | ptr, i | - | misc |
| `0xC6C58556C9D87144` | h | - | misc |
| `0xC6DE7361B22171E9` | h | - | misc |
| `0xC6F3CEE762B06AB9` | h | i | misc |
| `0xC7A809F88942CC76` | ptr, i, i | i | misc |
| `0xC7ABD23857DB9E83` | h | i | misc |
| `0xC7B5F53167C01BB2` | ptr, i, i | i | misc |
| `0xC7E1919B2766AE15` | ent | - | misc |
| `0xC805F4D4FABB1B87` | h, ?, f, i, i, i | i | misc |
| `0xC82C0A5EEAC6E363` | h | - | misc |
| `0xC8A7A7186CBCDE09` | h | - | misc |
| `0xC8E7BC3D89BC19D4` | h | - | misc |
| `0xC8F712EF944356CC` | h | i | misc |
| `0xC907A21587638C98` | h | - | misc |
| `0xC97EB5637561E5B9` | h | - | misc |
| `0xC9A1158E603136A2` | h | - | misc |
| `0xC9C018F36DC45F85` | h, ?, ?, i | - | misc |
| `0xC9DF3FBD9F04C379` | ptr, ptr, i | - | misc |
| `0xCA229D42023CE3E4` | ptr, ptr, i | i | misc |
| `0xCA2799013784FA60` | h | i | misc |
| `0xCA35EE86ED344EC8` | ptr, i | - | misc |
| `0xCACA84DF879BF2D4` | h | f | misc |
| `0xCAD100DE1C1D6C98` | h | - | misc |
| `0xCAD84A37FF790367` | h | - | misc |
| `0xCAE602E79CABC8C5` | h, ?, i | i | misc |
| `0xCAF5A18E7A234107` | h | i | misc |
| `0xCB82C893E35BE5B0` | h | i | misc |
| `0xCB8BC0376085ADD5` | h, ?, ptr, h, ?, h | i | misc |
| `0xCB97AF87361838B0` | h | - | misc |
| `0xCBF2E7041A83E514` | h | - | misc |
| `0xCC2F12410497F564` | h | - | misc |
| `0xCD5634ADD7BE2625` | ptr, i | i | misc |
| `0xCD925ECB4523357F` | h | i | misc |
| `0xCE14282DFE4FBBCE` | ptr, i | - | misc |
| `0xCE7040474F13BC24` | h | i | misc |
| `0xCE775B6F898FBB90` | ptr, h | - | misc |
| `0xCE80C3D0540CAD29` | ptr, i | i | misc |
| `0xCEB79E5C9BB2370A` | h | i | misc |
| `0xCED1E23992A1AA21` | h | i | misc |
| `0xCEEF9DE3BABB7872` | h, ?, ?, i, i, i, i, h | i | misc |
| `0xCF39A624A3C86232` | h | i | misc |
| `0xCF5DB566FA7A2231` | h | i | misc |
| `0xCF65B110D1B61FD3` | h | - | misc |
| `0xCF7B019CE3A92DC9` | ptr, h | i | misc |
| `0xCFAA3941C99C273E` | h | i | misc |
| `0xD061D7EC020433E7` | h | - | misc |
| `0xD095E8D9E0EB8FBE` | h | i | misc |
| `0xD0C86B82471DEC2F` | h, ?, i, i, ?, ?, i | - | misc |
| `0xD0D6F56EB6EA0DB8` | ptr, i | - | misc |
| `0xD14839772D837F40` | h | i | misc |
| `0xD166358DFD9E1589` | h | i | misc |
| `0xD23AE8BF4D6DF467` | h | i | misc |
| `0xD247C0815238CA93` | ptr, b, i | - | misc |
| `0xD27A19DCD53DA5DB` | h | i | misc |
| `0xD2C1EBD7A96107A6` | h | i | misc |
| `0xD33450A27D183474` | h | i | misc |
| `0xD3A9B7AF2AB611C6` | h | - | misc |
| `0xD4A05A2A942363DA` | ptr, i, i, h | i | misc |
| `0xD4CB61185D342A33` | ptr, i | i | misc |
| `0xD4D69ABE605E6C2A` | ptr, i | i | misc |
| `0xD4F9C2B334B25C21` | ptr, i | - | misc |
| `0xD55730B001DAFE90` | h | i | misc |
| `0xD55CEF67E43D72EB` | h, ?, f, i, i | i | misc |
| `0xD5CD19991353BE92` | h | - | misc |
| `0xD60E129B40A3CD50` | h | i | misc |
| `0xD63B41849A1396D8` | h | i | misc |
| `0xD68498E65D4DEE16` | h | - | misc |
| `0xD708C40729D70744` | ptr, i, i | - | misc |
| `0xD80E589A54AFD484` | h | - | misc |
| `0xD83ECC83805F6A82` | ptr, i | i | misc |
| `0xD86239668556F644` | ptr, i | i | misc |
| `0xD87F2B4C6BC8E907` | h | - | misc |
| `0xD888AA4834E08439` | h | - | misc |
| `0xD8B78D35D4740BA6` | ptr, i, i | - | misc |
| `0xD8D86CF6ABAE9BD1` | ptr, i | - | misc |
| `0xD8EC7AB144E0E2FC` | ptr, i, h | i | misc |
| `0xD91F18C8268DCF73` | h | i | misc |
| `0xDA0E3E5D29E9B856` | h | i | misc |
| `0xDA0EE192961DB6EA` | ptr, i | - | misc |
| `0xDA932CAEE92F54FB` | ptr, h | - | misc |
| `0xDB107A3FA834D989` | h, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, i, ?, i | i | misc |
| `0xDB9375109C264048` | h | i | misc |
| `0xDBAEABF8D0727603` | h | - | misc |
| `0xDBBC3614D6BAB0FA` | h | - | misc |
| `0xDBC5FD94E329B1B7` | h | f | misc |
| `0xDBE365C142E3A6C4` | ptr, h | i | misc |
| `0xDBF781FADEF18E60` | h | f | misc |
| `0xDC8F68C62E75DBC2` | h | - | misc |
| `0xDD43AF1BE485C025` | ptr, h | i | misc |
| `0xDDB2E05D1FB0A9F4` | h | i | misc |
| `0xDDB8A43E03C55389` | h | - | misc |
| `0xDDDB538E4C474272` | h | i | misc |
| `0xDDEAD1843B42BA2C` | ptr, i | - | misc |
| `0xDDEDEFC91E014B73` | h, ?, f, h | - | misc |
| `0xDE4A3C656620D1D1` | h | i | misc |
| `0xDE519674CF96B70D` | h, ?, ?, ?, ?, ?, ptr, i | i | misc |
| `0xDEDAFF13C9A5FF1F` | ptr, h | i | misc |
| `0xDF17B6D96DBA3049` | ptr, b, i, i, f | - | misc |
| `0xDF219CE5868C4DD8` | ptr, i | i | misc |
| `0xDF426314DCD4B02A` | h | i | misc |
| `0xDF64CD687F057374` | h | i | misc |
| `0xDF7A164CC7262AF0` | h | - | misc |
| `0xDFE36C8616E5495D` | ptr, i, h | i | misc |
| `0xE039897F40DCC014` | ptr, i, h | i | misc |
| `0xE03A741D5FC683BB` | h | i | misc |
| `0xE05824820DC40D83` | h | i | misc |
| `0xE0746C9CC3C338A1` | ptr, i | i | misc |
| `0xE0A3C79332FCC599` | ptr, i | i | misc |
| `0xE0FCB7D6D18D9593` | ptr, i, i, f, f, i | i | misc |
| `0xE147135ADF6A01CF` | ptr, i | i | misc |
| `0xE1799D7D31B0497C` | h | i | misc |
| `0xE17F9516415B48A3` | ptr, i | vec | misc |
| `0xE1B0BCC79A07F917` | ptr, i, ?, i | i | misc |
| `0xE220C2324E227F3C` | ptr, h | - | misc |
| `0xE24247AF5B247C26` | ptr, i | i | misc |
| `0xE2A6E72E9658F6D8` | h | - | misc |
| `0xE309B60C1D5C5EFE` | ptr, i, i | i | misc |
| `0xE333698E8BDBB680` | h | - | misc |
| `0xE34666972583A6E1` | ptr, i, i | - | misc |
| `0xE383B9CDB834430B` | h | - | misc |
| `0xE387A5FDBE0D5C96` | ptr, i | - | misc |
| `0xE39FA1BCB7FD8F66` | h, ?, h | i | misc |
| `0xE3E90628DBA65261` | h | i | misc |
| `0xE3FF9B99DC3C21A1` | h | i | misc |
| `0xE41ABC868C0EEA17` | h | - | misc |
| `0xE42A08FE3A4C3E6A` | h | - | misc |
| `0xE519187503FADA24` | ptr, i, i, h | i | misc |
| `0xE52EA7D1124F58AF` | ptr, i, i | - | misc |
| `0xE56563B97106A934` | ptr, h | i | misc |
| `0xE5DA754A18F1D809` | h, ?, ?, i | - | misc |
| `0xE5E82BF5CFC982B5` | ptr, i, i | i | misc |
| `0xE5F42E6CF2823D3F` | ptr, i, f | - | misc |
| `0xE6730FDAA0BDEE03` | h | - | misc |
| `0xE682DACD61620579` | h | - | misc |
| `0xE7175C2A1C48FDFE` | h | i | misc |
| `0xE77C20FCE7C8AA9F` | h | i | misc |
| `0xE8BB5A4A12A329E1` | h | - | misc |
| `0xE903678CC2989C3D` | h | - | misc |
| `0xE90EF8B5663D5759` | h | - | misc |
| `0xE93AD17DEBD1246F` | h | i | misc |
| `0xE96C16314B175F9B` | ptr, i, i | i | misc |
| `0xE981890A1D04A3A6` | h | - | misc |
| `0xE9A47BB4FEA07BFB` | h | - | misc |
| `0xE9E2F6F6EAE70607` | ptr, i | i | misc |
| `0xEA14A239DDF47B1B` | ptr, i | - | misc |
| `0xEA6B439C08E995B1` | h | - | misc |
| `0xEA6D2F94BF0EA4A4` | h | i | misc |
| `0xEAF7737205D063EB` | h | i | misc |
| `0xEB259A73699446F5` | ptr, i, i, i, i, i, ?, i | - | misc |
| `0xEB6E2CA502645108` | h | - | misc |
| `0xEBAF6C9480F85AE3` | ptr, i, i | - | misc |
| `0xEBBF995F42C62BAA` | h | - | misc |
| `0xEC0416C84F509BFF` | h | - | misc |
| `0xEC53DB2D723600CC` | h | i | misc |
| `0xEC879BE0CF4540DF` | ptr, i, i | - | misc |
| `0xECCBF9DEA3198DF7` | ptr, ptr, ptr, vec, vec, f, i, i, i, ?, i | i | misc |
| `0xECEBA71714785DB6` | h | i | misc |
| `0xECFE09382F8125E7` | h | i | misc |
| `0xED2B2554E328B4B2` | h | i | misc |
| `0xED7D18ACFB48139F` | h | - | misc |
| `0xED88418E78E0E0C3` | - | - | misc |
| `0xED8DCFCD7DCDCE0C` | ptr, i | - | misc |
| `0xEDA1A08A5A88D791` | ptr, i, i | i | misc |
| `0xEDE645B8F66C2A6D` | ptr, i | - | misc |
| `0xEDEF53DAB6ED3CC8` | h | - | misc |
| `0xEE789FBD9C38EDF3` | ptr, i, ?, i | i | misc |
| `0xEEDDBDF1A91D70A6` | ptr, i, h | i | misc |
| `0xEF7CC25AAD09B971` | ptr, i | i | misc |
| `0xF0906FD6CFF109C4` | h | - | misc |
| `0xF0F51573FDBB2B13` | ptr, i | i | misc |
| `0xF137BF05682CC249` | ptr, i | i | misc |
| `0xF14DCB878CEA7BD8` | ptr, i | i | misc |
| `0xF2B48E17ABB06A33` | h | - | misc |
| `0xF2EDD71C5A9AE9B1` | h | i | misc |
| `0xF328ABEBE20D5E19` | ptr, h | i | misc |
| `0xF35BC47A65EE8036` | ptr, ptr, i | - | misc |
| `0xF3D1E646C85D1103` | h | i | misc |
| `0xF3DDB629AF1F6698` | ptr, i | - | misc |
| `0xF43F1E4BF0A2108C` | ptr, i, f | - | misc |
| `0xF4BD6D25E52E1D3E` | h | i | misc |
| `0xF4E59044312A85F6` | h | - | misc |
| `0xF4F166391FF105CB` | h | i | misc |
| `0xF526872B6EA7D86B` | h | i | misc |
| `0xF57E4F527589A7B8` | ptr, ptr, h | i | misc |
| `0xF57F32D06A5B1F7F` | h | i | misc |
| `0xF591D61635435CB3` | ptr, i | i | misc |
| `0xF5B05E48C919637E` | h | i | misc |
| `0xF65641B2394B19A1` | ptr, i | - | misc |
| `0xF6C8012824E056C7` | ptr, h | i | misc |
| `0xF7049FB4CE6EA969` | ptr, i | - | misc |
| `0xF710FD0F34B47934` | h, ?, f, f, f | - | misc |
| `0xF775795FF626DC2A` | ptr, h | i | misc |
| `0xF79AD226796B2023` | h | i | misc |
| `0xF851225DB2846A9D` | h | - | misc |
| `0xF87ECCFCBCE9C5B7` | h | - | misc |
| `0xF8878CED629208B4` | h | i | misc |
| `0xF93FE5615A3D1926` | h | - | misc |
| `0xF94AB967EDC72EF0` | ptr, i | - | misc |
| `0xF964E54E33F24502` | ptr, i | - | misc |
| `0xF9E01EE54ADFE622` | h | - | misc |
| `0xF9E86A6458EF1A4B` | h | - | misc |
| `0xFA02F38E107861D7` | ptr, i | i | misc |
| `0xFA642BD906057434` | h | - | misc |
| `0xFB1B5082EDF64AA7` | h | i | misc |
| `0xFB33AC25CE400982` | h, ?, i | i | misc |
| `0xFB43FED3F2BB8213` | h | - | misc |
| `0xFBB64A2F78B3A94C` | h | i | misc |
| `0xFC0CDB7461436D3E` | h | - | misc |
| `0xFCFD91BD6D03E398` | h, ?, h | i | misc |
| `0xFD5D0406E0A81C8A` | h | - | misc |
| `0xFD65655FBAC675BE` | h | - | misc |
| `0xFD77B05549D19534` | h | i | misc |
| `0xFE12A1B36E5B0A71` | ptr, i | - | misc |
| `0xFF0AA891B3A969D9` | h | i | misc |
| `0xFF8B3ED722711A96` | ptr, i | - | misc |
| `0xFF8FFA4D56ABFA09` | h | - | misc |
| `0xFFF1E79D2F051FFC` | h | - | misc |
| `0x0550D1281090D5CA` | h | i | network |
| `0x0621945AFE1CE937` | h | i | network |
| `0x077EC09603F21411` | ptr, i | - | network |
| `0x07ADF76021B07857` | h | - | network |
| `0x07B8F9CD43E93C89` | h | - | network |
| `0x08C4045CB9167622` | ptr, i, i | - | network |
| `0x0A0B3C3BB7F62F27` | h | - | network |
| `0x0DFE70EE03F21411` | h | - | network |
| `0x0DFE90FD03F21411` | h, ?, ptr, f, vec, h | - | network |
| `0x0F8F552D681885A3` | h | - | network |
| `0x0FEB1DD85C7F7C88` | h | - | network |
| `0x0FFFC09603F21411` | h | - | network |
| `0x11C13DD5C42EF056` | ptr, h | - | network |
| `0x14EE85DCABFB012E` | h | - | network |
| `0x17B3E5EBDB922FB6` | h, ?, ?, ?, ?, i, ptr, i, ?, i, ?, ?, i | - | network |
| `0x17C0A88F751A05B8` | h | - | network |
| `0x17CA47EA4F65C03E` | ptr, i, i, i, ptr, h | - | network |
| `0x1F7F71FFDCAB856A` | h | i | network |
| `0x21A883569B05C95E` | h | - | network |
| `0x22A0B8AD97FCFB23` | h | - | network |
| `0x2393355D4F340732` | h | - | network |
| `0x2500C6A2BC6DF401` | h | i | network |
| `0x2538D1A96F333EA8` | h | i | network |
| `0x2976017DD7C00020` | h, ?, i | - | network |
| `0x2BD60A8B614B9930` | h | - | network |
| `0x2C6E0E183E98C78F` | h | - | network |
| `0x2FF1727E1E30FCCF` | h | - | network |
| `0x316D9E331851B805` | ptr, i | - | network |
| `0x320756966C76D04C` | ptr, h | - | network |
| `0x329EE9EE5730DA8C` | ptr, h | - | network |
| `0x3588A5F8928F688C` | h | - | network |
| `0x373CB2F4F4390173` | h | - | network |
| `0x3762FC4AB11922A4` | h | - | network |
| `0x38BD81969E74099C` | h | i | network |
| `0x3A3FE635D3778266` | h | - | network |
| `0x3D12B03B73A11760` | h | - | network |
| `0x3E9C0A165D5D2381` | h | - | network |
| `0x42233A4468AF2D55` | h | - | network |
| `0x42E150EA5A2EFDD7` | h | - | network |
| `0x471E04DBEAF88D46` | ptr, h | - | network |
| `0x47BEEDF1889C9B01` | h | - | network |
| `0x48F7582B86E94FA9` | ptr, h | - | network |
| `0x496DE455D1CA1F5A` | h | - | network |
| `0x4A08B8D89855593D` | h | - | network |
| `0x4A35BECC7F043BEC` | h | - | network |
| `0x4B199C58F61C802A` | h | - | network |
| `0x4CEC6D72819958AA` | h | - | network |
| `0x507C851CDE6B95C6` | h | - | network |
| `0x5448A7292CE1DA13` | h | i | network |
| `0x55339FB1850FFF68` | ptr, i, i, i, ptr, h | - | network |
| `0x5759F88045FD963B` | h | - | network |
| `0x59C0A44CFA888289` | h | - | network |
| `0x5A802FD298FC7A2C` | ptr, i, i, i | - | network |
| `0x5AF1636DA00F3260` | h | i | network |
| `0x5CA901F4BD03036E` | h | - | network |
| `0x5CDF5DE5F3CFF660` | h | - | network |
| `0x5D7C108BC74F3DF9` | h | - | network |
| `0x606094A750936A9A` | h | i | network |
| `0x60C8B2411C930723` | h, ?, ?, ptr, i | - | network |
| `0x629D2BBBEED19861` | ptr, i | - | network |
| `0x635B9DBEC306DF1D` | h | - | network |
| `0x63DCA37ACEEB4F2E` | h | - | network |
| `0x63FDF019F2DF4564` | h | - | network |
| `0x65093F2D88251388` | h | i | network |
| `0x652BC3636B839F7A` | ptr, i, i | - | network |
| `0x6798EC4CB000A1CB` | ptr, h | - | network |
| `0x7147EE9826BD19E9` | ptr, i, i | i | network |
| `0x73E57080F44AEB90` | ptr, h | - | network |
| `0x74EC2C525D399F5C` | h | - | network |
| `0x75302E20B47E958F` | ptr, i, vec | - | network |
| `0x76399274BA3EB397` | ptr, i, i | - | network |
| `0x7880016D630AF556` | ent, i | - | network |
| `0x7BF16C28C4E2235D` | h | i | network |
| `0x807374B2B1D90EDE` | h | - | network |
| `0x80F03F9F84F9BF26` | ptr, i | - | network |
| `0x81713D36EB4F689D` | h | - | network |
| `0x81C0D8996594720F` | h | - | network |
| `0x823DB679CC044A99` | h | - | network |
| `0x839E2CE34F6E837D` | h | - | network |
| `0x8459F1A210ACB326` | ptr, h | i | network |
| `0x857775369522F3A0` | h | - | network |
| `0x85DB40816CF87C8E` | h | - | network |
| `0x85F3D981AA4FEC6E` | h | - | network |
| `0x878D83ABCF43CA9F` | h | - | network |
| `0x88FE6F8BBBDA6E46` | h | - | network |
| `0x8AD855D3DD3A1589` | h | - | network |
| `0x8B6E7A69382F1CE0` | ptr, i | - | network |
| `0x8BC6A2173E689D38` | ptr, i | - | network |
| `0x8BEF648E427E71EE` | ptr, i, i | - | network |
| `0x8D57FCA15522B1C4` | ptr, i, ptr, i | i | network |
| `0x908357481A817D45` | h | i | network |
| `0x926CFE74D7BCB3C4` | ptr, i, i, i, ptr, h | - | network |
| `0x92F2DD116F2B61B8` | h | - | network |
| `0x9477CE7F7543E254` | h | - | network |
| `0x94A25E5BB1EDF88E` | ptr, h | - | network |
| `0x97EEEEFD6783B02A` | h | i | network |
| `0x9904591EFCC89B2E` | h | - | network |
| `0x99E3B31A96BBCDB7` | h, ?, ptr, i | - | network |
| `0x9C03F8DA7678F4D7` | h | - | network |
| `0x9D63480FCE794239` | ptr, i | - | network |
| `0xA0F0F71565FF603E` | h | - | network |
| `0xA13EF22DF0391F39` | h | - | network |
| `0xA3F41E9C9B19696D` | h | - | network |
| `0xA690DB2A8556E584` | h | i | network |
| `0xA6F162820AC173A1` | ptr, h | - | network |
| `0xA863083947C9A379` | h | - | network |
| `0xA87140F904F2F433` | ptr, i, i | - | network |
| `0xA99153DE76E59E09` | h | - | network |
| `0xAB3E6B51C60B5BE5` | h | - | network |
| `0xAC9301077972357B` | h | - | network |
| `0xACE77ABDA781F87A` | h | - | network |
| `0xAD391AC84969651A` | h | i | network |
| `0xAD4B41008393E020` | h | - | network |
| `0xAFF208DDC8B4C431` | h | - | network |
| `0xB34477990F300C57` | h | - | network |
| `0xB5B47C81DEFFDD2D` | ptr, i | - | network |
| `0xB780F85471953647` | h | - | network |
| `0xB819FB65FCC30E80` | h | - | network |
| `0xB89BC0616F45DACC` | h | i | network |
| `0xB9045DB19E7155F4` | ptr, ptr, i, i | - | network |
| `0xB925DED879B99E58` | h | - | network |
| `0xBA779A3EF147D6B7` | ptr, i, h | - | network |
| `0xBB8C275AF34A2E1E` | h | - | network |
| `0xBC671A895B9B396C` | h | - | network |
| `0xBD5AB7AE2F0DABE6` | ptr, ptr, i | i | network |
| `0xBDA2D65CB47B15BE` | h | - | network |
| `0xBE8B351153531D78` | h | - | network |
| `0xC05AC6E32BFBAC7F` | h | i | network |
| `0xC153EA3E71DE8BD8` | h | - | network |
| `0xC3856A76111FE6C8` | ptr, i, f | i | network |
| `0xC654E46B745EB5EB` | ptr, i, i | - | network |
| `0xC6FD3C19A4EC27C8` | h | - | network |
| `0xCBEFB608075B7A5B` | h | i | network |
| `0xCC7D7FF6B1E2AA87` | ptr, i | i | network |
| `0xCFD6BFD1A35A78BB` | h | - | network |
| `0xD06D42772CD2D365` | h | - | network |
| `0xD1ACB47F05307118` | h | i | network |
| `0xD317566F3DD50699` | ptr, i, i | - | network |
| `0xD37D3779046E96A2` | h | i | network |
| `0xD3F95347D3DD9734` | h | i | network |
| `0xD4675837367FB7A5` | ptr, i, i, i, ptr, h | - | network |
| `0xD4B70328274D099E` | h | - | network |
| `0xD508CB8181F36F94` | h | - | network |
| `0xD6AF14D882D375C4` | ptr, i | - | network |
| `0xD89EAB9077B010AB` | h | i | network |
| `0xDF8AF69AD9259531` | ptr, i | - | network |
| `0xE0C9334B1869D755` | h | - | network |
| `0xE16D7CEF323886E4` | ptr, i, i, i, ptr, h | - | network |
| `0xE20766938C210BCF` | ptr, i, i | - | network |
| `0xE315A1D13DBC3C79` | h | - | network |
| `0xE7D98FE45D1F8AA9` | h | - | network |
| `0xE8F92156D811AA3F` | h | - | network |
| `0xEA985A67AAF84F7A` | h | - | network |
| `0xEB1A870A7237E037` | h | - | network |
| `0xEF80ED90D5803629` | h | - | network |
| `0xF307B174AC56920D` | h | - | network |
| `0xF485F847455766CC` | h | - | network |
| `0xF5680C120E9A5A0A` | h | i | network |
| `0xF79734D90E203BC7` | h | i | network |
| `0xF9C7B0603C5413B9` | h | - | network |
| `0xFA1DBFBD03C82A74` | h, ?, i | i | network |
| `0xFACDF60F3AFA851B` | h | - | network |
| `0xFC1AC7DA6AC6BC36` | h | i | network |
| `0xFC60D4FAC8B8742B` | h | - | network |
| `0xFFA7F63EF8C094CD` | h | - | network |
| `0x3F87DCBC45A6BB22` | h | i | object |
| `0x62CFE87AB90C8339` | h | - | object |
| `0x6E28700287481862` | h | - | object |
| `0x8790E747CED66069` | h | - | object |
| `0x97EAFF1094810C75` | h | - | object |
| `0x01668BE528FB3042` | h | - | ped |
| `0x04B1499DB603A82E` | h | i | ped |
| `0x06270AD55E098FD2` | h | - | ped |
| `0x06CF752F2E7B4B9C` | ptr, ent | - | ped |
| `0x082EBA7007218EAB` | ptr, ent | vec | ped |
| `0x09A6B5209290F4AF` | h | vec | ped |
| `0x0A7E1E76CA3769B7` | h | - | ped |
| `0x0AAD7B58C8BA092A` | h | - | ped |
| `0x0ACC0AA2A49B0ABF` | ptr, i | i | ped |
| `0x0B8F0D65765931F0` | h | - | ped |
| `0x0D225FE03F489D7F` | h, ?, h | i | ped |
| `0x0E21C2761D0FB0EB` | ptr, i | - | ped |
| `0x0F64267B5E4B98B2` | h | - | ped |
| `0x0FE70805F79483CA` | h | - | ped |
| `0x10793BF8FF8B4B75` | h | - | ped |
| `0x11246020E3745561` | ptr, ptr, i | i | ped |
| `0x11DFF31D77ECA3F6` | h | - | ped |
| `0x13EF4B1E67AE2185` | h, ?, f, i, i, i | - | ped |
| `0x15D53BB6A6385290` | ptr, ent | - | ped |
| `0x16BDCCE79127C2CE` | ptr, ptr, h | - | ped |
| `0x16DF3E8BC4D96160` | h | i | ped |
| `0x191BF9A5317725A0` | ptr, i | i | ped |
| `0x1A5345CF00FBC741` | h | - | ped |
| `0x1B4FFB599E891ED5` | ptr, i, h | - | ped |
| `0x1BA1123A4512B84D` | h | - | ped |
| `0x1BA2B3436D1E15B6` | h | - | ped |
| `0x1BEBB141206D576B` | h | - | ped |
| `0x1C1C58030AAA1665` | h | - | ped |
| `0x1EACA8EBBB21066A` | ptr, i | i | ped |
| `0x21705E64B07E152E` | ptr, ent | - | ped |
| `0x217B4D9EE3A7E6BB` | h | i | ped |
| `0x22AC0B6AFDE085CC` | h | i | ped |
| `0x22C463A247D0F0B6` | h | - | ped |
| `0x24043B60EEECCDDF` | h | i | ped |
| `0x249E9AA3C3874C8E` | h, ?, i | i | ped |
| `0x24B7F84B4D189D25` | ptr, h | - | ped |
| `0x24BA3073F323F757` | h | i | ped |
| `0x279EBA5C6B88DD2F` | h | - | ped |
| `0x2871A7B6560A108E` | h, ?, ?, f, i, i, i, ptr, i, ptr, ptr, i | i | ped |
| `0x289C5B70BC28D030` | h | - | ped |
| `0x28C06A9D385C0DAE` | h | i | ped |
| `0x28DE783E70651B27` | h | - | ped |
| `0x28E82D6395957260` | ptr, i | i | ped |
| `0x28F4896160DE2579` | ptr, ent | - | ped |
| `0x29BCE81127E769D6` | ptr, ent | - | ped |
| `0x2A61DAEA1893CA35` | ptr, i | i | ped |
| `0x2C6092785D4E7007` | ptr, ent | - | ped |
| `0x2C61FA994B5D7377` | h | i | ped |
| `0x2D409706ACA59955` | h | - | ped |
| `0x2DA75B0B6ABD5FFE` | ptr, i | i | ped |
| `0x2DCDECD1DE3C225A` | h | i | ped |
| `0x2EE5142344976F73` | ptr, h | - | ped |
| `0x2F6158CF3B9BB53C` | h | i | ped |
| `0x306AFA331466B2DB` | h | i | ped |
| `0x30C5016110C16335` | ptr, i, i | - | ped |
| `0x30F42CC01F24E325` | ptr, ptr, h | - | ped |
| `0x3329A2F9532FE6AC` | h | - | ped |
| `0x3348F633E2487727` | ptr, i | - | ped |
| `0x34A1259D3B92244B` | h | - | ped |
| `0x36D5CFBB96879B6A` | ptr, ent | i | ped |
| `0x37CC393D1535153C` | h | i | ped |
| `0x3811EA41E678F3BF` | h | i | ped |
| `0x38363B4EA1F48A64` | h | i | ped |
| `0x383FE10E9DA2DA5C` | h | i | ped |
| `0x3879AA499D7513C7` | h | i | ped |
| `0x388DC74CB5038D77` | ptr, ent | i | ped |
| `0x38DF8677F06E106C` | h, ?, ?, vec, i, ptr, i | - | ped |
| `0x3917CCB414B4228D` | ptr, i, i, i, ?, i | i | ped |
| `0x39740738427EBD93` | ptr, ent | i | ped |
| `0x3A047146DD236909` | ptr, i | - | ped |
| `0x3A69476C51AFF0C9` | h | i | ped |
| `0x3ADEA79DDF95AD81` | h | i | ped |
| `0x3B2296A3689A826F` | h | i | ped |
| `0x3B398BDA3DAECA3B` | h | i | ped |
| `0x3C57127C15FAD15A` | h | - | ped |
| `0x3C60D2EF44883225` | h | i | ped |
| `0x3CEB6BF68C309CC0` | ptr, i | - | ped |
| `0x3CF6F9E680CEF858` | h | - | ped |
| `0x3D9517BF6567B0CD` | h | - | ped |
| `0x3DF5AF260BEF017B` | ptr, i | - | ped |
| `0x3E0305B7E716C140` | h | i | ped |
| `0x3E3C457F9E0D201B` | h, ?, h | - | ped |
| `0x3E488E76D2A7A0E1` | ptr, h | i | ped |
| `0x3E8F3BB39AFBBFDF` | h | - | ped |
| `0x3F087225A764EE54` | ptr, i | vec | ped |
| `0x3F5312683BF8A426` | ptr, h | - | ped |
| `0x415DC3BF59158479` | ptr, i | i | ped |
| `0x417DA746507A12C5` | h | - | ped |
| `0x418F643703392472` | ptr, ent | - | ped |
| `0x42123B112A826BCC` | h | i | ped |
| `0x42C4796C12979D28` | h | - | ped |
| `0x42FA75E5B4CCD887` | h | vec | ped |
| `0x438EF01B6A17C8D7` | ent, ?, i | - | ped |
| `0x43B461B03BE025BF` | ptr, i | - | ped |
| `0x453AE3B23F2C6BF2` | h | i | ped |
| `0x45651669594B90BA` | h | i | ped |
| `0x46672075B8E14E2E` | h | vec | ped |
| `0x46B2A15AF2D22DCF` | h, ?, f, i | vec | ped |
| `0x47923DFE602C8727` | h | i | ped |
| `0x47BC079321F54746` | ptr, i | vec | ped |
| `0x47E1A0E4C2A8730C` | h | i | ped |
| `0x48850716AEC19525` | h | i | ped |
| `0x48DD2B067C5F1F11` | ptr, ent | f | ped |
| `0x4A36708A59FA5270` | ptr, h | - | ped |
| `0x4B39FA852F2923A8` | h | - | ped |
| `0x4B5929AFD4A6BC22` | ptr, i | - | ped |
| `0x4C62EA295794F116` | h | - | ped |
| `0x4E6F915D5756A313` | ptr, ptr, i | - | ped |
| `0x4EB19B40E527C81E` | h | i | ped |
| `0x4EF83194F9141FBD` | ptr, i | - | ped |
| `0x5079DD0EC2ECD28B` | h | i | ped |
| `0x50D6F38557EDF141` | ptr, ent | i | ped |
| `0x5410392A22E7E34D` | ptr, h | i | ped |
| `0x54FBFE5B2B6420E1` | h | i | ped |
| `0x5599F0AA2537F0C7` | ptr, i, f | - | ped |
| `0x55F1D23C9ED49CB5` | ptr, ptr, i | vec | ped |
| `0x56F4844DF08DFD65` | ptr, ptr, i, b, i, b | i | ped |
| `0x5729033625EDA6F2` | h | i | ped |
| `0x5741C9BD35C97D02` | h, ?, i | - | ped |
| `0x57C08508BA6108A5` | ptr, i | - | ped |
| `0x57C323B6CFB9608F` | ptr, ptr, i, b | i | ped |
| `0x5856A33AB305C4EB` | ptr, h | - | ped |
| `0x58BECE7D02A750A7` | h | - | ped |
| `0x5B6ECB8753541626` | h | - | ped |
| `0x5CC0CC02DE7DCDBB` | h | - | ped |
| `0x5DCA159AAD62EEAB` | ptr, i, i | - | ped |
| `0x5DEA1F1A979DE4FB` | h | - | ped |
| `0x5E0E983A5EDC26DE` | ptr, i | - | ped |
| `0x637CD35DA1190333` | ptr, ent | vec | ped |
| `0x6878AF0098D7DBAE` | h | - | ped |
| `0x6938061DC7C7076C` | ptr, ptr, ptr, i | i | ped |
| `0x6E60C14FB1196778` | ptr, h, ?, i, i | i | ped |
| `0x701688175A848643` | h | - | ped |
| `0x7021A23EF6E8E590` | ent, vec, i | - | ped |
| `0x710D79102609B4E2` | h | - | ped |
| `0x71BFC8A6314BF498` | h | i | ped |
| `0x72B00F2F7F2ACB0B` | h | - | ped |
| `0x73D9CF64D8561193` | ptr, i | - | ped |
| `0x74F8B4CEE63F4C87` | ptr, i | - | ped |
| `0x7A09D1B9D71BABC0` | ptr, i | i | ped |
| `0x7C2BA845220BDA2D` | h | - | ped |
| `0x7CF9727F0F8AE43A` | ptr, ptr, i | i | ped |
| `0x7F8ADB0301DBABC2` | ptr, i, h | i | ped |
| `0x82206BF62D26A401` | ptr, h | i | ped |
| `0x8292BC7DDD7DFB5C` | ptr, i | i | ped |
| `0x851C5AEB9521BC54` | ptr, h | - | ped |
| `0x856018E0E00F1318` | h | i | ped |
| `0x868F9DEF81AE7A46` | ptr, ptr, i | - | ped |
| `0x873F10C9063A3585` | h | i | ped |
| `0x884A4CF4F8B77332` | h | vec | ped |
| `0x886750AC410F0141` | ptr, ptr, h | i | ped |
| `0x89D1EBF498A64119` | ptr, h | - | ped |
| `0x8A7A172421D89484` | ptr, i | i | ped |
| `0x8AF34C79C135154E` | h | i | ped |
| `0x8CABC09D884F1D98` | ptr, b | - | ped |
| `0x8CC0BAF364B79654` | h | - | ped |
| `0x8F268E053AB28017` | h | - | ped |
| `0x8F569CB89CA9B778` | h | - | ped |
| `0x900CAA52D9109732` | h | i | ped |
| `0x9083BA7FACB63D4C` | h | i | ped |
| `0x91F71D5FF7D9FD87` | h | i | ped |
| `0x9272C400555EBD7D` | ent | - | ped |
| `0x9302CBE369889FFA` | h | - | ped |
| `0x93E73E756813D1D1` | h | - | ped |
| `0x941D764977A4B9B6` | h | i | ped |
| `0x948B09AA2AC2853C` | h | i | ped |
| `0x9537FF710F2109A1` | h | i | ped |
| `0x9649072BAF011119` | ptr, ent, vec | - | ped |
| `0x96E960A6566F49B5` | ptr, ptr, i | i | ped |
| `0x98EC55ADF4C56654` | ptr, ent | - | ped |
| `0x99AD1AF85893C271` | ptr, i | i | ped |
| `0x9AD9ECF1F2C77EED` | ptr, ptr, i, i | i | ped |
| `0x9B1C7A04C6E4296C` | h | - | ped |
| `0x9C41AE345C272F36` | ptr, i | i | ped |
| `0x9E6374B199417259` | h | - | ped |
| `0x9ED8C3C3883D9C74` | h | - | ped |
| `0xA0CB60782A68AC03` | h | i | ped |
| `0xA1607A446D5B2865` | h | i | ped |
| `0xA21A9B863500F9D0` | ptr, ent | - | ped |
| `0xA43BF4BA172830DA` | ptr, b | - | ped |
| `0xA490361132B4E30A` | h | - | ped |
| `0xA5376627704B4511` | h | - | ped |
| `0xA5E119F695244DFB` | h | - | ped |
| `0xA70D7ED4A603BE28` | ptr, i | i | ped |
| `0xA9B6118CA4C44E16` | h | i | ped |
| `0xAA91E3E128F036AA` | h | i | ped |
| `0xAAAFF85ECD474B49` | h | - | ped |
| `0xAB0C12C0A0139DE5` | h | - | ped |
| `0xABA6395F01117A29` | ptr, i | i | ped |
| `0xABB2FEE2751F2952` | h | i | ped |
| `0xAC2DB18EE255D205` | h | i | ped |
| `0xAC4EF8F92E5C040C` | ptr, i, i, ptr, i | i | ped |
| `0xACB7F5570B7A3CA0` | h | - | ped |
| `0xAD59FE9380432403` | h | - | ped |
| `0xAFA09F8BEEEE7FB7` | h | - | ped |
| `0xB02B860C01D73770` | h | i | ped |
| `0xB156FF787B8057AC` | h | - | ped |
| `0xB21EAEECFFE1B337` | h | - | ped |
| `0xB31A695CA55825E5` | h | - | ped |
| `0xB31DFDF237EA0F9A` | ptr, ent | - | ped |
| `0xB43236C66B9511CB` | ptr, i | - | ped |
| `0xB43F5E0F3C2A7E5C` | h | - | ped |
| `0xB51AA43C1C6F19CA` | h | - | ped |
| `0xB649EB465F68C63D` | h | i | ped |
| `0xB715BE854CEFEE53` | h | - | ped |
| `0xB73045758BE4BD10` | h | - | ped |
| `0xB7E47CDFD0425CF1` | h | - | ped |
| `0xB8A42C02BB9A3C2E` | h | - | ped |
| `0xB92BEDE7C6CCDCA1` | h | i | ped |
| `0xB9779FC2E144E599` | ptr, i | - | ped |
| `0xB97DFBC724BFCF47` | h | - | ped |
| `0xBAC8226ED3D4F272` | h | i | ped |
| `0xBAF8F65A463DFB9E` | ptr, ptr, ptr, i | - | ped |
| `0xBB1B5FAE4489DB07` | h | - | ped |
| `0xBC7A23E46395D471` | - | - | ped |
| `0xBCB25652C4E6398B` | ptr, i | i | ped |
| `0xBCDD1890C94DD6E5` | ptr, i, i | i | ped |
| `0xBF1073DBCB86FCB9` | h | - | ped |
| `0xC50B713D7C403882` | ptr, ptr, ptr, h | i | ped |
| `0xC564DBE7301F124C` | ptr, i | i | ped |
| `0xC6A930DA49A1808C` | ptr, h | - | ped |
| `0xC7365979F2453563` | h | i | ped |
| `0xC74F6C5C007FC0BC` | h | i | ped |
| `0xC8464BDF931E95A6` | h | - | ped |
| `0xCAFD8DEBD7A755B7` | h | i | ped |
| `0xCCD4E15ECC8E3A8D` | h | - | ped |
| `0xCD0642905E055F22` | h | i | ped |
| `0xCD6103EB2469194B` | h | i | ped |
| `0xCF43114C7FD28FEB` | ptr, h | i | ped |
| `0xCFA7227120B4BF6D` | ptr, ptr, i | i | ped |
| `0xD067A1AF27B1112F` | h | vec | ped |
| `0xD1BBE23BA6FE756F` | h | i | ped |
| `0xD2FA4DD15D9B71AD` | h | i | ped |
| `0xD3D194E53D8A2876` | ptr, ent | - | ped |
| `0xD439F72934628532` | ptr, h | i | ped |
| `0xD43C85B2C1B32EA3` | h | i | ped |
| `0xD4CD8999683B8ADE` | ptr, ptr, i | - | ped |
| `0xD6D2DC0371BFC197` | ptr, i, i | i | ped |
| `0xD6F4C201E1AFE58E` | ptr, i, i | - | ped |
| `0xD8FB6FBC27A4DA76` | ptr, i | i | ped |
| `0xDA5A36CE85898F68` | h | i | ped |
| `0xDC00F71BFBAAAB90` | ptr, h | i | ped |
| `0xDC063390A9407E47` | h | i | ped |
| `0xDC5C6EEADB8B5D41` | h | i | ped |
| `0xDD4AA653EA2F8271` | h | i | ped |
| `0xDD880D8F2B9452E2` | h | i | ped |
| `0xDE33FBD1D032C36C` | ptr, i | i | ped |
| `0xDECA532CA1D5FD7E` | h | - | ped |
| `0xE046A2B252AF148F` | h | i | ped |
| `0xE06C2F161AC98A65` | ptr, h | i | ped |
| `0xE1E167B6AC1CD34E` | ptr, i | i | ped |
| `0xE217F6D11336F48E` | h | - | ped |
| `0xE2BC8358B4D4E576` | h | - | ped |
| `0xE2FA57BA011ABD92` | h | - | ped |
| `0xE3BB330878F7692A` | ent, ?, i | - | ped |
| `0xE4DF10F9E84EFF56` | h | - | ped |
| `0xE53F76C4D9FAB147` | ent | i | ped |
| `0xE5F19E66941F1B31` | ptr, i | - | ped |
| `0xE5F387B05E55867B` | ptr, i, h | i | ped |
| `0xE75D1448FD3B5770` | ent, i | i | ped |
| `0xE7622B4886266059` | ptr, ptr, h | i | ped |
| `0xE8BF3A800EA89901` | h | i | ped |
| `0xE9714D059B583460` | h | i | ped |
| `0xE9B709953296CC38` | ptr, i | - | ped |
| `0xEAEE5B3A3646ABBF` | ptr, i | i | ped |
| `0xEC9C32E731043EA8` | h, ?, ?, i | - | ped |
| `0xECBFED88A18A9D7F` | h | i | ped |
| `0xEE566962A01B2640` | h | i | ped |
| `0xEE7226110FF2DCC4` | ptr, i, h | i | ped |
| `0xEE97F74570FB187B` | h | - | ped |
| `0xEF631C3EEEA7FB66` | ptr, ptr, f | vec | ped |
| `0xF25ED533A8CC8962` | h | - | ped |
| `0xF2713A2FA9ED06EC` | h | - | ped |
| `0xF33E27C8D1F03DC0` | h | - | ped |
| `0xF5232E6708E87849` | ptr, i, ptr, i | i | ped |
| `0xF56CB563EE229030` | h | i | ped |
| `0xF58B6C49DED21EFB` | h | i | ped |
| `0xF64ADA162607BAAB` | h, ?, ?, f, f, f, f, f, f, f, vec, f, i, i | i | ped |
| `0xF71B58FBDB6F515E` | ptr, ent | - | ped |
| `0xF7502F4A60B3D0A0` | h | - | ped |
| `0xF7A9FC33FE08B0FA` | ptr, i | - | ped |
| `0xF9190E61D22BD052` | ptr, ptr, i, i | - | ped |
| `0xF9A6FCBE6C5EBDEC` | h, ?, i, h | - | ped |
| `0xFA14CE15C4BEBA70` | ptr, i | i | ped |
| `0xFC813BA1F986431C` | h | - | ped |
| `0xFCF521ABE199E7EF` | ptr, i, i | - | ped |
| `0xFDDFBFA4BF97F79E` | ptr, ent | - | ped |
| `0xFE3B247C095DE5E5` | ptr, i, i | i | ped |
| `0x0278580BE56C28AC` | ptr, ptr, ptr, ptr, ptr, vec | i | player |
| `0x058300C864B3A9B4` | h, ?, i | - | player |
| `0x0679B1B4C9972BAE` | ptr, i | i | player |
| `0x075570F6E288FDC5` | h | - | player |
| `0x07A98578D6B1A671` | h | i | player |
| `0x0AD17D3FEACC4526` | ptr, i | vec | player |
| `0x0CF3C62C507E765A` | ptr, i | - | player |
| `0x0D1C6CB33404B6AE` | ptr, ptr, i | i | player |
| `0x0E602F844822A017` | h | i | player |
| `0x0F47A25C1177B3F4` | h | - | player |
| `0x10117A64433BD4FA` | h, ?, i | i | player |
| `0x11826210DD9800F0` | h | i | player |
| `0x11FC6C41BCF22916` | h | i | player |
| `0x16C336425232BA14` | h | i | player |
| `0x17F3890A33BB0E1C` | h | - | player |
| `0x1F8E421B2B0BE4E2` | h | - | player |
| `0x21066F23131802B8` | h | i | player |
| `0x285428D440A82814` | ptr, i | i | player |
| `0x2C0DA863D96CBF7C` | ent | i | player |
| `0x2C9D74213EE6EBC6` | ent | i | player |
| `0x379D9C2ABBEBA368` | h | i | player |
| `0x39D4C7A1A4BE6172` | h | - | player |
| `0x43DE909335093488` | h | - | player |
| `0x4541F51EECC19AE1` | h | - | player |
| `0x49FA947272EDF6CF` | h | - | player |
| `0x4A921D6297615511` | h | - | player |
| `0x59419E5A4F5129FB` | h | i | player |
| `0x5B05B42C8B16249B` | h | - | player |
| `0x5FA7F3EA1E9AB816` | h | - | player |
| `0x61A08CBC8E835091` | ptr, i | i | player |
| `0x6FD10A05F266475D` | ptr, i | i | player |
| `0x7042B9CCAD69C9EC` | ptr, i | - | player |
| `0x726FFB7950D1EB82` | h | i | player |
| `0x7889750644D82A6E` | ptr, i | i | player |
| `0x7BAA80094083D246` | ptr, i | - | player |
| `0x7CFBFA5CE1F132D0` | h | - | player |
| `0x83959D5574D7F0BE` | ptr, i | - | player |
| `0x8A31B74018B9ED44` | ptr, i | - | player |
| `0x8B9AAE89F3C6D24C` | h, ?, f | - | player |
| `0x8D5494F147225499` | ptr, i | - | player |
| `0x8EF2A9CC2B86553B` | h | - | player |
| `0x920A74A242761CEA` | ptr, i, i, i | f | player |
| `0x924B1FEF0B26A913` | ptr, i | - | player |
| `0x9552894B7CC68A7F` | h | i | player |
| `0x985271180EE35A67` | h | - | player |
| `0x99F1DCCA3222B48B` | ptr, i, i | - | player |
| `0x9A6A856B3A41D3AB` | h | - | player |
| `0x9DD1D317E14F1501` | h | i | player |
| `0xA0A1CFBB9A79C349` | ptr, i, i, i, ptr, i | i | player |
| `0xA5DA8EB6B033F543` | h | - | player |
| `0xA60F156AFF14261A` | ptr, i | - | player |
| `0xA738577037841648` | h | f | player |
| `0xA76AA64F6CC38FB0` | h | i | player |
| `0xA9E47CBABF8E33DD` | h | - | player |
| `0xABFD1F427D5D3214` | h | - | player |
| `0xB18B4F1089F9F7DD` | h | - | player |
| `0xB2320252A44A6C95` | h, ?, ?, ?, vec, ?, ?, ?, f | - | player |
| `0xB26AD661DC03CFB8` | ptr, i | i | player |
| `0xB7B70316C9EB9659` | h | - | player |
| `0xB845C964C7984C2E` | h | i | player |
| `0xB99A6A1A02BBBC84` | h | - | player |
| `0xBD98CF676638B3A1` | h | - | player |
| `0xBDC33D7F6BA9DD3A` | ptr, i | - | player |
| `0xC1E644041A135A95` | h | i | player |
| `0xC2F0F59F0FE34DE2` | ptr, i | - | player |
| `0xC359E06DA2A87B62` | ptr, i | - | player |
| `0xC42B2DC782D405C1` | h | - | player |
| `0xC4ED6B529523720E` | h | - | player |
| `0xC60B3730990C83E4` | h | i | player |
| `0xC62EB7180D2D9B96` | ptr, i | - | player |
| `0xC6BE24CDE9C138D4` | h | - | player |
| `0xC728BBA9810D5D01` | ptr, i, i, i | - | player |
| `0xC7EEFE169F131B1B` | ptr, i | - | player |
| `0xC8DE3428BE5FEAE4` | h | i | player |
| `0xCB05E36A4C6A877F` | h | f | player |
| `0xCBFBC5628262AF10` | ptr, i, i, i | f | player |
| `0xCCFB5B184D9361EA` | h | - | player |
| `0xCE0179A02562841D` | h | i | player |
| `0xCE3B788D5B3C6F40` | h | i | player |
| `0xD156EE4F49B5BE78` | ptr, i | - | player |
| `0xD1E3705136AD7FE8` | h | - | player |
| `0xD41C3E867A5D4652` | h | - | player |
| `0xD5763288B2950DA6` | h | - | player |
| `0xD619914E19AA62DD` | h | i | player |
| `0xD7E57470B7F6F964` | ptr, i | - | player |
| `0xD83248EA117A958C` | h | - | player |
| `0xD833EE07CA6271BA` | ptr, h | i | player |
| `0xD92913E9176047D0` | ptr, i | - | player |
| `0xD9EE36D7A7D55161` | h | - | player |
| `0xDAE6089FC1D93D22` | h | i | player |
| `0xDC6C6D4CFDF3DA2C` | ptr, i, h | - | player |
| `0xDE0658B8A0336CC0` | ent | - | player |
| `0xDE3A98CC00C0AD3D` | ptr, i | - | player |
| `0xE51744387071BD00` | h | - | player |
| `0xE5F7625EAC31B93F` | h | - | player |
| `0xE6A54FA37EBEEFF1` | ptr, i | i | player |
| `0xEEDC4C8A4BC07989` | h | - | player |
| `0xF1DA91BC5BD3E664` | ptr, i, i | - | player |
| `0xF7C6A5E3507AB2AC` | h | - | player |
| `0xFB7FCD582A0EF376` | ptr, i | vec | player |
| `0xFF6F18C5F9E9CDA0` | h | - | player |
| `0x33850F3023300CD0` | h | - | population |
| `0x90274C7480ABFF2E` | h | - | population |
| `0xA695E3A53E47CFC5` | ptr, ptr, i | - | population |
| `0xB9C4B7B3F8775C43` | h | - | population |
| `0xE651EE13D1357758` | h | - | population |
| `0x098B4FCD5AC5BBC7` | h | - | streaming |
| `0x0D8AD85198086247` | h | - | streaming |
| `0x288922A148E0F895` | h, ?, f | - | streaming |
| `0x34C4F8991623E404` | h | - | streaming |
| `0x46FD9602CCD0A14E` | h | i | streaming |
| `0x4FE0642E29F94E2F` | h | - | streaming |
| `0x56AAA4BB12ED791B` | ptr, i | - | streaming |
| `0x619D2A7C39F89B95` | h | i | streaming |
| `0x749C90C786F9A031` | h | i | streaming |
| `0x7719EC1FF42C12B8` | h | - | streaming |
| `0x7B6347106A32EFAD` | h | - | streaming |
| `0x7E8A1661E70C1641` | h | i | streaming |
| `0x903D65451CCA559A` | h | - | streaming |
| `0x9BBE0965B5E99A20` | h | i | streaming |
| `0x9F92467B100B1FDC` | h | - | streaming |
| `0xA927CEBDEDC50CFB` | h | i | streaming |
| `0xD15286CB50E94803` | ptr, h | - | streaming |
| `0xD301044DAD16B74D` | h | i | streaming |
| `0xF138ABC713B17A4C` | h | i | streaming |
| `0x002A59EEA87021CF` | h | - | task |
| `0x0207ADBAA8BE3B91` | ptr, i | - | task |
| `0x028F05B3DB4CB0FA` | ptr, i | - | task |
| `0x06400395719392FD` | h | - | task |
| `0x07A9CA3BC0D587C8` | h | i | task |
| `0x091882DE52B6EA54` | h | i | task |
| `0x0982690E6B551B14` | ptr, i | i | task |
| `0x09AEDBC5D4EFE526` | h | - | task |
| `0x0D4C773BA6E9C6E8` | ptr, h | i | task |
| `0x0EBE4BD680AD8903` | ptr, ptr, h | i | task |
| `0x100DBD1AE690A29E` | h, ?, f | - | task |
| `0x11D6D35159CBF789` | ptr, ptr, h | i | task |
| `0x12AA8DACC19C47DC` | ptr, ent | i | task |
| `0x162F83ECA6218A46` | ptr, ptr, h | i | task |
| `0x169B4BAFDAB4FDBE` | ptr, i | - | task |
| `0x16DB948F087643BE` | h | i | task |
| `0x16F651EFEC6190D0` | h | i | task |
| `0x18FA57490F9BD54C` | h | i | task |
| `0x19790927DA74AB5D` | h, ?, i | - | task |
| `0x19DE3EEC8CAE3A6A` | h | - | task |
| `0x1B95E258670B3C14` | h | - | task |
| `0x1D7161413525F8A0` | h | - | task |
| `0x1D7887320A03644B` | h | - | task |
| `0x1D82BA756DD3D2ED` | h | - | task |
| `0x1DA56D83E2C2BCFF` | ptr, ptr, vec, i, vec, ptr, f, i, ptr, h | - | task |
| `0x214EBCB20C3E758F` | h | - | task |
| `0x22D9B7EEC3D13712` | ptr, i | - | task |
| `0x244BE52884A66C63` | ptr, i | - | task |
| `0x24CC9013A3AFB4F1` | h | - | task |
| `0x26235DCA888C4321` | h | i | task |
| `0x26B0B99597630CA0` | h | i | task |
| `0x26DCE7A7FFB4EFE4` | ptr, ent | i | task |
| `0x28BB7619BA205458` | ptr, i, f | - | task |
| `0x2B5C25E06CA24269` | ptr, i | i | task |
| `0x2CD66CE71C0564AB` | h | i | task |
| `0x313C58355FADCAEA` | h | - | task |
| `0x3228AB1245B77A2D` | h | i | task |
| `0x333B03B7D4BE2E66` | ptr, i | i | task |
| `0x363CA2A4A1B8B6E3` | h | - | task |
| `0x363FB0C93D3B5E5D` | ptr, h | i | task |
| `0x393BD1B3CEC6C703` | ptr, ptr, ptr, ptr, i, i, i, i | - | task |
| `0x39C7B1995522E6E6` | ptr, i | - | task |
| `0x39CE54E0DDC713C1` | h | i | task |
| `0x3C7EE4BEEE8AD7EC` | h | - | task |
| `0x3E1B167E817C02B3` | ptr, i, i | - | task |
| `0x3F23BABC5DC9BDD9` | h | - | task |
| `0x3F6D1CC3BE72B720` | h | i | task |
| `0x40AAB1CCD2216464` | h | - | task |
| `0x4209689154932E5E` | h | i | task |
| `0x424921CA61574C02` | ptr, i | i | task |
| `0x44726F38EDF74992` | ptr, ptr, i | - | task |
| `0x449EEE1BC16C2223` | h | - | task |
| `0x44B99A791D87CAFE` | ptr, h | - | task |
| `0x454D276746C6CF29` | h | i | task |
| `0x46272AFABF3599A5` | ptr, i | - | task |
| `0x485347F7F7732E64` | ptr, ptr, h | i | task |
| `0x48AD9944E854D3CD` | h | - | task |
| `0x49243ABE3D72C715` | h | i | task |
| `0x49303FCBD8C84B2C` | h, ?, vec, f, ?, ?, f | - | task |
| `0x4ADD532BD741B248` | ptr, ptr, h | - | task |
| `0x4B41572D497CC750` | h | i | task |
| `0x4D217EB6E757EA26` | h | i | task |
| `0x4F4A39ADD16BF546` | h | - | task |
| `0x4FFB01E04EA762C6` | h | - | task |
| `0x51410BD04F41FE3C` | ptr, ptr, i, b | i | task |
| `0x51CEE2CDCBA34CD2` | h | i | task |
| `0x5228E1BFB8B1B049` | h | - | task |
| `0x52E7C592801CC7D8` | h | i | task |
| `0x53342055DCF38688` | h | i | task |
| `0x536AF9217F976D97` | h | - | task |
| `0x53B5B8096C181FAB` | h | - | task |
| `0x54FFAD20089058F9` | ptr, ptr, i, i | - | task |
| `0x572591FA22E2583C` | h | i | task |
| `0x584C4944E94361AA` | ptr, i | i | task |
| `0x586E9365017189CF` | ptr, h | - | task |
| `0x58F42912BE725C5A` | h, ?, i | i | task |
| `0x5A6D974A56FD1096` | ptr, h | - | task |
| `0x5B3F2FC4B516FABC` | h | i | task |
| `0x5BAB380BB336F715` | h | - | task |
| `0x5BCDDC748EB011D2` | h | - | task |
| `0x5BEA2E0B99571F5A` | h | i | task |
| `0x5CA5CEF4405ADB37` | h, ?, i | i | task |
| `0x5CD6498ACC3ED36E` | ptr, i | - | task |
| `0x5E66DD02E54CC35C` | h | i | task |
| `0x5F757FE3CEA9DC72` | h | i | task |
| `0x616CFD8D8EC964A1` | h | i | task |
| `0x61728345F34C2E6E` | h | i | task |
| `0x621221D12B11A7C3` | h | i | task |
| `0x62B93B18D3732493` | ptr, ent | - | task |
| `0x677FF584DDFB6EF5` | ptr, h | - | task |
| `0x67CFF02EF5DC43A0` | ptr, i, i, i | i | task |
| `0x6BB578E4FC89D874` | h | i | task |
| `0x6BB86CE0A5ECA795` | h | i | task |
| `0x6C140CF048131153` | ptr, h | - | task |
| `0x6D452DECAA3BF48A` | ptr, i | i | task |
| `0x6DFA31CE5F28660F` | ptr, i, f | - | task |
| `0x6E1B592683AFCE7D` | h | - | task |
| `0x6EDC1C472F721353` | h | - | task |
| `0x6F0BCBDE39C5E783` | ptr, i, i | i | task |
| `0x6F9534D741E19A55` | ptr, ptr, i, vec | - | task |
| `0x70389ECAE656117C` | h | i | task |
| `0x71D00491649F6893` | ent | - | task |
| `0x732F3E594FEF9A13` | h | - | task |
| `0x73B63EE760593425` | h | - | task |
| `0x7446FD70077FF260` | ptr, ptr, h | i | task |
| `0x752A35F2866CD4A8` | ptr, ptr, ent | i | task |
| `0x753E0E179AB2FF0F` | ptr, i | - | task |
| `0x75974C32670BA685` | ptr, i | i | task |
| `0x77105413AE30A73F` | ptr, i | - | task |
| `0x7BB997E1B75ED3F8` | ent | - | task |
| `0x7D02B81E75B54F63` | h | - | task |
| `0x7E522A2A9192BA71` | ptr, i | - | task |
| `0x803612909A30AB6B` | h | - | task |
| `0x8087DCA1216118D5` | h | i | task |
| `0x808D0C83BECE7ACE` | h | i | task |
| `0x812D762A67DFAAF8` | h | - | task |
| `0x82C12348BE8EF532` | h | i | task |
| `0x89839F28C39A7645` | h | i | task |
| `0x89AAC13D88289B4E` | h | i | task |
| `0x89D2DB8B713E6164` | ptr, i | i | task |
| `0x89ED4E3CEB6ADDBD` | h | i | task |
| `0x8B8397A4EF56FD70` | h | i | task |
| `0x8B892584415E06FD` | h | - | task |
| `0x8C811EE775562FF5` | h, ?, ?, ?, i, i, i, i | i | task |
| `0x8CA0A2F245D5AFB7` | ptr, i | i | task |
| `0x8CEF1452C8BFAFA2` | h | - | task |
| `0x8F6C949BE6E14A40` | h | - | task |
| `0x9170E0AFEAD12E4A` | ptr, i | - | task |
| `0x9204CFC4E4C4BC4B` | h | i | task |
| `0x920E2B0799F57078` | h | - | task |
| `0x94CF96E6CE45C1FD` | h | i | task |
| `0x965193DF5816D9E3` | h | - | task |
| `0x971B9E922E84EFBD` | h | - | task |
| `0x980649006A81A193` | h | i | task |
| `0x9818AC1135F0161E` | h | i | task |
| `0x998A94AA11CD5714` | ptr, i | - | task |
| `0x9A1EC039FD93F37D` | ptr, i, i | i | task |
| `0x9AAB62BB8D2F5ADE` | h | - | task |
| `0x9BD692EF6B654CDC` | ptr, i | i | task |
| `0x9C29E2041DC3644D` | ptr, i | - | task |
| `0x9C96C0E5219EB926` | ptr, i | - | task |
| `0x9D27516D9F8BE4F7` | h | i | task |
| `0x9E6D7DBA958A3325` | h | i | task |
| `0x9E922CE01563A2C8` | h | - | task |
| `0x9F04FC8DDB7DC4CA` | h | f | task |
| `0xA029C510F280295A` | h | - | task |
| `0xA284EF8E7B88B751` | h | i | task |
| `0xA620727E5E485B16` | h | - | task |
| `0xA69487C411F10BD8` | ptr, i, f, i | - | task |
| `0xA6DB2A5168DC59AD` | ptr, ptr, ptr, ptr, vec, i | - | task |
| `0xA6F645B457C34993` | ptr, i | - | task |
| `0xA8423A60990371F0` | h | - | task |
| `0xAAC8A97B64B0F9E2` | h | i | task |
| `0xAAF5D19F69153025` | h | i | task |
| `0xAC83B9026F5A7956` | h | - | task |
| `0xACD35AD2F75B0765` | h | - | task |
| `0xB05553D0CDF5D425` | h | - | task |
| `0xB07552FE99D2DBBD` | h | - | task |
| `0xB233F62AD14982A9` | h | - | task |
| `0xB48309D0B2155BB0` | ptr, i, i, i | - | task |
| `0xB5F36A8274590B89` | h | i | task |
| `0xB8122E322D15FD34` | ptr, i, i | i | task |
| `0xB953E92F0DCD3D3A` | h | - | task |
| `0xBA3C26DCA234FADA` | ptr, i | i | task |
| `0xBA72CB3202816A36` | h | - | task |
| `0xBA7724030088670D` | h | i | task |
| `0xBB80969118514B90` | h, ?, i | - | task |
| `0xBC148C5D06C16D55` | ptr, i, i | - | task |
| `0xBC924BC5DB36A6E2` | ptr, i | i | task |
| `0xBCE56FD471D1867C` | h | - | task |
| `0xBD161DCEA2827A85` | h | f | task |
| `0xBD6EFF58FEBCBE8E` | h, ?, i | - | task |
| `0xBE5C23272279A9D1` | h | i | task |
| `0xBE7D321792EBCE8B` | h | - | task |
| `0xBF1F301F1932F48A` | h | - | task |
| `0xBF3948AADF480964` | h | i | task |
| `0xC3D88B09FDB62E69` | h | i | task |
| `0xC4758A2FB7A7EB71` | h | - | task |
| `0xC5B48E0FBDE625BF` | h | f | task |
| `0xC76D69C0D24A8814` | h | i | task |
| `0xC76DC72F6AB0DF3F` | ptr, i, i | - | task |
| `0xC7AD452EE867FB7E` | h | i | task |
| `0xC84DC8F4AF232CC2` | h | - | task |
| `0xC8579021B51E200C` | h | i | task |
| `0xC9441974E6FA0BD7` | h | - | task |
| `0xCC76678D9B79D22D` | h | i | task |
| `0xCCF4C8D984F88D22` | h | - | task |
| `0xCEEFB77101293046` | ptr, ptr, h | i | task |
| `0xD081442414BA38CE` | ptr, h | - | task |
| `0xD103E595AE436C39` | h | - | task |
| `0xD248BA70D9C37382` | h | - | task |
| `0xD25677C4A0CFEB4F` | ptr, i, vec, i, i | i | task |
| `0xD3DCFAF693C353C9` | ptr, i | - | task |
| `0xD55E176AFBCE32A7` | ptr, h | - | task |
| `0xD580563EA0D2737B` | ptr, ptr, ptr, ptr, vec, i | - | task |
| `0xD98399CEB2DD4D4B` | ptr, i | i | task |
| `0xDC0D9CA87A56EFA0` | ptr, ptr, i, ?, ?, i | - | task |
| `0xDD2C81B69A33AB27` | h | i | task |
| `0xDD9CFCED8AC3AD81` | h | - | task |
| `0xDEC439A6D9502CAB` | h | i | task |
| `0xDEE7A3A2EA5A5AD9` | ptr, ent | i | task |
| `0xE03ED5F3CF89BE78` | h | i | task |
| `0xE2890029CD45BC3A` | ptr, ptr, vec, f, f | - | task |
| `0xE356E82339B11C92` | ptr, i, i | - | task |
| `0xE66892DEEDA3D25F` | ptr, ptr, vec, i, ptr, f, i, ptr, h | - | task |
| `0xE70B727DD6A7A614` | h | i | task |
| `0xEA1371159A8FA03D` | h | - | task |
| `0xEABE5875CDD97EE6` | h | i | task |
| `0xEB2F15F6F8C0A648` | h | i | task |
| `0xEB9443B72FDDEC28` | ptr, i | - | task |
| `0xEBAC5302B9E1929D` | ent | i | task |
| `0xEBD41FA0EF27A74F` | ptr, i, f | - | task |
| `0xEC7A2C2F79854901` | h | - | task |
| `0xEC81D1643DB667B2` | h | - | task |
| `0xED6B56790E9B61F3` | ptr, i, i | - | task |
| `0xEDE015BFB4DBF0BE` | ptr, i, f | - | task |
| `0xEE3CB3E2D33ED8E3` | h | - | task |
| `0xEEA36FAE7FABEB0A` | ptr, ptr, ptr, ptr, i, ptr, f, i, vec | - | task |
| `0xEF0DACEE0FEC2E10` | ptr, i, f | - | task |
| `0xEF18DF7F60B7E66F` | h | - | task |
| `0xEF211A4EE7D4075D` | h | i | task |
| `0xEF70C8D858ADD389` | ptr, ptr, i | - | task |
| `0xF0472BBAAAD07D6D` | ptr, ptr, ptr, i, i | - | task |
| `0xF19471FB56B0CACB` | ptr, i | - | task |
| `0xF1FD815062F68265` | ptr, i | i | task |
| `0xF3129B08E12A6992` | h | - | task |
| `0xF3A4CABAD7CC3D19` | h | - | task |
| `0xF5FA75CD1DB37E7D` | ptr, i, i | i | task |
| `0xF705EC66ECA84EBE` | h | i | task |
| `0xF9B42C6F01A39E88` | h | i | task |
| `0xFBC5DA887D632DD1` | h | i | task |
| `0xFC3DA909062674AE` | ptr, ptr, ptr, ptr, vec, f, i | - | task |
| `0xFD2745E884486216` | ptr, i | - | task |
| `0xFDA0BC869A81E87B` | ptr, h | - | task |
| `0xFDCAF8B7B65A82CA` | h | - | task |
| `0xFE4F0E7CBEA7E1B1` | h | - | task |
| `0x00E281C3F67257A4` | h | - | vehicle |
| `0x00F6E2618E1D85F7` | h | - | vehicle |
| `0x018EAFFAA2C501E5` | h | i | vehicle |
| `0x03029916C19AE4B1` | h, ?, ?, h | i | vehicle |
| `0x030D885829952274` | h | i | vehicle |
| `0x0321DB0FF7E8A7FE` | ptr, b | - | vehicle |
| `0x041DB127F268CA75` | h | - | vehicle |
| `0x045FA25F3C663376` | ptr, ptr, i | - | vehicle |
| `0x05ACF97CB2FF90DC` | ptr, ptr, i | - | vehicle |
| `0x05FF605F3F8037EC` | h | - | vehicle |
| `0x0655B748BDA840CC` | h | - | vehicle |
| `0x067936C0C47A72C9` | h, ?, f, ptr, i, ptr, h | - | vehicle |
| `0x0681EF3CF8D7BDD6` | h | - | vehicle |
| `0x06F21BD7CCDA4770` | ptr, ptr, i | - | vehicle |
| `0x070E39257F4E0EF0` | ptr, h | i | vehicle |
| `0x077C944C9453210E` | h | i | vehicle |
| `0x07F708582FFBA237` | h | - | vehicle |
| `0x095E71ED26659C90` | h | - | vehicle |
| `0x0B980F3A6C922340` | ptr, i | - | vehicle |
| `0x0BEF45D465F8523F` | h, ?, f | - | vehicle |
| `0x0C1B0CE52D9F9DE1` | h | f | vehicle |
| `0x0C6D702E1CFE82CE` | h | - | vehicle |
| `0x0DBE8AFEE93E1FA1` | h | - | vehicle |
| `0x0E0890576740DC77` | h, ?, i | - | vehicle |
| `0x0ED48AFE8A2DE9E3` | h | i | vehicle |
| `0x0F6BB7512E461A16` | h | i | vehicle |
| `0x110A18B434463D0D` | h | - | vehicle |
| `0x11368BCD95E31E73` | h | i | vehicle |
| `0x120682EEA28614CE` | h | - | vehicle |
| `0x127634E91716C1A1` | ptr, i | i | vehicle |
| `0x132937CB80C520A3` | h | - | vehicle |
| `0x1371DE4D38730410` | h, ?, ?, ?, ?, ?, vec | - | vehicle |
| `0x14854FAF0156CE5F` | ptr, i | - | vehicle |
| `0x14DE7FE35905C6C5` | h, ?, i | i | vehicle |
| `0x15233839FD942F2F` | h | - | vehicle |
| `0x15235934F23A5F99` | h | i | vehicle |
| `0x161F03958F48C2E0` | ptr, i, i, i, i | - | vehicle |
| `0x17BBFE4ACBF7D4FB` | ent | i | vehicle |
| `0x18E5C2204FFA7A1F` | h | - | vehicle |
| `0x18F2B7D8F3B285A6` | h, ?, f | - | vehicle |
| `0x19029EC4DFC9512D` | h | - | vehicle |
| `0x1932244C80CF42D2` | ptr, h | - | vehicle |
| `0x1B7E4CAC5E23FB0F` | h | f | vehicle |
| `0x1C8DAE92414C774E` | h | - | vehicle |
| `0x1D9249664F42B3DC` | ptr, ptr, ptr, ptr, h | - | vehicle |
| `0x1DDE51CFFBE2E856` | h, ?, i, i, i, i, i | - | vehicle |
| `0x1E2183CFA8476A5B` | h | - | vehicle |
| `0x1E5CB67576A79F57` | ptr, i, h | - | vehicle |
| `0x1F6B8D1CC1523151` | h | i | vehicle |
| `0x22975C2F98FC759A` | ptr, b | - | vehicle |
| `0x2383CE86E9D52467` | ptr, i, h | i | vehicle |
| `0x23ABD12A62A2B452` | h | i | vehicle |
| `0x23B6603D00ED49EC` | h | - | vehicle |
| `0x23E82748BCEE97B8` | ptr, ptr, i, i, i | - | vehicle |
| `0x2476D3254738006C` | ent | - | vehicle |
| `0x24E30812CEDC0559` | h, ?, h, ?, i, i, i, i, i | - | vehicle |
| `0x263FB676CF507EBB` | h | - | vehicle |
| `0x264BF4E193553E32` | h, ?, i, i | i | vehicle |
| `0x266536A8D986F4B2` | h | - | vehicle |
| `0x27CA06ED6F004954` | h | i | vehicle |
| `0x28C9D763666638E0` | h | i | vehicle |
| `0x295D8BE7A3545C70` | h | i | vehicle |
| `0x29F5E41241BF2B67` | h | i | vehicle |
| `0x2A34841C4E7BC6BE` | h | - | vehicle |
| `0x2A6CF278FD7300BD` | h | i | vehicle |
| `0x2B0F9CBA8D1367CD` | h, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ptr, i | i | vehicle |
| `0x2BAF357063FBEB02` | h | - | vehicle |
| `0x2C292C22B1BE19CE` | h | - | vehicle |
| `0x2E5B68EBD9A750A6` | h | i | vehicle |
| `0x2F6D5909FD4B7B21` | ent, h | i | vehicle |
| `0x2FD5AD18F566B6A4` | ptr, b, i | - | vehicle |
| `0x30362AF8D0FB8956` | h | i | vehicle |
| `0x30C8ED8D2018A988` | h | - | vehicle |
| `0x31E7474CF5A25DAC` | h | f | vehicle |
| `0x33E6427C2AD626D6` | h | - | vehicle |
| `0x340CF0692023033A` | h, ?, i | - | vehicle |
| `0x34E64E76400AF82E` | ptr, ptr, ptr, h | - | vehicle |
| `0x3531BD2E5850AD1F` | h | - | vehicle |
| `0x35C0E668B47569B5` | h | - | vehicle |
| `0x35C71FAC24C9D519` | h | - | vehicle |
| `0x36689205015F57C6` | h | - | vehicle |
| `0x3669B73C80DCFA53` | ptr, i | - | vehicle |
| `0x36A8BA7B778D681D` | ptr, i | - | vehicle |
| `0x370CEFE995818886` | h | - | vehicle |
| `0x37108DFD10146EFA` | h | - | vehicle |
| `0x37BAD22ED3EDE178` | h | - | vehicle |
| `0x3960C73EA0A64600` | h | i | vehicle |
| `0x3A60943E38F056FC` | ptr, h | - | vehicle |
| `0x3B68CCEB6494CEB8` | h | i | vehicle |
| `0x3E044C412BDF60C5` | h | i | vehicle |
| `0x3EE8264B24D69DA8` | h | - | vehicle |
| `0x3F46B351D9994B21` | h | - | vehicle |
| `0x3FAFC54A40461B2E` | ptr, ptr, h | i | vehicle |
| `0x40522ACF0F6C96B9` | h | - | vehicle |
| `0x40A1B1F0CA052032` | h | i | vehicle |
| `0x40CFD84F380A3AC0` | h | - | vehicle |
| `0x4234BF4A3F9303AB` | ptr, i | - | vehicle |
| `0x43248C3614268FBD` | ptr, h | i | vehicle |
| `0x44231ADF1D912AB4` | h | i | vehicle |
| `0x4433B5071F5FDAB2` | h | i | vehicle |
| `0x446DD3A2601305CF` | h | i | vehicle |
| `0x4544C83986B3008B` | h | - | vehicle |
| `0x4566E7F729CA9638` | h | i | vehicle |
| `0x45D0C48719C61BB6` | h | i | vehicle |
| `0x45D685814FA02FEC` | h | - | vehicle |
| `0x464CBA94B8F82BF2` | h | f | vehicle |
| `0x4697374685BC247D` | h | i | vehicle |
| `0x4801FE7000EA8EFD` | h | i | vehicle |
| `0x481800777FFB3580` | ptr, h | i | vehicle |
| `0x48218A70BA2B8590` | h | i | vehicle |
| `0x48226A6B6C29437C` | h | - | vehicle |
| `0x485EF7B40D5F9D9C` | h | - | vehicle |
| `0x48E24B3273B0167D` | h | - | vehicle |
| `0x4A445400B6B64704` | ptr, ptr, h | i | vehicle |
| `0x4A845CCF34305926` | h | f | vehicle |
| `0x4AF6ED37F0E84EF1` | h | i | vehicle |
| `0x4B82B05DFBDE3A99` | ptr, ptr, i | - | vehicle |
| `0x4B9F42360C260690` | h | - | vehicle |
| `0x4C941FA2C85614FE` | h, ?, ?, ptr, h, ?, ?, i, i, i, i, i | i | vehicle |
| `0x4E5018D56E5FBB01` | h | i | vehicle |
| `0x4ED3FB8C7EAA94AF` | ptr, h | i | vehicle |
| `0x4EF42D5028285F5F` | h | i | vehicle |
| `0x4EFAAA8B00E43911` | ptr, h | i | vehicle |
| `0x4FB74118B6329EAD` | h | - | vehicle |
| `0x500B1E24F3ADC6D1` | h | - | vehicle |
| `0x505F442D9B201ACE` | h | - | vehicle |
| `0x50C39669FE3B360B` | ptr, b | i | vehicle |
| `0x50F5DDF10038C824` | h | - | vehicle |
| `0x521CC3260FDCB250` | h, ?, f, i | i | vehicle |
| `0x5223E33416987939` | h | - | vehicle |
| `0x527947B6825C609A` | h | - | vehicle |
| `0x52D6F505B13A14A4` | h | - | vehicle |
| `0x5339989DC27B1523` | h | i | vehicle |
| `0x53DA7F430ADB8710` | ptr, i | i | vehicle |
| `0x5500241FDEFFE663` | h | - | vehicle |
| `0x558F3B7015323155` | ptr, i | - | vehicle |
| `0x56FE0B2B53CD3EE7` | h | i | vehicle |
| `0x57CD9BE02CC675FC` | ptr, i, h | i | vehicle |
| `0x57CE93EFA49B9295` | ptr, i | i | vehicle |
| `0x584E70EE794A16F5` | ptr, i, i | i | vehicle |
| `0x5860304CCB943C5F` | h | - | vehicle |
| `0x58ECF63BF0556EC8` | h, ?, ?, f | - | vehicle |
| `0x58ED5B3D7759DB80` | h | - | vehicle |
| `0x5960D85E51D7D4E1` | h | - | vehicle |
| `0x59D18972BBE09530` | h | i | vehicle |
| `0x59FFCC19B9968A8C` | ptr, h | i | vehicle |
| `0x5A42A88C8E7AD8BB` | h | - | vehicle |
| `0x5A8ADE4B0F7A70F5` | h | - | vehicle |
| `0x5B66B36A0DF963D0` | ptr, h | i | vehicle |
| `0x5C24185C34EB3087` | h | i | vehicle |
| `0x5C2CB31B3FF34ADB` | h | ent | vehicle |
| `0x5C5835CC943D0D9B` | h, ?, ptr, i | - | vehicle |
| `0x5CFF2D77BF7C43F5` | h | - | vehicle |
| `0x5D3957FD8E8CFC2D` | ent, i | f | vehicle |
| `0x5E7295BC62A9C0D7` | h | - | vehicle |
| `0x5EB85DCA9490F214` | h | f | vehicle |
| `0x610E49FFC0081A6C` | ptr, ptr, i, i, h | i | vehicle |
| `0x62DA3479F92C2A34` | ptr, i, i, i, i | - | vehicle |
| `0x6333D8C15BF7E81A` | h | - | vehicle |
| `0x6377BDA09140EF83` | h | - | vehicle |
| `0x644F42ECD6C19481` | h | - | vehicle |
| `0x6462C1BE6BD5B700` | ptr, ptr, ent | - | vehicle |
| `0x653CCE72EB25BF95` | ptr, ptr, i | - | vehicle |
| `0x655B8E304F96F85F` | ptr, h | - | vehicle |
| `0x664FF060F67AC7ED` | ptr, b, i | - | vehicle |
| `0x67EC1C807B7699DB` | h | f | vehicle |
| `0x6835F9ADE2D4DF71` | h, ?, f, ?, f | - | vehicle |
| `0x68495DFA15517D68` | ptr, i | i | vehicle |
| `0x68AB1A770D784686` | h | - | vehicle |
| `0x68F80E1C8592CDC2` | h | - | vehicle |
| `0x6926DC255AACE5BE` | h | i | vehicle |
| `0x6A8A4B809BEC56D9` | ptr, i | i | vehicle |
| `0x6A9862855B3B2CB4` | h | - | vehicle |
| `0x6DE1B7DFF88BCCBE` | h | - | vehicle |
| `0x6DE2136BE44ECB8C` | h | - | vehicle |
| `0x6FA839AEDCE7E1F0` | h | - | vehicle |
| `0x709FD3E754324D2A` | ptr, h | i | vehicle |
| `0x70D3D70B236C0F6B` | h | - | vehicle |
| `0x70F28D9770A7C5A7` | ptr, ent | i | vehicle |
| `0x71BAF6DA5F71A88F` | h | i | vehicle |
| `0x7279FD16F3057A70` | h | i | vehicle |
| `0x72BB4D8B509D51E6` | h | - | vehicle |
| `0x73F8039A431D57CB` | h | vec | vehicle |
| `0x745232A5EAF4CDBF` | h | i | vehicle |
| `0x7467DC6EF5A16C74` | ent, i | - | vehicle |
| `0x76FFD428E41FDC9E` | ptr, i | - | vehicle |
| `0x78981250A8645F75` | h | f | vehicle |
| `0x78E472443269B83F` | h, ?, ?, i, i | i | vehicle |
| `0x78EDA3613BACC1C1` | h | - | vehicle |
| `0x78F783259F24AAFF` | h | i | vehicle |
| `0x7AF79158288C46A1` | h | - | vehicle |
| `0x7EB0DE33FDE2E64E` | h | - | vehicle |
| `0x7ED12AA35AEFA0C9` | h | i | vehicle |
| `0x7F915646B0FA53CA` | h | - | vehicle |
| `0x80354D9FD1E3C19F` | h, ?, ?, ptr, ptr, vec, i, i, i, i | i | vehicle |
| `0x813BB26FB97959B2` | h | - | vehicle |
| `0x81CF99FFBB51FFFD` | h | i | vehicle |
| `0x82C5FC3BCF4C3D2F` | ptr, i | - | vehicle |
| `0x83F2E001054E1B01` | h | - | vehicle |
| `0x8472E3D7B337BF50` | ptr, i | - | vehicle |
| `0x84DF289BC5755C43` | h | i | vehicle |
| `0x86E980AF00D63A34` | h | vec | vehicle |
| `0x878AF648126F5AA0` | ptr, b | - | vehicle |
| `0x8869149D210074DD` | h | i | vehicle |
| `0x88EA2F09E464074E` | ptr, ptr, ptr, ptr, i | - | vehicle |
| `0x88F0FDBEF5048BA8` | ptr, h | i | vehicle |
| `0x890F22D957C86D4B` | h | i | vehicle |
| `0x8935AEE02C9B7EE4` | ent, i | - | vehicle |
| `0x898283EB3310D61C` | h | i | vehicle |
| `0x8BA5CC8DCA89ED52` | h | i | vehicle |
| `0x8C17104C8C667C32` | h | i | vehicle |
| `0x8C2CE1A84EECE381` | h | - | vehicle |
| `0x8C34ACCDBCC0A7F5` | h | - | vehicle |
| `0x8C3B1C2AAB1A95DF` | h | i | vehicle |
| `0x8D383C0A47FA2ECC` | h, ?, i, ptr, i | i | vehicle |
| `0x8E7C399BC0AADA18` | h | - | vehicle |
| `0x8E837F46F857E020` | h | - | vehicle |
| `0x8EA42ED715E314E3` | h | i | vehicle |
| `0x8F65275C99A73674` | ptr, i, i, i | i | vehicle |
| `0x8FED2AE3D1F94C3E` | h | - | vehicle |
| `0x900563B76B45FEF7` | ptr, ptr, f | - | vehicle |
| `0x9069370E191C5863` | h | - | vehicle |
| `0x91076E7ED67819C1` | h | - | vehicle |
| `0x916477ADD9DAFE41` | h | - | vehicle |
| `0x91C3DD274DB23C2B` | ent | i | vehicle |
| `0x9226881282A84EA0` | h | i | vehicle |
| `0x925CCED065F1D275` | h | i | vehicle |
| `0x930F936E10AE013E` | h | i | vehicle |
| `0x93C629215C54A852` | ptr, ptr, i | f | vehicle |
| `0x93E605BB2CA1AE3F` | h | i | vehicle |
| `0x948B0AEE2B0AB789` | h | - | vehicle |
| `0x967A55034874451C` | ptr, i | - | vehicle |
| `0x96E1A749575028DD` | h | - | vehicle |
| `0x973D9118C2C1C3D6` | h | i | vehicle |
| `0x97A19F4DC914609B` | h | i | vehicle |
| `0x9816D9FFE7914407` | h | - | vehicle |
| `0x98DD4F2C716723DD` | ptr, i | i | vehicle |
| `0x996762451A138FFA` | h, ?, ptr, h | i | vehicle |
| `0x9A558B3E4F762C70` | h | - | vehicle |
| `0x9BC489587F2FAA6A` | h, ?, f, i | - | vehicle |
| `0x9BF5426069120B2A` | h | - | vehicle |
| `0x9C072E35609D58C4` | ptr, ptr, i | - | vehicle |
| `0x9C19A5E2E977D6C3` | h | i | vehicle |
| `0x9CC6DDA5C7E2C82E` | h | - | vehicle |
| `0x9CF6E8769F46145F` | h | - | vehicle |
| `0x9D6986B2C94D16FD` | h | - | vehicle |
| `0x9EBFC4FFDE6EFF9F` | h | - | vehicle |
| `0x9F9B421BBF06A4A4` | h | - | vehicle |
| `0x9FD6C1648663E139` | h | - | vehicle |
| `0xA10B60B3B7652E54` | h | i | vehicle |
| `0xA329CEFA3BB3FA7B` | h, ?, i | i | vehicle |
| `0xA3C873D702F76FFD` | ent, i | i | vehicle |
| `0xA3F8F2105652CAD0` | ptr, ptr, ent | - | vehicle |
| `0xA427E8865CE9C046` | ptr, i | i | vehicle |
| `0xA484B343073ABC02` | ptr, i | i | vehicle |
| `0xA5D62948F380AB65` | h | i | vehicle |
| `0xA7C0B864E78AE16B` | ptr, i | i | vehicle |
| `0xA81D93C14400F82A` | h | i | vehicle |
| `0xA8495F4E84092CC4` | ptr, ptr, f | - | vehicle |
| `0xAACEC5D9D51B3526` | ptr, ptr, i | i | vehicle |
| `0xAB5BBB5919FF09E0` | h | i | vehicle |
| `0xAC1459FCF4E74606` | h | i | vehicle |
| `0xAC7E989CA0303B7A` | h | i | vehicle |
| `0xAD3F87AD7F34AACB` | h | i | vehicle |
| `0xADD7AE02C8476ACD` | h | i | vehicle |
| `0xADDC96400AE6FA7A` | ptr, i | i | vehicle |
| `0xAE0CB4A1F40EDF81` | h | i | vehicle |
| `0xAE27153E35C785F7` | h | - | vehicle |
| `0xAE754FE0CAE78C11` | h | i | vehicle |
| `0xAFF59058E3078CB7` | h | - | vehicle |
| `0xB012E921F1238E28` | h | i | vehicle |
| `0xB15D6906AA057EBD` | h | - | vehicle |
| `0xB2CAE6886EA68034` | h | f | vehicle |
| `0xB3396977EDBC959E` | h, ?, f | - | vehicle |
| `0xB43C52820BB931FC` | ptr, i, ptr, i | - | vehicle |
| `0xB4856771BA4C94BC` | ptr, i | - | vehicle |
| `0xB485741871C710D6` | ptr, i | - | vehicle |
| `0xB5F440FBEDEBC47E` | h | i | vehicle |
| `0xB678156C2721AF31` | h | - | vehicle |
| `0xB720A727ED600671` | ptr, i | - | vehicle |
| `0xB9874E62FB539C94` | h | i | vehicle |
| `0xB9A521A73F697B8F` | h | - | vehicle |
| `0xBB8CF52675D3F118` | h | - | vehicle |
| `0xBBCAC00C33D6CC3C` | h | i | vehicle |
| `0xBBCCC7479BF59946` | ptr, i | i | vehicle |
| `0xBC6DD5B70B37AD93` | h | - | vehicle |
| `0xBC6E96708F707FD3` | h | - | vehicle |
| `0xBC956B2BF73179A5` | ent | i | vehicle |
| `0xBE0F39BFDF49C015` | h | i | vehicle |
| `0xBEDBDBFD91A69E2E` | ptr, i | i | vehicle |
| `0xBEF170AE2373F20A` | ptr, i | - | vehicle |
| `0xBF3072E0CFFAE89E` | h | i | vehicle |
| `0xBF38FE57EEE3BFBE` | h | f | vehicle |
| `0xBF64780B15DB456B` | h | - | vehicle |
| `0xBF689561B112C108` | h | i | vehicle |
| `0xC049EED3DA515380` | ptr, i | - | vehicle |
| `0xC08ADF8833F50C7F` | h | i | vehicle |
| `0xC0BACCE30B51C3D2` | h | - | vehicle |
| `0xC0D92276715AAD62` | h | i | vehicle |
| `0xC1414CDE12049AED` | ptr, i | - | vehicle |
| `0xC148E39994ED217E` | ptr, i | - | vehicle |
| `0xC16C62D9131B10A7` | ent | - | vehicle |
| `0xC25D404CF77FA2CD` | h | i | vehicle |
| `0xC26C7E69CF94CBB1` | ptr, h | f | vehicle |
| `0xC2CD1FDE5F355294` | ptr, i | - | vehicle |
| `0xC353F42F8DF7CA46` | ptr, i, ?, h | i | vehicle |
| `0xC38B72A5450365B5` | h | - | vehicle |
| `0xC5764EFA71F1EF0D` | h | i | vehicle |
| `0xC5C952003FAF24C7` | h, ?, i | - | vehicle |
| `0xC602C2023F669712` | ptr, i | - | vehicle |
| `0xC678A20EF67E4205` | h | i | vehicle |
| `0xC75AFFF3EE78692B` | h | - | vehicle |
| `0xC9FF06A12F33D1D1` | h | i | vehicle |
| `0xCA41C9B9C49CCCF3` | ptr, i | i | vehicle |
| `0xCAC92F6C14265773` | h, ?, f, ptr, i, ptr, h | - | vehicle |
| `0xCB47A028930DA6E8` | h | - | vehicle |
| `0xCB8C91AA3CBCB939` | ptr, ptr, i, i, i, i | i | vehicle |
| `0xCC7409CF0061A380` | h | - | vehicle |
| `0xCC9674C536710C5C` | h | i | vehicle |
| `0xCD28527820488E8B` | ptr, ptr, f | vec | vehicle |
| `0xCD4EDA6803090AFB` | h | - | vehicle |
| `0xCF75935A65004674` | h | i | vehicle |
| `0xCF82A1E0E40A9013` | ptr, h | - | vehicle |
| `0xCF9B81F4F8A39054` | h | i | vehicle |
| `0xCFA33217B89C90E4` | h | - | vehicle |
| `0xCFC712C3B62452DB` | h | - | vehicle |
| `0xD00BBC05BA38C563` | h | - | vehicle |
| `0xD05CADA973CF184D` | h | - | vehicle |
| `0xD17899AA468EB30F` | h | - | vehicle |
| `0xD19125F05C349A7D` | h | - | vehicle |
| `0xD27A4E61E75152D3` | h | - | vehicle |
| `0xD377B03B40FA2AC5` | h | - | vehicle |
| `0xD4FAA52DC6CF1944` | ptr, i | - | vehicle |
| `0xD5388D88F2465FEB` | h | i | vehicle |
| `0xD54B365970D5FA20` | h | - | vehicle |
| `0xD5BE0FA996E3E704` | h, ?, f, f, ?, f | - | vehicle |
| `0xD6AEBF3B054E328C` | ptr, i | i | vehicle |
| `0xD6D72999D007EBF0` | h | - | vehicle |
| `0xD8BAC4EDE0891D4C` | ptr, ent | i | vehicle |
| `0xD918A29DFF970F1C` | h | - | vehicle |
| `0xD9BCAEDBF52DD574` | h | i | vehicle |
| `0xDA34BB10F77B476C` | ptr, ptr, i | i | vehicle |
| `0xDC187D6CAD049810` | h | - | vehicle |
| `0xDC8C912209CD9763` | ent | - | vehicle |
| `0xDC95BE71AF6F1D75` | ptr, i | - | vehicle |
| `0xDCB62106D19F9F6E` | h | - | vehicle |
| `0xDE48D6CE4243AB4E` | h | i | vehicle |
| `0xDF8574FFC713A109` | h | - | vehicle |
| `0xDFE5F354C7FB0E05` | h | i | vehicle |
| `0xE05F82BA56E21D23` | ent, i | i | vehicle |
| `0xE0650B81A99AC517` | h | - | vehicle |
| `0xE269CCAD7058F5EE` | h | - | vehicle |
| `0xE309996C4B25D9CB` | h | i | vehicle |
| `0xE395CAB147DE2867` | h | - | vehicle |
| `0xE3CE3A8A20411C7B` | h | i | vehicle |
| `0xE3D22B2FE484F784` | h | i | vehicle |
| `0xE45695FB6E92CCDA` | h | - | vehicle |
| `0xE63049942B4F0B55` | h | - | vehicle |
| `0xE6BEECFBD2FD1986` | ptr, i | i | vehicle |
| `0xE79FE3E332369F3B` | h | - | vehicle |
| `0xE7AB508CEB716DB9` | h | - | vehicle |
| `0xE7F3E8D743D569FC` | ptr, i | - | vehicle |
| `0xE88BDD93351703EB` | h | i | vehicle |
| `0xE8A7CD184204D724` | ent, i | i | vehicle |
| `0xE8F471CCECC1DDA3` | h | - | vehicle |
| `0xE92A63AAFC1B8176` | ptr, i | - | vehicle |
| `0xE998671F8936516F` | ptr, i | - | vehicle |
| `0xE9DBC6AEE3CA9477` | h | - | vehicle |
| `0xEA1B663679B66ED1` | h | i | vehicle |
| `0xEA900015AEBAFFA7` | ptr, ptr, i | - | vehicle |
| `0xEB7B262E17C63AED` | h | - | vehicle |
| `0xEC73002D7CE1E4F7` | h | i | vehicle |
| `0xECA8AB6AC51AEF1F` | h | - | vehicle |
| `0xECAB6CD21D966CC2` | h | i | vehicle |
| `0xED16F67F17EC96DA` | h | i | vehicle |
| `0xEDDAD55304277265` | h | - | vehicle |
| `0xEDF4BCCE7422ED10` | h | - | vehicle |
| `0xEE180F2C60D99935` | h | - | vehicle |
| `0xEE98B7EB81B808CC` | ptr, h | i | vehicle |
| `0xEEDDB7D504899937` | ptr, i, i | - | vehicle |
| `0xEF04CB3267A60B06` | ptr, h | - | vehicle |
| `0xEF7185CF3B34C7C6` | ptr, ptr, i | - | vehicle |
| `0xEF7E0783BE5A240B` | h | f | vehicle |
| `0xF01696A418381024` | h | - | vehicle |
| `0xF0A78BF97A818BD1` | h | - | vehicle |
| `0xF1249BCCAA424A1E` | h | i | vehicle |
| `0xF226BDE7A9A50C8F` | ptr, ptr, f | - | vehicle |
| `0xF26BBB12D65832CF` | h | i | vehicle |
| `0xF29380B47E3A6801` | h | i | vehicle |
| `0xF43518F1377A2AB1` | h | i | vehicle |
| `0xF4450B5400C2BB2D` | h | - | vehicle |
| `0xF48DDC9DEA4ABEAA` | h | - | vehicle |
| `0xF4B208C4B724634B` | h | f | vehicle |
| `0xF634C00BC3BB6355` | h | - | vehicle |
| `0xF6A70862450D627C` | h | i | vehicle |
| `0xF6EEA69D3C3FC26A` | ptr, h | i | vehicle |
| `0xF8E8A410C61F68B1` | ent | - | vehicle |
| `0xF93F240A8AF21800` | ptr, i | - | vehicle |
| `0xF99B968CFED35C94` | ptr, i | i | vehicle |
| `0xFA91C563F03ADBB8` | h, ?, i | - | vehicle |
| `0xFBA93D8672D24441` | h | i | vehicle |
| `0xFC851E041F21E0DA` | ptr, ent | i | vehicle |
| `0xFC9DAA97C5BAA3B1` | h | i | vehicle |
| `0xFCF65A8A1F781AF0` | h | f | vehicle |
| `0xFD4934121AAD0D2C` | h | - | vehicle |
| `0xFD87F42BFDE69021` | ptr, i | - | vehicle |
| `0xFDD11D31045E5532` | ptr, i | - | vehicle |
| `0xFDE11307F8943145` | h | vec | vehicle |
| `0xFED1D54B28B0B6C3` | ptr, ptr, i | - | vehicle |
| `0xFF04DAC2F12D72B5` | ptr, i, i, ?, i | - | vehicle |
| `0x00C44276B5567FED` | ptr, i | i | weapon |
| `0x0333B71EC5ECD7C7` | h | i | weapon |
| `0x038E89DC55611D55` | ent, i, i, i, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, ?, vec | i | weapon |
| `0x03ED278E087DC09F` | ptr, ptr, i | - | weapon |
| `0x040A2DCCD0A3E2E6` | h | - | weapon |
| `0x053DFCF9204C3328` | h | i | weapon |
| `0x054A6C54798FC8A8` | ptr, i, vec | i | weapon |
| `0x05A39E4AC2EB3F37` | ptr, i | i | weapon |
| `0x060375BA5678B755` | h | - | weapon |
| `0x08D576189DCC9F68` | ptr, i | i | weapon |
| `0x0C0E746EFC703F7D` | h | i | weapon |
| `0x0D3B02C0A1B2C9A8` | ptr, h | i | weapon |
| `0x0D3F1ADC72DBF7CB` | ptr, i | - | weapon |
| `0x0D4F891477B49152` | h | i | weapon |
| `0x0F57373710CB6546` | h | i | weapon |
| `0x0F729B8EE9DD1766` | ptr, i | - | weapon |
| `0x11C1D3EABE30EAC3` | h | i | weapon |
| `0x142630B569C4048E` | h | i | weapon |
| `0x15E60C8CAACBDB32` | h | i | weapon |
| `0x19C74A0B460288D6` | h | i | weapon |
| `0x1A2EA62463046E17` | h | f | weapon |
| `0x1BBE0783347BF462` | h | i | weapon |
| `0x1BBEF7CF5A536B85` | h | i | weapon |
| `0x1CA2A6463CAA602A` | ptr, ptr, i | - | weapon |
| `0x1DAF9AF03C1C9880` | ent, ent | - | weapon |
| `0x1DE879FD25AF2169` | ptr, i | - | weapon |
| `0x1FC35DBBC3E4B1EF` | ptr, h | i | weapon |
| `0x214E627E7B9B21F8` | h | - | weapon |
| `0x23E46AC6F4B2895F` | h | i | weapon |
| `0x265C17461535BA26` | h | i | weapon |
| `0x27D6B757C9F687D8` | h | i | weapon |
| `0x28615A54F6695440` | ptr, h | i | weapon |
| `0x293DE5FCF74F740B` | ptr, ptr, i, i | - | weapon |
| `0x296D6A052E6AD739` | h | - | weapon |
| `0x2A22DD533106013E` | ent, i | - | weapon |
| `0x2C0B666F97C78603` | h | - | weapon |
| `0x2DC925CBECF754D5` | h | - | weapon |
| `0x2E10519A07E5E22B` | ptr, i | i | weapon |
| `0x2E5EA8FE0EB8929E` | ptr, i | - | weapon |
| `0x2EFDEBB5CEDC5AA1` | ptr, h, ?, i, f, i, ptr, i | - | weapon |
| `0x30B517F0D9A361B2` | h | - | weapon |
| `0x31A680B23ADA811A` | ptr, h | i | weapon |
| `0x34F5EF7DD059B814` | h | i | weapon |
| `0x3785B81DE362C478` | h | i | weapon |
| `0x38FC5EA0A8D3624D` | h | - | weapon |
| `0x395269F19E3F424E` | h | - | weapon |
| `0x3A20BEF482A4EB87` | h, ?, ?, vec | - | weapon |
| `0x3A5FF20611E0852E` | ptr, i | - | weapon |
| `0x3A790A69AA5B1055` | h | - | weapon |
| `0x3BCD389ECE902BE9` | h | i | weapon |
| `0x3C83482294263CEA` | ptr, ptr, i | - | weapon |
| `0x424FA48F4E6D5D82` | h | - | weapon |
| `0x42687BA33EC86A16` | ptr, ptr, i | - | weapon |
| `0x432C7F795B63E048` | ptr, i, i | i | weapon |
| `0x43ACC5F135472E82` | h | - | weapon |
| `0x454346F206AFD13A` | ent | f | weapon |
| `0x458EBEB961382E0A` | ptr, ent | - | weapon |
| `0x45E4187C92A06196` | h | - | weapon |
| `0x46C772BF4E1AA13F` | ptr, i | i | weapon |
| `0x48D47A74CAE28E47` | h | i | weapon |
| `0x48F4E68CB83A49BF` | h, ?, i, i | - | weapon |
| `0x4BE4B4294A8DD724` | h | - | weapon |
| `0x4D0BFDB9EB2EF3F4` | h | i | weapon |
| `0x4DD86ACDC0807F1A` | h | i | weapon |
| `0x4F7A7C3A9D5F296E` | h | i | weapon |
| `0x53E6C6D4AD58F0D5` | h | i | weapon |
| `0x540105F37D54FE21` | ptr, h | - | weapon |
| `0x568293CB26F4DBBC` | h | f | weapon |
| `0x5716968D2FBDBE38` | ptr, i | i | weapon |
| `0x5733B712B1BCAFC1` | h | - | weapon |
| `0x582304C39FD40485` | ptr, h | i | weapon |
| `0x5908565E92A7BEBF` | h | - | weapon |
| `0x5A8349804CB73DEB` | ptr, i, ptr, i | i | weapon |
| `0x5ABD65B978E27958` | h | i | weapon |
| `0x5B5F6F49EEC1A08B` | h | - | weapon |
| `0x5E4F8A54789BD137` | ptr, i | i | weapon |
| `0x5E846A0948D8F87E` | h | - | weapon |
| `0x5EFC49F088F38578` | h | i | weapon |
| `0x5FADB2F0AE3EEE7D` | h, ?, ?, vec | - | weapon |
| `0x61DE3301D84733A6` | ptr, i | i | weapon |
| `0x62B352DAB29E44CC` | h | i | weapon |
| `0x62D7F2A8EC299D67` | h, ?, ?, i, i, ?, i, i, ptr, i | i | weapon |
| `0x63A4C87D28A78ABD` | h | - | weapon |
| `0x63D7BB8E3FF9C42E` | h | - | weapon |
| `0x6412EED4713A26E5` | h | i | weapon |
| `0x6A1E5D2F30F2398B` | ptr, i | i | weapon |
| `0x6CAF7C79B4758F44` | ptr, ptr, i | - | weapon |
| `0x6D506409F43F5177` | ptr, h | - | weapon |
| `0x6DB0EED6AECC307E` | h | i | weapon |
| `0x6E0415B22141DB98` | h | - | weapon |
| `0x6EDBDCC629CCFFFE` | h | i | weapon |
| `0x71442C4A7E303719` | ptr, h | i | weapon |
| `0x72B6A7519D066200` | ptr, ptr, i | - | weapon |
| `0x73F81ED2B2C0D074` | h | - | weapon |
| `0x74747C1F19CCFE39` | h | - | weapon |
| `0x765B9BD2CFF1E0E3` | ptr, h | - | weapon |
| `0x78CF3C612952D30F` | ptr, ptr, i, i, i | - | weapon |
| `0x790B3ACEB11C5D0E` | h | - | weapon |
| `0x7ADC4412C0653115` | h | i | weapon |
| `0x7C576EEA9CAD3220` | ptr, i, i | - | weapon |
| `0x7D3B78487CB9A23B` | ptr, h | - | weapon |
| `0x7DA0B9A687078D28` | h | i | weapon |
| `0x7F9AA9034D23A7FB` | ent, i | i | weapon |
| `0x8110F5FB7875F2D7` | h | - | weapon |
| `0x842F0FB46148CDC9` | h | i | weapon |
| `0x8534B36C6846E0EF` | ptr, i | i | weapon |
| `0x85C1827BF34DD7A0` | h | - | weapon |
| `0x86E1DE5EAF482B6F` | h | i | weapon |
| `0x8BA6C1B45C849525` | h | i | weapon |
| `0x8BA8C1C246006184` | h, ?, i, ptr, i | i | weapon |
| `0x8D486C72956C89A0` | ptr, h | - | weapon |
| `0x8E1A2837A38068D9` | ptr, b | i | weapon |
| `0x9149E478C9BDF1F4` | h | i | weapon |
| `0x91C88489A4B3C205` | h, ?, i | - | weapon |
| `0x925DAE1ED40BB5A1` | h | - | weapon |
| `0x93987664031AED3F` | h | - | weapon |
| `0x95B2FC8B4221753B` | ptr, i | - | weapon |
| `0x969E32AABA75C352` | ptr, i, i, ptr, ptr, ent | i | weapon |
| `0x99F2649F4A35382E` | h | ent | weapon |
| `0x9A7476CB0B95515E` | h | i | weapon |
| `0x9AC287AEF48E7994` | h | i | weapon |
| `0x9CC1940246AC4957` | h, ?, f, i, i | i | weapon |
| `0x9F6BE602193BA61B` | ptr, i, i, ptr, ent | - | weapon |
| `0xA190A50FF5C54423` | h | i | weapon |
| `0xA1A61CD4B04C12D2` | h | i | weapon |
| `0xA1EA197B49682366` | h | - | weapon |
| `0xA1ECCE88F4CC110F` | h | - | weapon |
| `0xA1F27C0D57E673AA` | ptr, i, b | - | weapon |
| `0xA22ED4904073E43C` | ptr, i | - | weapon |
| `0xA2E21E7BB392A436` | h | i | weapon |
| `0xA35FFAE3A19190C1` | h | f | weapon |
| `0xA3A19F618E10F58D` | h | i | weapon |
| `0xA7FDE5C56C8ECF4A` | ptr, h | - | weapon |
| `0xA8D6909BDF987ECD` | h | i | weapon |
| `0xABADDE9E489FCD2A` | h | - | weapon |
| `0xABC5EDE96572F653` | ent | i | weapon |
| `0xAD1D7BF5EC838174` | h | - | weapon |
| `0xADC134C21B0AB75D` | ptr, i | - | weapon |
| `0xADC73992A7F4D4D9` | h | i | weapon |
| `0xAF1BDB6B235E0019` | h | i | weapon |
| `0xAFA6B4522B4C26F0` | h | i | weapon |
| `0xB01C41F816321FF0` | h | - | weapon |
| `0xB055034BCD00FCF6` | h | - | weapon |
| `0xB256518B77DAB261` | h | - | weapon |
| `0xB3B3ABAD40F11A62` | ptr, i, h | - | weapon |
| `0xB4FE99E6417FB9C0` | ptr, i | i | weapon |
| `0xB6A97E8EE814A32A` | h | i | weapon |
| `0xB6BD7F776A5B4AEC` | ptr, ptr, i | - | weapon |
| `0xB7D41A12927A624F` | h | - | weapon |
| `0xB83C8C83636098C5` | h | i | weapon |
| `0xB8F41C8FCC445A9F` | h | i | weapon |
| `0xBB37C9E0E033A2A5` | h | i | weapon |
| `0xBC36B10812F5D5B8` | ptr, i, i, i | i | weapon |
| `0xBC8E9CF06B508AA4` | h | i | weapon |
| `0xBF05E2EF908F9B47` | h | - | weapon |
| `0xBFCFFA7EB291CB6F` | h | i | weapon |
| `0xC09B62A1DA9B69FB` | h | - | weapon |
| `0xC0BFA362BBC41735` | h | i | weapon |
| `0xC1250C5A07910E4B` | h | i | weapon |
| `0xC1E34A625065B4E0` | h | - | weapon |
| `0xC324BB1B5ACEEFBB` | ptr, i, h | - | weapon |
| `0xC42EE9A73E81C1EC` | h | - | weapon |
| `0xC4502554656C40E2` | h | i | weapon |
| `0xC6F47CEF4B193234` | h | i | weapon |
| `0xC76FC0DF746C020C` | h | i | weapon |
| `0xCA5E5AA9990D1B5D` | ptr, i, i, h | - | weapon |
| `0xCAFAF0FE05C5742D` | h | i | weapon |
| `0xCE1480EC0FB9D9B8` | ptr, i, i, i, h | i | weapon |
| `0xCF71285B5BAF0D63` | h | i | weapon |
| `0xCF9EA4775A01F6EF` | ptr, i | i | weapon |
| `0xCFE5547D536660B1` | h | i | weapon |
| `0xCFF9370180BA74AB` | ptr, h | - | weapon |
| `0xD1DAA875D0BA4118` | h | i | weapon |
| `0xD46FFD61197283D9` | h, ?, f | i | weapon |
| `0xD6634C05C27530A1` | h | i | weapon |
| `0xD66CDDD3B29DCF00` | ptr, i, ?, ?, ?, i, i, i | - | weapon |
| `0xD682BA28A7788719` | ent, i | i | weapon |
| `0xD86113579EC79365` | h, ?, i, b | - | weapon |
| `0xD914996C71387FF6` | h | - | weapon |
| `0xD9CB15D99D119658` | h | i | weapon |
| `0xD9E372B0B61F3C45` | h | - | weapon |
| `0xD9EA41BA8BC5573A` | ptr, i | - | weapon |
| `0xD9EAEE483BF333D0` | h | - | weapon |
| `0xDC355DE13BB7DFB8` | h | i | weapon |
| `0xDC541B712B2C9D03` | h | - | weapon |
| `0xDCA728E5A6798C28` | h | i | weapon |
| `0xE099B0504524EC04` | h | i | weapon |
| `0xE4F7CE1717B715B2` | ptr, i | i | weapon |
| `0xE57D5A7C8314EA1C` | ent, ?, i, i, i | - | weapon |
| `0xE5FF2A5FBF08962C` | ptr, i | i | weapon |
| `0xE7B4FE10ADC1E3B8` | h | - | weapon |
| `0xE9287C410F231E23` | h, ?, f, h | i | weapon |
| `0xEA6BBD45D8A1E164` | ptr, h | i | weapon |
| `0xEAB275276BE6456D` | h | - | weapon |
| `0xEF59D745E01C1081` | ptr, i | - | weapon |
| `0xF0959BCF3DE80019` | ptr, h | - | weapon |
| `0xF136C94E1547734E` | h | i | weapon |
| `0xF1D3C794F879B039` | h, ?, i | - | weapon |
| `0xF2E464A4CC623307` | ptr, i | - | weapon |
| `0xF3A2846480287202` | h | vec | weapon |
| `0xF3EC1BE581569450` | h, ?, i | - | weapon |
| `0xF55FE44ED5868091` | h | - | weapon |
| `0xFABC43C22287F902` | h | i | weapon |
| `0xFB6559CAAF4BB56B` | h | i | weapon |
| `0xFC24FC11F934CD75` | h | i | weapon |
| `0xFD99EB6F2171EFEA` | h, ?, f | - | weapon |
| `0xFE41ADD8B7FECF66` | ptr, h | i | weapon |
| `0xFE4F0AC3A113154B` | h | i | weapon |
| `0xFE84299D7CB33EB1` | h | i | weapon |
| `0xFEF0D2BC94A9ADF9` | ent | i | weapon |
| `0xFF3177629E5EACA0` | ptr, i | i | weapon |
