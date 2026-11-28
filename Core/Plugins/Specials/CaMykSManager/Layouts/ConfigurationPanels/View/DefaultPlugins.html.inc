<?php
/**
 * @brief CaMykSManager plugin, configuration panel, view plugins section sublayout.
 * @details Plugin / Special layout
 * @author CaMykS Team <camyks.contact@gmail.com>
 * @version 1.0pre2
 * @date Creation: Sep 2020
 * @date Modification: Nov 2026
 * @copyright 2020 - 2026 CaMykS Team
 * @note This program is distributed as is - WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 */
global $CaMykS;

$roles = array('AdminLogin', 'AdminControlPanel', 'AdminFileManager', 'NotificationSender', 'Captcha', 'SpamFilter');
?>
<h3 class="title3">
    <?= $this->get_locale('Configuration_DefaultPluginsSettings'); ?>
</h3>
<div class="formBlock">
    <?php foreach ($roles as $role) : ?>
        <?php $pluginValue = $CaMykS->get_configValue('DefaultPlugin_'.$role, ''); ?>
        <div class="formElement">
            <div class="formLabel">
                <?= $this->get_locale('Configuration_DefaultPlugin_'.$role, $role); ?>
            </div>
            <?php if ($pluginValue == '') : ?>
                <div class="formNoValue">
                    <?= $this->get_locale('None'); ?>
                </div>
            <?php else : ?>
                <div class="formValue">
                    <?= $pluginValue; ?>
                </div>
            <?php endif; ?>
        </div>
    <?php endforeach; ?>
</div>
