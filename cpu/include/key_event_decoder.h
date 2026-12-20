/* key_event_decoder.h - Unit 200 Batch 1 Phase A
 * Auto-generated from 13 .c files.
 * Do not edit manually.
 */

#ifndef __UNIT200_KEY_EVENT_DECODER__
#define __UNIT200_KEY_EVENT_DECODER__

cls_105b5410 * key_event_decoder_new(cls_105b5410 *param_1);
void key_event_decoder_delete(cls_105b5410 *param_1,uint param_2);
void key_event_decoder_copy_record(int param_1,int param_2);
int key_event_decoder_get_record(int param_1);
uint32_t key_event_decoder_is_pressed(cls_105b5410 *param_1,int param_2);
void key_event_decoder_is_released(cls_105b5410 *param_1,int param_2);
bool key_event_decoder_is_newly_pressed(cls_105b5410 *param_1,int param_2);
uint key_event_decoder_is_newly_released(cls_105b5410 *param_1,int param_2);
bool key_event_decoder_poll_dial_change(cls_105b5410 *param_1,int param_2);
int key_event_decoder_get_dial_index(cls_105b5410 *param_1,uint32_t param_2);
uint32_t key_event_decoder_find_active_dir(cls_105b5410 *param_1);
int key_event_decoder_poll_released_dir(cls_105b5410 *param_1);
uint32_t key_event_decoder_is_changed_and_pressed(int param_1,int param_2);

#endif /* __UNIT200_KEY_EVENT_DECODER__ */
