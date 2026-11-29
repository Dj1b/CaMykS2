<?php
/**
 * @brief CaMykSAdminLogin plugin, 2FA confirmation layout.
 * @details Plugin / Utility layout
 * @author CaMykS Team <camyks.contact@gmail.com>
 * @version 1.0pre0
 * @date Creation: Nov 2026
 * @date Modification: Nov 2026
 * @copyright 2026 CaMykS Team
 * @note This program is distributed as is - WITHOUT ANY WARRANTY;
 * without even the implied warranty of MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.
 */
?>
<div class="loginFrame">
    <div class="title">
        <?= $this->get_locale('2FA_Title'); ?>
    </div>

    <div class="content">
        <?= $this->get_locale('2FA_Content'); ?>
    </div>

    <?php if ($this->has_message()) : ?>
        <div class="interface<?= ucfirst($this->get_messageType()); ?>" style="margin: 16px 0;">
            <?= $this->get_message(); ?>
        </div>
    <?php endif; ?>

    <?php $this->loginForm->display_header(); ?>
    <?php $this->loginForm->display_hiddens(); ?>

    <div class="input">
        <?php $this->loginForm->display_textInput(array(
            'name'          => 'admin2FACode',
            'placeholder'   => $this->get_locale('2FA_Code'),
            'autofocus'     => 'autofocus',
            'autocomplete'  => 'one-time-code',
            'maxlength'     => 8,
        )); ?>
    </div>

    <?php $this->loginForm->display_footer(); ?>

    <div class="buttons">
        <?php $this->theme->display_button(array(
            'Title' => $this->get_locale('2FA_Confirm'),
            'Link'  => $this->loginForm->get_HTMLSubmitLink(),
            'Size'  => 'Large',
        )); ?>
    </div>

    <div class="buttons" style="margin-top: 16px;">
        <a href="<?= $this->get_actionLink('Login'); ?>" style="font-size: 14px; color: #504284; text-decoration: underline;">
            <?= $this->get_locale('2FA_BackToLogin'); ?>
        </a>
    </div>

    <?php if (!client_isHTTPS()) : ?>
        <div class="warning">
            <?= $this->get_locale('Login_ConnectionNotSecured'); ?>
        </div>
    <?php endif; ?>
</div>
