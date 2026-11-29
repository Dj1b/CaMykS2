<?php
/**
 * @brief CaMykSAdminLogin plugin, login layout.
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
        <?= $this->get_locale('Login_Title'); ?>
    </div>

    <div class="content">
        <?= $this->get_locale('Login_Content'); ?>
    </div>

    <?php if ($this->has_message()) : ?>
        <div class="interface<?= ucfirst($this->get_messageType()); ?>" style="margin: 16px 0;">
            <?= $this->get_message(); ?>
        </div>
    <?php endif; ?>

    <?php $this->loginForm->display_header(); ?>
    <?php $this->loginForm->display_hiddens(); ?>
    <?php $this->loginForm->display_hiddenSubmitInput(); ?>

    <div class="input">
        <?php $this->loginForm->display_textInput(array(
            'name'          => 'adminUser',
            'value'         => $this->get_submittedLogin(),
            'placeholder'   => $this->get_locale('Login_Login'),
            'autofocus'     => 'autofocus',
            'autocomplete'  => 'username',
        )); ?>
    </div>

    <div class="input">
        <?php $this->loginForm->display_passwordInput(array(
            'name'          => 'adminPassword',
            'placeholder'   => $this->get_locale('Login_Password'),
            'autocomplete'  => 'current-password',
        )); ?>
    </div>

    <?php if ($this->has_multipleLanguages()) : ?>
        <div class="input">
            <?php $this->loginForm->display_selectInput(array(
                'name'          => 'adminLanguage',
                'values'        => $this->get_availableLanguages(),
                'default'       => $this->get_selectedLanguage(),
            )); ?>
        </div>
    <?php endif; ?>

    <div class="buttons">
        <?php $this->theme->display_button(array(
            'Title' => $this->get_locale('Login_Access'),
            'Link'  => $this->loginForm->get_HTMLSubmitLink(),
            'Size'  => 'Large',
        )); ?>
    </div>

    <?php $this->loginForm->display_footer(); ?>

    <?php if ($this->has_externalAuthProviders()) : ?>
        <div class="externalAuthProviders" style="margin: 24px 0;">
            <div class="separator" style="margin: 12px 0; font-size: 13px; color: #888;">
                <?= $this->get_locale('OAuth_OrLoginWith'); ?>
            </div>
            <div class="buttons">
                <?php foreach ($this->get_externalAuthProviders() as $provider) : ?>
                    <?php $this->theme->display_button(array(
                        'Title' => $provider['Title'],
                        'Link'  => $provider['Link'],
                        'Size'  => 'Medium',
                    )); ?>
                <?php endforeach; ?>
            </div>
        </div>
    <?php endif; ?>

    <?php if (!client_isHTTPS()) : ?>
        <div class="warning">
            <?= $this->get_locale('Login_ConnectionNotSecured'); ?>
        </div>
    <?php endif; ?>
</div>
